#include "tj/app.hpp"
#include "tj/frame_pacing.hpp"
#include "tj/async_progress.hpp"
#include "tj/controller.hpp"
#include "tj/safe_save.hpp"
#include "tj/pixel_text.hpp"
#include "tj/text_entry.hpp"
#include <regex>
#include <set>
#include <optional>
#include <SDL.h>
#include <SDL_ttf.h>
#ifdef __SWITCH__
#include <switch.h>
#endif
#include <unicode/utf8.h>
#include <cstring>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
namespace tj {
namespace {
struct Audio {
  struct Voice {
    std::string id;
    size_t at = 0;
    double gain = 1;
    bool loop = false;
  };
  SDL_AudioDeviceID device = 0;
  std::map<std::string, std::vector<float>> samples;
  std::vector<Voice> voices;
  double master = 1, music = 1, effects = 1;
  bool muted = false;
  uint64_t callbackCount = 0, mixedFrames = 0, clippedSamples = 0;
  double peak = 0;
  Json events = Json::array();
  static void callback(void *userdata, Uint8 *bytes, int length) {
    static_cast<Audio *>(userdata)->mix(reinterpret_cast<float *>(bytes),
                                        length / int(sizeof(float)));
  }
  void mix(float *out, int count) {
    ++callbackCount;
    mixedFrames += count / 2;
    std::fill(out, out + count, 0);
    if (muted)
      return;
    for (auto &v : voices) {
      auto &s = samples.at(v.id);
      if (s.empty())
        continue;
      double gain = v.gain * master * (v.id == "music" ? music : effects);
      for (int i = 0; i < count; ++i) {
        if (v.at >= s.size()) {
          if (v.loop)
            v.at = 0;
          else
            break;
        }
        out[i] += float(s[v.at++] * gain);
      }
    }
    voices.erase(std::remove_if(voices.begin(), voices.end(),
                                [&](auto &v) {
                                  return !v.loop &&
                                         v.at >= samples.at(v.id).size();
                                }),
                 voices.end());
    for (int i = 0; i < count; ++i) {
      peak = std::max(peak, std::abs(double(out[i])));
      if (std::abs(out[i]) > 1)
        ++clippedSamples;
      out[i] = std::clamp(out[i], -1.f, 1.f);
    }
  }
  explicit Audio(const std::filesystem::path &root) {
    SDL_AudioSpec want{}, have{};
    want.freq = 48000;
    want.format = AUDIO_F32SYS;
    want.channels = 2;
    want.samples = 1024;
    want.callback = callback;
    want.userdata = this;
    device = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (!device)
      std::cerr << "Audio device: " << SDL_GetError() << '\n';
    for (auto pair : {std::pair{"music", "Tube-Jumpers-Song.wav"},
                      {"button", "Button1.wav"},
                      {"splash", "WaterSplash.wav"}}) {
      SDL_AudioSpec input{};
      Uint8 *bytes = nullptr;
      Uint32 size = 0;
      auto p = root / "assets/audio" / pair.second;
      if (!SDL_LoadWAV(reinterpret_cast<const char *>(p.u8string().c_str()), &input, &bytes, &size))
        throw std::runtime_error("Audio asset " + p.string());
      SDL_AudioCVT convert{};
      if (SDL_BuildAudioCVT(&convert, input.format, input.channels, input.freq,
                            AUDIO_F32SYS, 2, 48000) < 0) {
        SDL_FreeWAV(bytes);
        throw std::runtime_error("Audio conversion");
      }
      convert.len = int(size);
      std::vector<Uint8> buffer(size * std::max(1, convert.len_mult));
      std::memcpy(buffer.data(), bytes, size);
      SDL_FreeWAV(bytes);
      convert.buf = buffer.data();
      if (convert.needed) {
        if (SDL_ConvertAudio(&convert) < 0)
          throw std::runtime_error("Audio conversion failed");
        size = convert.len_cvt;
      }
      std::vector<float> s(size / 4);
      std::memcpy(s.data(), buffer.data(), size);
      samples[pair.first] = std::move(s);
    }
    voices.push_back({"music", 0, 1, true});
    if (device)
      SDL_PauseAudioDevice(device, 0);
  }
  void trigger(const std::string &id) {
    if (device)
      SDL_LockAudioDevice(device);
    if (id == "button")
      voices.erase(std::remove_if(voices.begin(), voices.end(),
                                  [](auto &v) { return v.id == "button"; }),
                   voices.end());
    if (voices.size() < 128)
      voices.push_back({id, 0, id == "splash" ? .2 : 1, false});
    if (device)
      SDL_UnlockAudioDevice(device);
    events.push_back({{"type", id}, {"atMs", SDL_GetTicks64()}});
    if (events.size() > 512)
      events.erase(events.begin());
  }
  void volumes(const Json &d) {
    if (device)
      SDL_LockAudioDevice(device);
    master = d["master"].get<double>() / 100;
    effects = d["effects"].get<double>() / 100;
    music = d["music"].get<double>() / 100;
    if (device)
      SDL_UnlockAudioDevice(device);
  }
  Json stats() {
    if (device)
      SDL_LockAudioDevice(device);
    Json clips = Json::object();
    for (auto &[id, s] : samples)
      clips[id] = {{"sampleFrames", s.size() / 2},
                   {"seconds", s.size() / 96000.}};
    Json report = {{"deviceOpened", device != 0},
                   {"sampleRate", 48000},
                   {"channels", 2},
                   {"callbackCount", callbackCount},
                   {"mixedFrames", mixedFrames},
                   {"preClipPeak", peak},
                   {"clippedSamples", clippedSamples},
                   {"clips", clips}};
    if (device)
      SDL_UnlockAudioDevice(device);
    return report;
  }
  ~Audio() {
    if (device)
      SDL_CloseAudioDevice(device);
  }
};
struct Texture {
  SDL_Texture *value = nullptr;
  int width = 0, height = 0;
};
struct Button {
  SDL_FRect rect;
  std::string id, text;
  std::function<void()> action;
  bool enabled = true;
};
struct Pointer {
  int slot;
  double x, y;
};
class App {
public:
  Data data;
  Storage storage;
  std::unique_ptr<AsyncProgress> progressWriter;
  bool progressDirty=false;
  Game game;
  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;
  std::unique_ptr<Audio> audio;
  std::map<std::string, Texture> textures;
  std::map<std::string,std::vector<uint8_t>> spritePixels;
  std::map<int, TTF_Font *> fonts, fallbackFonts, pixelFonts;
  std::map<std::string, Texture> textCache;
  std::map<std::string,std::vector<std::string>> wrapCache;
  std::vector<Button> buttons;
  Controllers pads;
  bool controllersDirty=false;
  Json preferences;
  Json padDraft;
  bool padSettingsOpen=false, windowFocused=true;
  TextEntry textEdit;
  int padCapture=-1;

  std::string focusContext;
  std::map<std::string,std::string> focusMemory;
  std::string resultTitle;int resultPreview=-1;
  uint64_t navigationTime=0;
  std::map<int64_t, Pointer> pointers;
  Json layout, draftLayout, settingsDraft, achievementArt;
  std::vector<std::pair<SDL_FRect,std::string>> sliders;
  std::optional<int64_t> sliderPointer;
  SDL_FRect sliderBounds{};
  std::string sliderKey;
  std::map<int, Json> gestures;
  std::array<bool, 4> keyboard{};
  bool editor = false, settingsOpen = false, confirm = false, focusVisible = false, creditVisible = false,
       bindingsExpanded = false, quit = false;
  std::string settingsReturn, error, editing;
  int bindingCapture = -1, focus = 0, scroll = 0, immersiveFailures = 0;
  double scale = 1, w = 1280, h = 720, toastEnd = 0;
  std::string toast;
  double worldMs=0, uiMs=0, presentMs=0;
  struct RenderSprite {const Sprite* sprite;int order;unsigned long long owner;};
  std::vector<RenderSprite> renderSprites;
  int logicalWidth=0,logicalHeight=0;
  uint64_t textMisses=0, wrapMeasures=0, iconRects=0;
  static double milliseconds(uint64_t start){return (SDL_GetPerformanceCounter()-start)*1000./SDL_GetPerformanceFrequency();}
  App(const AppOptions &o)
      : data(o.root),
        storage(o.saveDirectory.empty() ? defaultSave() : o.saveDirectory),
        game(data, storage, o.seeded ? o.seed : entropy32()) {
    achievementArt=loadJson(data.root/"data/ACHIEVEMENT_ART.json");
    preferences=storage.read("tubejumpers.switch.preferences.v2",nullptr);
    if(preferences.is_object()&&preferences.contains("settings")){game.settings=normalizeSettings(preferences["settings"],game.locale);game.locale=game.settings["language"];}
    game.touch = o.touch;
    game.testMode = o.seeded;
    if(o.touch&&!o.seeded)SDL_SetHint(SDL_HINT_ORIENTATIONS,"LandscapeLeft LandscapeRight");
    window = SDL_CreateWindow("Tube Jumpers: Expanded", SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED, o.width, o.height,
                              SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window)
      throw std::runtime_error(SDL_GetError());
    renderer = o.frames?nullptr:SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!renderer)renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if (!renderer)
      throw std::runtime_error(SDL_GetError());
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    for (auto &[id, s] : data.sprites.items()) {
      auto p = data.root / s["file"].get<std::string>();
      p.replace_extension(".rgba");
      std::ifstream f(p, std::ios::binary);
      uint32_t size[2];
      f.read(reinterpret_cast<char *>(size), 8);
      if (!f || !size[0] || !size[1] || size[0] > 8192 || size[1] > 8192)
        throw std::runtime_error("Invalid image " + p.string());
      std::vector<uint8_t> pixels(size[0] * size[1] * 4);
      f.read(reinterpret_cast<char *>(pixels.data()), pixels.size());
      if (!f)
        throw std::runtime_error("Truncated image " + p.string());
      if(id=="Player"||id=="Pants"||id=="Arm")spritePixels[id]=pixels;
      auto surface = SDL_CreateRGBSurfaceWithFormatFrom(
          pixels.data(), size[0], size[1], 32, size[0] * 4,
          SDL_PIXELFORMAT_RGBA32);
      auto texture = SDL_CreateTextureFromSurface(renderer, surface);
      SDL_FreeSurface(surface);
      if (!texture)
        throw std::runtime_error(SDL_GetError());
      SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
      textures[id] = {texture, int(size[0]), int(size[1])};
    }
    audio = std::make_unique<Audio>(data.root);
    audio->volumes(game.settings);
    game.audioEvent = [this](const std::string &id) { audio->trigger(id); };
    layout =
        storage.read("tubejumpers.expanded.mobile.touch-layout.v1", nullptr);
    if (!validLayout(layout))
      layout = nullptr;
    pads.configure(preferences.is_object()?preferences.value("controllers",Json::object()):storage.read("tubejumpers.controllers.v1",Json::object()));
#ifdef __SWITCH__
    pads.initNative();
#else
    for(int i=0;i<SDL_NumJoysticks();i++)openController(i);
#endif
    if (o.screen == "ready" || o.screen == "playing" || (o.seeded&&(o.screen=="over"||o.screen=="toast"))) {
      game.start();
      if (o.screen != "ready")
        for (int i = 0; i < int(game.players.size()); ++i)
          game.ready(i);
      if(o.screen=="over"){game.state="over";game.gameOver=true;game.finalDistance=123.;game.winner=0;game.result={{"durationMs",90000}};}
      if(o.screen=="toast")game.achievements.queue.push_back("classic_launch");
    } else if (o.screen == "settings")
      openSettings();
    else if (o.screen != "title")
      game.state = (o.screen=="online"||o.screen=="roomForm"||o.screen=="lobby")?"title":o.screen;

    SDL_StopTextInput();
  }
  static std::filesystem::path defaultSave() {
    char *p = SDL_GetPrefPath("TubeJumpers", "Expanded");
    if (!p)
      throw std::runtime_error("Cannot locate save directory");
    std::filesystem::path result = std::filesystem::u8path(p);
    SDL_free(p);
    return result;
  }
  ~App() {
    progressWriter.reset(); // join and durable readback before destroying the game
    if(controllersDirty)savePreferences(game.settings,pads.config);
    audio.reset();

    for (auto &[id, t] : textCache)
      SDL_DestroyTexture(t.value);
    for (auto &[id, t] : textures)
      SDL_DestroyTexture(t.value);
    for (auto &[size, font] : fonts)
      TTF_CloseFont(font);
    for (auto &[size, font] : fallbackFonts)
      TTF_CloseFont(font);
    for (auto &[size, font] : pixelFonts) TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
  }
  void localMenu(){clearPointers();game.chooseCount(std::min(4,int(game.setup.size())));game.menu();}
  bool localControl(int i)const{return i>=0&&i<int(game.setup.size())&&game.setup[i].type=="human";}
  int localColor(int i)const{return game.setup.at(i).color;}
  std::string tr(const std::string &k, const Json &a = Json::object()) {
    return data.text(k, game.locale, a, game.touch);
  }
  void openController(int index) {
    if(pads.open(index)) {
      controllersDirty=true;
      if(settingsOpen)for(auto &[key,value]:pads.config["assignments"].items())if(!padDraft["assignments"].contains(key))padDraft["assignments"][key]=value;
    }
  }
  static Json color(double r, double g, double b, double a = 1) {
    return {{"r", r}, {"g", g}, {"b", b}, {"a", a}};
  }
  static SDL_Color rgba(const Json &c) {
    return {Uint8(clamp(c.value("r", 1.) * 255, 0, 255)),
            Uint8(clamp(c.value("g", 1.) * 255, 0, 255)),
            Uint8(clamp(c.value("b", 1.) * 255, 0, 255)),
            Uint8(clamp(c.value("a", 1.) * 255, 0, 255))};
  }
  void rect(double x, double y, double width, double height, const Json &c) {
    auto v = rgba(c);
    SDL_SetRenderDrawColor(renderer, v.r, v.g, v.b, v.a);
    SDL_FRect r{float(x), float(y), float(width), float(height)};
    SDL_RenderFillRectF(renderer, &r);
  }
  void sprite(const std::string &id, double x, double y, double width,
              double height, double angle = 0, const Json &c = color(1, 1, 1),
              SDL_RendererFlip flip = SDL_FLIP_NONE) {
    auto &t = textures.at(id);
    auto v = rgba(c);
    SDL_SetTextureColorMod(t.value, v.r, v.g, v.b);
    SDL_SetTextureAlphaMod(t.value, v.a);
    SDL_FRect dest{float(x), float(y), float(width), float(height)};
    SDL_RenderCopyExF(renderer, t.value, nullptr, &dest, angle, nullptr, flip);
  }
  void playerPreview(int tint,double x,double y,double width,double height) {
    std::string id="preview-"+std::to_string(tint);
    if(!textures.count(id)) {
      auto out=SDL_CreateRGBSurfaceWithFormat(0,64,128,32,SDL_PIXELFORMAT_RGBA32);if(!out)throw std::runtime_error(SDL_GetError());SDL_FillRect(out,nullptr,0);
      for(auto part:{std::string("Player"),std::string("Pants"),std::string("Arm")}) {
        auto&t=textures.at(part);auto source=SDL_CreateRGBSurfaceWithFormatFrom(spritePixels.at(part).data(),t.width,t.height,32,t.width*4,SDL_PIXELFORMAT_RGBA32);
        if(part=="Pants"){auto c=rgba(data.original["playerColors"][tint]);SDL_SetSurfaceColorMod(source,c.r,c.g,c.b);}
        SDL_Rect dst=part=="Player"?SDL_Rect{0,0,64,128}:part=="Pants"?SDL_Rect{20,70,28,46}:SDL_Rect{26,44,12,40};SDL_BlitScaled(source,nullptr,out,&dst);SDL_FreeSurface(source);
      }
      auto texture=SDL_CreateTextureFromSurface(renderer,out);SDL_FreeSurface(out);if(!texture)throw std::runtime_error(SDL_GetError());textures[id]={texture,64,128};
    }
    sprite(id,x,y,width,height);
  }
  TTF_Font *font(int size) {
    size = std::clamp(size, 8, 200);
    if (!fonts.count(size)) {
      fonts[size] = TTF_OpenFont(
          reinterpret_cast<const char *>((data.root / "assets/fonts/Flappy-Bird.ttf").u8string().c_str()), size);
      if (!fonts[size])
        throw std::runtime_error(TTF_GetError());
      TTF_SetFontHinting(fonts[size], TTF_HINTING_MONO);
    }
    return fonts.at(size);
  }
  TTF_Font *broadFont(int actual) {
    if(!fallbackFonts.count(actual)) {
      auto path=(data.root/"assets/fonts/Fallback-DejaVuSans.ttf").u8string();
      auto f=TTF_OpenFont(reinterpret_cast<const char *>(path.c_str()),actual);
      if(!f)throw std::runtime_error(TTF_GetError());TTF_SetFontHinting(f,TTF_HINTING_MONO);fallbackFonts[actual]=f;
    }return fallbackFonts.at(actual);
  }
  std::vector<std::string> wrap(const std::string &s,double width,int size) {
    auto key=std::to_string(int(width*scale))+":"+std::to_string(int(size*scale))+":"+s;
    if(wrapCache.contains(key))return wrapCache.at(key);
    std::vector<std::string> lines; std::istringstream input(s);std::string word,line;
    int actual=std::max(8,int(size*scale));
    while(input>>word){auto candidate=line.empty()?word:line+" "+word;++wrapMeasures;int pixels=pixeltext::width(font(actual),broadFont(actual),candidate);
      if(!line.empty()&&pixels>width*scale){lines.push_back(line);line=word;}else line=candidate;}
    if(!line.empty())lines.push_back(line);if(lines.empty())lines.push_back("");
    if(wrapCache.size()>2048)wrapCache.erase(wrapCache.begin());wrapCache[key]=lines;return lines;
  }

  void wrapped(const std::string&s,double x,double y,double width,int size,SDL_Color c={255,255,255,255}) {
    for(auto &line:wrap(s,width,size)){text(line,x,y,width,size*1.3,size,c,false,false);y+=size*1.3;}
  }
  Json rarityColor(const std::string &r) {return r=="mythic"?color(1.,212./255,90./255):r=="epic"?color(190./255,130./255,244./255):r=="rare"?color(80./255,170./255,250./255):color(83./255,213./255,120./255);}
  void text(const std::string &s, double x, double y, double width,
            double height, int size = 32, SDL_Color c = {255, 255, 255, 255},
            bool outline = true, bool centered = true) {
    if (s.empty())
      return;
    int actual = std::max(8, int(size * scale));
    std::string key = s + ":" + std::to_string(actual) + ":" +
                      std::to_string(c.r) + ":" + std::to_string(c.g) + ":" +
                      std::to_string(c.b);
    if (!textCache.count(key)) {
      ++textMisses;auto surface = pixeltext::render(font(actual),broadFont(actual),s,c);
      if (!surface)
        return;
      textCache[key] = {SDL_CreateTextureFromSurface(renderer, surface),
                        surface->w, surface->h};
      SDL_FreeSurface(surface);
    }
    auto &t = textCache.at(key);
    double tw = t.width, th = t.height, max = width * scale;
    if (tw > max && max > 0) {
      th *= max / tw;
      tw = max;
    }
    SDL_FRect dest{float(x * scale + (centered ? (width * scale - tw) / 2 : 0)),
                   float(y * scale + (height * scale - th) / 2), float(tw),
                   float(th)};
    if (outline) {
      SDL_SetTextureColorMod(t.value, 0, 0, 0);
      for (auto d : {std::pair{-2, -2}, {2, -2}, {-2, 2}, {2, 2}}) {
        auto r = dest;
        r.x += d.first;
        r.y += d.second;
        SDL_RenderCopyF(renderer, t.value, nullptr, &r);
      }
      SDL_SetTextureColorMod(t.value, 255, 255, 255);
    }
    SDL_RenderCopyF(renderer, t.value, nullptr, &dest);
    if(textCache.size()>1200){auto victim=textCache.begin();if(victim->first==key)++victim;if(victim!=textCache.end()){SDL_DestroyTexture(victim->second.value);textCache.erase(victim);}}
  }
  void button(const std::string &label, double x, double y, double bw,
              double bh, const Json &c, std::function<void()> fn,
              const std::string &id, bool enabled = true, int size = 32) {
    auto &t = textures.at("ImageButton");
    auto v = rgba(c);
    if (!enabled) {
      v.r /= 2;
      v.g /= 2;
      v.b /= 2;
    }
    SDL_SetTextureColorMod(t.value, v.r, v.g, v.b);
    SDL_SetTextureAlphaMod(t.value, 255);
    bool flow=((game.scene=="menu"&&game.state!="title"&&game.state!="modes"&&game.state!="count")||settingsOpen||game.state=="over"||padSettingsOpen)&&id!="back"&&id!="settings-close";
    if(flow){rect(x*scale,y*scale,bw*scale,bh*scale,color(17./255,21./255,30./255));rect((x+3)*scale,(y+3)*scale,(bw-6)*scale,(bh-9)*scale,color(v.r/255.,v.g/255.,v.b/255.));if(size==32)size=24;}
    else {
    double xs[] = {0, 8, 92, 100}, ys[] = {0, 13, 85, 100},
           dx[] = {x, x + 8, x + bw - 8, x + bw},
           dy[] = {y, y + 13, y + bh - 15, y + bh};
    for (int yy = 0; yy < 3; yy++)
      for (int xx = 0; xx < 3; xx++) {
        SDL_Rect src{int(xs[xx]), int(ys[yy]), int(xs[xx + 1] - xs[xx]),
                     int(ys[yy + 1] - ys[yy])};
        SDL_FRect dst{float(dx[xx] * scale), float(dy[yy] * scale),
                      float((dx[xx + 1] - dx[xx]) * scale),
                      float((dy[yy + 1] - dy[yy]) * scale)};
        SDL_RenderCopyF(renderer, t.value, &src, &dst);
      }
    }
    if(label=="■"){double side=std::min(20.,bh-14);rect((x+(bw-side)/2)*scale,(y+(bh-side)/2)*scale,side*scale,side*scale,color(0,0,0));rect((x+(bw-side)/2+3)*scale,(y+(bh-side)/2+3)*scale,(side-6)*scale,(side-6)*scale,color(1,1,1));}
    else text(label, x, y, bw, bh, size);
    buttons.push_back({{float(x), float(y), float(bw), float(bh)},
                       id,
                       label,
                       std::move(fn),
                       enabled});
  }
  void field(std::string id, const std::string &value, double x, double y,
             double bw, double bh, std::function<void()> fn) {
    rect(x * scale, y * scale, bw * scale, bh * scale,
         color(.08, .12, .18, .94));
    rect(x*scale,y*scale,bw*scale,bh*scale,color(17./255,21./255,30./255));
    rect((x+3)*scale,(y+3)*scale,(bw-6)*scale,(bh-6)*scale,color(26./255,40./255,55./255));
    auto shown=value;
    if(editing==id){bool secret=false;shown=secret?std::string(std::count_if(textEdit.value.begin(),textEdit.value.end(),[](unsigned char c){return (c&0xc0)!=0x80;}),'*'):textEdit.value;
      if(!secret)shown.insert(textEdit.cursor,"|"+textEdit.composition);else shown+="|";
      SDL_Rect inputRect{int(x*scale),int(y*scale),int(bw*scale),int(bh*scale)};SDL_SetTextInputRect(&inputRect);
      if(textEdit.cursor!=textEdit.anchor)rect((x+5)*scale,(y+4)*scale,(bw-10)*scale,(bh-8)*scale,color(.15,.35,.6));}
    if(!shown.empty())text(shown,x+10,y,bw-20,bh,21,{255,255,255,255},false,false);
    buttons.push_back({{float(x), float(y), float(bw), float(bh)},
                       id,
                       value,
                       [this, id, fn] {
                         beginText(id);fn();
                       },
                       true});
    if (editing == id || (focusVisible && int(buttons.size())-1 == focus))
      {SDL_SetRenderDrawColor(renderer,255,255,255,255);SDL_FRect focusRect{float((x-4)*scale),float((y-4)*scale),float((bw+8)*scale),float((bh+8)*scale)};SDL_RenderDrawRectF(renderer,&focusRect);}
  }
  void openSettings() {
    clearPointers();
    settingsReturn = game.scene == "menu" ? game.state : "pause";
    settingsDraft = game.settings;
    padDraft=pads.config; padSettingsOpen=false; padCapture=-1; scroll=0;
    settingsOpen = true;
    confirm = false;
    bindingsExpanded = false;
    bindingCapture = -1;
    editing.clear();
    if (game.scene == "menu")
      game.state = "settings";
    else
      game.pause();
  }
  void finishSettings() {
    pads.configure(storage.read("tubejumpers.controllers.v1", pads.config));
    padSettingsOpen=false;padCapture=-1;
    settingsOpen = false;
    confirm = false;
    bindingCapture = -1;
    editing.clear();
    audio->volumes(game.settings);
    if (game.scene == "menu")
      game.state = settingsReturn;
  }
  void closeSettings() {
    if (confirm) {
      confirm = false;
      return;
    }
    if (settingsDraft != game.settings || padDraft != pads.config) {
      confirm = true;
      return;
    }
    finishSettings();
  }
  bool savePreferences(const Json&settings,const Json&controllers){return storage.write("tubejumpers.switch.preferences.v2",{{"settings",settings},{"controllers",controllers}});}
  void saveSettings(){
    if(!validBindings(settingsDraft["bindings"])){error=tr("bindingConflict");return;}
    for(auto&[k,v]:pads.config["assignments"].items())if(!padDraft["assignments"].contains(k))padDraft["assignments"][k]=v;
    auto normalized=normalizeSettings(settingsDraft,game.locale);
    if(!savePreferences(normalized,padDraft)){error=tr("storageError")+" ("+storage.lastError()+")";return;}
    pads.configure(padDraft);controllersDirty=false;game.settings=normalized;game.locale=game.settings["language"];audio->volumes(game.settings);
    for(size_t i=0;i<game.setup.size();++i)if(game.setup[i].type=="human"&&game.setup[i].defaultName&&!game.setup[i].name.empty())game.setup[i].name=tr("playerName",{{"number",i+1}});
    game.held.fill(false);finishSettings();
  }
  void clearPointers() {
    sliderPointer.reset();
    pointers.clear();
    gestures.clear();
    keyboard.fill(false);
    pads.clear();
    game.held.fill(false);
    game.pressed.fill(false);
  }
  Json savedLayout() const {
    return layout.is_null()
               ? defaultLayout(w * scale, h * scale, buttonSize(w * scale))
               : layout;
  }
  Json nativeSafeArea() {
    if(game.testMode||!(SDL_GetWindowFlags(window)&SDL_WINDOW_FULLSCREEN))return Json::object();
    SDL_Rect usable{};int display=SDL_GetWindowDisplayIndex(window),wx=0,wy=0,ww=0,wh=0,rw=0,rh=0;
    if(display<0||SDL_GetDisplayUsableBounds(display,&usable)!=0)return Json::object();
    SDL_GetWindowPosition(window,&wx,&wy);SDL_GetWindowSize(window,&ww,&wh);SDL_GetRendererOutputSize(renderer,&rw,&rh);
    double sx=ww>0?double(rw)/ww:1,sy=wh>0?double(rh)/wh:1;
    return {{"safeLeft",std::max(0,usable.x-wx)*sx},{"safeTop",std::max(0,usable.y-wy)*sy},{"safeRight",std::max(0,wx+ww-usable.x-usable.w)*sx},{"safeBottom",std::max(0,wy+wh-usable.y-usable.h)*sy}};
  }
  SDL_FRect controlRect(int i, bool edit = false) {
    auto point = (edit ? draftLayout : savedLayout())[i];
    double rw = w * scale, rh = h * scale,
           side = scaledButtonSize(buttonSize(rw), point.value("scale", 1.), rw,
                                   rh);
    auto pos = clampCenter(point, rw, rh, side, edit, nativeSafeArea());
    return {float(pos["x"].get<double>() - side / 2),
            float(pos["y"].get<double>() - side / 2), float(side), float(side)};
  }
  void editorScreen() {
    for (int i = 0; i < 4; i++) {
      auto r = controlRect(i, true);
      auto c = data.original["playerColors"][i];
      rect(r.x, r.y, r.w, r.h, c);
      text(std::to_string(i + 1), r.x / scale, r.y / scale, r.w / scale,
           r.h / scale, 32);
    }
    button(
        "×", 12, 12, 46, 46, color(.9, .2, .2),
        [this] {
          editor = false;
          clearPointers();
        },
        "editor-cancel");
    button(
        "", w - 62, 12, 50, 46, color(.2, .7, .25),
        [this] {
          if (storage.write("tubejumpers.expanded.mobile.touch-layout.v1",
                            draftLayout)) {
            layout = draftLayout;
            editor = false;
            clearPointers();
          } else
            error = tr("storageError");
        },
        "editor-save", true, 22);
    button(
        tr("resetControls"), (w-std::min(235.,w-142))/2, 12, std::min(235.,w-142), 46, color(.15, .5, .95),
        [this] {
          draftLayout =
              defaultLayout(w * scale, h * scale, buttonSize(w * scale));
          clearPointers();
        },
        "editor-reset", true, 20);
    double iconX=(w-49)*scale,iconY=24*scale,unit=scale;
    rect(iconX,iconY,24*unit,24*unit,color(1,1,1));
    rect(iconX+5*unit,iconY,14*unit,10*unit,color(.2,.7,.25));
    rect(iconX+7*unit,iconY,7*unit,7*unit,color(1,1,1));
    rect(iconX+4*unit,iconY+14*unit,16*unit,9*unit,color(.2,.7,.25));
  }
  struct VisualEntry {const b2Body* body;unsigned long long owner;VisualPose pose;};
  std::vector<VisualEntry> visualPrevious;
  std::string visualEpoch,visualContext;
  bool smoothMotion=false;
  static VisualPose bodyPose(const b2Body*body){auto p=body->GetPosition();return {p.x,p.y,body->GetAngle()};}
  void captureVisual(){
    visualPrevious.clear();visualEpoch=game.roundId;
    for(auto&e:game.entities)if(!e->destroyed)for(auto&[node,body]:e->bodies)visualPrevious.push_back({body,e->visualId,bodyPose(body)});
    for(auto&wave:game.waves)if(wave->body)visualPrevious.push_back({wave->body,wave->visualId,bodyPose(wave->body)});
  }
  VisualPose visualPose(const b2Body*body,unsigned long long owner){
    auto now=bodyPose(body);if(!smoothMotion||!game.scaled()||visualEpoch!=game.roundId)return now;
    auto old=std::find_if(visualPrevious.begin(),visualPrevious.end(),[&](const auto& e){return e.body==body&&e.owner==owner;});if(old==visualPrevious.end())return now;
    return blendPose(old->pose,now,game.accumulator/.02);
  }
  void drawWorld() {
    auto context=game.scene+"/"+game.state;if(context!=visualContext){visualPrevious.clear();visualContext=context;}
    SDL_SetRenderDrawColor(renderer, 62, 200, 209, 255);
    SDL_RenderClear(renderer);
    auto camera = game.camera;
    if(smoothMotion&&game.scaled()){
      auto &tube=game.tubes[game.distanceTube];auto pose=visualPose(tube.entity->body,tube.entity->visualId);
      double correction=pose.x-tube.entity->body->GetPosition().x;
      camera.x+=correction;camera.backgroundX+=correction/1.25;
      if(game.scene!="menu"&&camera.highPlayer>=0&&camera.highPlayer<int(game.players.size())){
        auto&e=game.players[camera.highPlayer].entity;
        if(!e->destroyed){double best=visualPose(e->body,e->visualId).y;
          for(int id:game.living){auto*entity=game.players[id].entity;if(!entity->destroyed)best=std::max(best,visualPose(entity->body,entity->visualId).y);}
          double h=clamp(best+1,-3,6);camera.y=h> -2?h*.5:-2;camera.size=h> -2?camera.y+5:5;
        }
      }
    }
    double rw = w * scale, rh = h * scale, s = rh / (2 * camera.size),
           half = rw / s / 2;
    auto worldSprite = [&](const std::string &id, double x, double y,
                           double sx = 1, double sy = 1, double a = 0,
                           Json c = color(1, 1, 1),
                           SDL_RendererFlip flip = SDL_FLIP_NONE) {
      auto &t = textures.at(id);
      double ppu = data.sprites[id]["ppu"], sw = t.width / ppu * s * sx,
             sh = t.height / ppu * s * sy;
      sprite(id, rw / 2 + (x - camera.x) * s - sw / 2,
             rh / 2 - (y - camera.y) * s - sh / 2, sw, sh,
             -a * 180 / std::acos(-1), c, flip);
    };
    int first = int(std::floor((camera.x - half - camera.backgroundX) /
                               10.666667)) -
                1,
        last =
            int(std::ceil((camera.x + half - camera.backgroundX) / 10.666667)) +
            1;
    for (int k = first; k <= last; ++k)
      worldSprite("BackgroundT New", camera.backgroundX + k * 10.666667, 0, 1,
                  1, 0, color(1, 1, 1, .828));
    for (auto &t : game.tubes) {
      auto b = t.entity->body;
      auto pose=visualPose(b,t.entity->visualId);auto start=Vec{float(pose.x),float(pose.y)}+rotate(t.lineOffset,pose.angle);
      double childY = start.y - t.lineLength * .5 * std::sin(t.lineAngle);
      t.lineAngle =
          std::atan2(t.lineHeight - childY, -t.lineLength) - std::acos(-1);
      double end =
          std::min(start.x - 1, camera.x - half - std::max(50., half * 3));
      SDL_SetRenderDrawColor(renderer, 52, 59, 54, 255);
      int thick = std::max(1, int(.15 * s));
      for (int j = 0; j < thick; ++j)
        SDL_RenderDrawLineF(
            renderer, float(rw / 2 + (start.x - camera.x) * s),
            float(rh / 2 - (start.y - camera.y) * s + j - thick / 2),
            float(rw / 2 + (end - camera.x) * s),
            float(rh / 2 - (t.lineHeight - camera.y) * s + j - thick / 2));
    }
    auto &sprites=renderSprites; sprites.clear();
    for (auto &e : game.entities)
      if (!e->destroyed)
        for (auto &s : e->sprites)
          sprites.push_back({&s,s.data.value("order",0),e->visualId});
    std::stable_sort(sprites.begin(), sprites.end(), [](auto a, auto b) {
      return a.order < b.order;
    });
    for (auto [sp,order,owner] : sprites) {
      auto visualLocal=sp->local;
      if(sp->data["sprite"]=="Pants"){visualLocal.x=std::round(visualLocal.x*64)/64;visualLocal.y=std::round(visualLocal.y*64)/64+1./128;}
      auto pose=visualPose(sp->body,owner);auto pos=smoothMotion?Vec{float(pose.x),float(pose.y)}+rotate(visualLocal,pose.angle):sp->body->GetWorldPoint(visualLocal);
      int flip = (sp->data.value("flipX", 0) ? SDL_FLIP_HORIZONTAL : 0) |
                 (sp->data.value("flipY", 0) ? SDL_FLIP_VERTICAL : 0);
      worldSprite(sp->data["sprite"], pos.x, pos.y, sp->scale.x, sp->scale.y*(sp->data["sprite"]=="Pants"?11.5/11.:1.),
                  pose.angle + sp->angle, sp->data["color"],
                  SDL_RendererFlip(flip));
    }
    for (auto &wave : game.waves) {
      auto p = visualPose(wave->body,wave->visualId);
      worldSprite("Wave", p.x, p.y, wave->width, wave->height);
    }
    for (auto &p : game.particles)
      rect(rw / 2 + (p.x - camera.x) * s,
           rh / 2 - (p.y - camera.y) * s - p.size * s, p.size * s, p.size * s,
           color(30. / 255, 80. / 255, 195. / 255));
    double water = rh / 2 - (-2.9 - camera.y) * s;
    rect(0, water, rw, std::max(0., rh - water),
         color(30. / 255, 80. / 255, 195. / 255));
    for (auto &p : game.players) {
      if (!p.active || p.entity->destroyed || (!p.showName && !p.streak))
        continue;
      auto pos = visualPose(p.entity->body,p.entity->visualId);
      double x = rw / 2 + (pos.x - camera.x) * s,
             y = rh / 2 - (pos.y + .8 - camera.y) * s;
      if (p.showName)
        text(p.name, (x - 100) / scale, (y - 15) / scale, 200 / scale,
             30 / scale, std::max(10, int(.2 * s / scale)),
             p.ready ? SDL_Color{0, 255, 0, 255}
                     : SDL_Color{255, 255, 255, 255});
      if (p.streak)
        text("×" + std::to_string(p.streak), (x - 70) / scale, (y - 30) / scale,
             140 / scale, 30 / scale, std::max(10, int(.22 * s / scale)),
             {255, 225, 58, 255});
    }
  }
  bool menuInput() const { return settingsOpen || padSettingsOpen || game.pauseOverlay || (game.state!="playing" && game.state!="ready"); }
  int scrollLimit=0;
  std::optional<SDL_FRect> contentClip;
  bool scrollable=false;
  static std::string utf8Pop(std::string value) {if(value.empty())return value;size_t p=value.size()-1;while(p>0&&(static_cast<unsigned char>(value[p])&0xc0)==0x80)--p;value.erase(p);return value;}
  void navigate(int dx,int dy) {
    if(buttons.empty())return;
    focusVisible=true;
    if(focus<0||focus>=int(buttons.size()))focus=0;
    auto from=buttons[focus].rect;double fx=from.x+from.w/2,fy=from.y+from.h/2,best=1e30;int next=-1;
    for(int i=0;i<int(buttons.size());++i) {
      if(i==focus||!buttons[i].enabled)continue;
      auto r=buttons[i].rect;double x=r.x+r.w/2-fx,y=r.y+r.h/2-fy;
      double primary=dy?dy*y:dx*x,secondary=dy?std::abs(x):std::abs(y);
      if(primary<=2)continue;
      double score=primary+secondary*4.;
      if(score<best){best=score;next=i;}
    }
    if(next>=0){focus=next; auto r=buttons[focus].rect;
      if(scrollable&&contentClip){auto c=*contentClip;if(r.y<c.y)scroll-=int(c.y-r.y+6);else if(r.y+r.h>c.y+c.h)scroll+=int(r.y+r.h-c.y-c.h+6);scroll=std::clamp(scroll,0,scrollLimit);}
    } else if(scrollable&&dy)scroll=std::clamp(scroll+dy*60,0,scrollLimit);
  }
  void beginText(const std::string&id){
    if(!id.starts_with("name-"))return;
    editing=id;auto&p=game.setup.at(std::stoi(id.substr(5)));textEdit.begin(p.defaultName?"":p.name,24);
#ifdef __SWITCH__
    SwkbdConfig keyboard;Result rc=swkbdCreate(&keyboard,0);
    if(R_SUCCEEDED(rc)){char result[128]={};swkbdConfigMakePresetDefault(&keyboard);swkbdConfigSetInitialText(&keyboard,textEdit.value.c_str());swkbdConfigSetStringLenMax(&keyboard,24);rc=swkbdShow(&keyboard,result,sizeof(result));if(R_SUCCEEDED(rc)){textEdit.value=result;finishText(true);}else finishText(false);swkbdClose(&keyboard);}else{error=tr("textUnavailable");finishText(false);}
#else
    SDL_StartTextInput();
#endif
    clearPointers();
  }
  void finishText(bool accept){if(editing.empty())return;if(accept){auto&p=game.setup.at(std::stoi(editing.substr(5)));if(p.type=="human"){p.name=textEdit.value;p.defaultName=p.name.empty();}}editing.clear();textEdit.composition.clear();SDL_StopTextInput();clearPointers();}
  void cycleController(int slot) {
    if(pads.devices.empty())return;
    std::vector<std::string> ids;int current=-1;
    for(auto &[id,d]:pads.devices){ids.push_back(d.identity);if(padDraft["assignments"].value(d.identity,-1)==slot)current=int(ids.size())-1;}
    auto target=ids[(current+1)%int(ids.size())];int old=padDraft["assignments"].value(target,-1);
    if(current>=0)padDraft["assignments"][ids[current]]=old;
    padDraft["assignments"][target]=slot;
  }
  void drawControllerSettings() {
    double bw=std::min(1100.,w-64),x=(w-bw)/2,ph=636,top=(h-ph)/2;
    rect(x*scale,top*scale,bw*scale,ph*scale,color(.137,.2,.27));
    text(tr("controllers"),x+20,top+12,bw-40,42,32);
    double cw=(bw-60)/2,gy=top+68;
    for(int i=0;i<4;++i){double cx=x+20+(i%2)*(cw+20),y=gy+(i/2)*202;
      rect(cx*scale,y*scale,cw*scale,186*scale,color(.08,.13,.19));
      text(tr("playerName",{{"number",i+1}}),cx+12,y+8,cw-24,30,26,{255,255,255,255},false,false);
      std::string name=tr("noController");for(auto &[id,d]:pads.devices)if(padDraft["assignments"].value(d.identity,-1)==i)name=d.name+" #"+std::to_string(id);
      button("",cx+10,y+45,cw-20,66,color(.12,.3,.4),[this,i]{cycleController(i);},"pad-device-"+std::to_string(i),true,24);
      auto lines=wrap(name,cw-44,23);double ty=y+46+(64-std::min(size_t(2),lines.size())*28)/2;
      for(size_t line=0;line<std::min(size_t(2),lines.size());line++)text(lines[line],cx+22,ty+line*28,cw-44,28,23,{255,255,255,255},false,false);
      std::string label=padDraft["actions"][i];for(auto &[id,d]:pads.devices)if(padDraft["assignments"].value(d.identity,-1)==i)label=pads.label(id,SDL_GameControllerGetButtonFromString(label.c_str()));
      button(tr("actionButton")+": "+(padCapture==i?tr("pressKey"):label),cx+10,y+122,cw-20,52,color(.15,.5,.95),[this,i]{padCapture=i;clearPointers();},"pad-action-"+std::to_string(i),true,24);
    }
    double y=top+476;

    button(tr("restoreDefaults"),x+20,y,(bw-60)/2,48,color(.95,.7,.1),[this]{padDraft["actions"]={"a","a","a","a"};padDraft["swapConfirm"]=false;padCapture=-1;},"pad-defaults",true,24);
    button(tr("back"),x+40+(bw-60)/2,y,(bw-60)/2,48,color(.9,.2,.2),[this]{padSettingsOpen=false;padCapture=-1;focus=0;},"pad-close",true,24);
    std::string hint=tr("padCaptureHelp");
    if(focus>=0&&focus<int(buttons.size())&&buttons[focus].id.starts_with("pad-device-")){int slot=std::stoi(buttons[focus].id.substr(11));for(auto &[id,d]:pads.devices)if(padDraft["assignments"].value(d.identity,-1)==slot)hint=d.name+" #"+std::to_string(id);}
    text(hint,x+20,y+58,bw-40,32,19);
  }
  void panelClip(double x,double y,double width,double height,double contentHeight) {
    contentClip=SDL_FRect{float(x),float(y),float(width),float(height)};
    scrollable=true;scrollLimit=std::max(0,int(std::ceil(contentHeight-height)));
    scroll=std::clamp(scroll,0,scrollLimit);
    SDL_Rect clip{int(x*scale),int(y*scale),int(width*scale),int(height*scale)};SDL_RenderSetClipRect(renderer,&clip);
  }
  void endClip(){SDL_RenderSetClipRect(renderer,nullptr);}
  void drawSettings() {
    buttons.clear();sliders.clear();
    if(padSettingsOpen){drawControllerSettings();return;}
    double outer=std::min(720.,w-40),left=(w-outer)/2;
    double ph=510,top=(h-ph)/2;
    rect(left*scale,top*scale,outer*scale,ph*scale,color(.067,.082,.118));
    rect((left+3)*scale,(top+3)*scale,(outer-6)*scale,(ph-6)*scale,color(.137,.2,.27));
    text(tr("settings"),left+19,top+16,outer-38,38,30,{255,255,255,255},false);
    double content=55+3*83+55;
    panelClip(left+16,top+60,outer-32,content,content);
    double x=left+19,bw=outer-38,y=top+60-scroll;
    std::string language = settingsDraft["language"];
    button(
        tr("language") + ": " + language, x, y, bw, 45, color(.15, .5, .95),
        [this] {
          std::vector<std::string> l = {"en", "pt-BR", "es"};
          auto i = std::find(l.begin(), l.end(),
                             settingsDraft["language"].get<std::string>());
          settingsDraft["language"] = l[(i - l.begin() + 1) % 3];
        },
        "settings-language", true, 24);
    y += 55;
    for (auto key : {"master", "effects", "music"}) {
      std::string k = key;
      int value = settingsDraft[k];
      text(tr("volume_" + k) + " " + std::to_string(value) + "%",x,y,bw,30,23,{255,255,255,255},false,false);
      y+=34;
      button(
          "−", x, y, 48, 42, color(.15, .5, .95),
          [this, k] {
            settingsDraft[k] = std::max(0, settingsDraft[k].get<int>() - 1);
            audio->volumes(settingsDraft);
          },
          "volume-minus-" + k);

      button(
          "+", x + bw - 48, y, 48, 42, color(.15, .5, .95),
          [this, k] {
            settingsDraft[k] = std::min(100, settingsDraft[k].get<int>() + 1);
            audio->volumes(settingsDraft);
          },
          "volume-plus-" + k);
      SDL_FRect range{float(x+60),float(y+10),float(bw-120),24};
      rect(range.x*scale,(range.y+3)*scale,range.w*scale,5*scale,color(.12,.2,.28));
      rect(range.x*scale,(range.y+3)*scale,range.w*value/100*scale,5*scale,color(.33,.86,.65));
      rect((range.x+range.w*value/100-4)*scale,range.y*scale,8*scale,12*scale,color(.8,1,.9));
      sliders.push_back({range,k});
      y += 49;
    }
    if(!game.touch) {
    button(tr("controllers"),x,y,bw,45,color(.15,.5,.95),[this]{padSettingsOpen=true;focus=0;scroll=0;},"controllers",true,23);y+=55;
    }
    if (game.touch) {
      button(
          tr("mapControls"), x, y, bw, 45, color(.15, .5, .95),
          [this] {
            draftLayout = savedLayout();
            editor = true;
            clearPointers();
          },
          "touch-editor", true, 25);
      y += 55;
    }
    endClip();
    rect((left+3)*scale,(top+ph-82)*scale,(outer-6)*scale,63*scale,color(.137,.2,.27));
    button(
        tr("saveSettings"), x, top+ph-70, bw, 50, color(.2, .7, .25),
        [this] { saveSettings(); }, "save-settings", true, 27);
    button(
        "x", 12, 12, 46, 46, color(.9, .2, .2), [this] { closeSettings(); },
        "settings-close");
    if (confirm) {
      rect(0, 0, w * scale, h * scale, color(0, 0, 0, .8));
      buttons.clear();
      text(tr("saveChanges"), w / 2 - 250, h / 2 - 170, 500, 80, 30);
      button(
          tr("save"), w / 2 - 150, h / 2 - 65, 300, 55, color(.2, .7, .25),
          [this] { saveSettings(); }, "confirm-save");
      button(
          tr("discard"), w / 2 - 150, h / 2 + 5, 300, 55, color(.9, .2, .2),
          [this] { finishSettings(); }, "confirm-discard");
      button(
          tr("cancel"), w / 2 - 150, h / 2 + 75, 300, 55, color(.15, .5, .95),
          [this] { confirm = false; }, "confirm-cancel");
    }
  }
  void drawMenu() {
    auto green = color(.2, .7, .25), blue = color(.15, .5, .95),
         red = color(.9, .2, .2), yellow = color(.95, .7, .1);
    if (game.state != "settings") {
      text("Tube Jumpers: Expanded", w / 2 - 330, 15, 660, 70, 42,
           {122, 122, 122, 255});
      text("Tube Jumpers: Expanded", w / 2 - 330, 10, 660, 70, 42);
    }
    if(game.state=="fontCoverage") {
      rect(0,0,w*scale,h*scale,color(.06,.09,.14));
      text("F Z E É P R S 5 2 0 O 1 I l · Música · Rápido · Configuração − +",20,8,w-40,50,28);
      std::set<UChar32> points;
      for(auto &[locale,dict]:data.texts)for(auto &[key,value]:dict.items())if(value.is_string()){auto str=value.get<std::string>();for(int32_t p=0;p<int32_t(str.size());){UChar32 cp;U8_NEXT(str.data(),p,int32_t(str.size()),cp);if(cp>=32)points.insert(cp);}}
      int i=0;for(auto cp:points){char bytes[5]={};int32_t n=0;U8_APPEND_UNSAFE(bytes,n,cp);std::string ch(bytes,n);int columns=20;double cw=(w-40)/columns;text(ch,20+(i%columns)*cw,70+(i/columns)*58,cw-4,50,30);++i;}
      return;
    }
    if (game.state == "title") {
      button(
          "", w / 2 - 125, h - 145, 250, 125, color(1, 1, 1),
          [this] {
            game.state = "modes";
            scroll = 0;
          },
          "play");
      sprite("PlayButton", (w / 2 - 45.78) * scale, (h - 136.25) * scale,
             105 * scale, 105 * scale);
      button(
          tr("achievements"), w / 2 - 100, h - 218, 200, 52, yellow,
          [this] {
            game.state = "achievements";
            scroll = 0;
          },
          "achievements", true, 26);
      button(
          "", w - 62, 12, 50, 50, blue,
          [this] {
            openSettings();
            scroll = 0;
          },
          "settings", true, 28);
      double gx = (w - 62 + 13) * scale, gy = (12 + 13) * scale,
             unit = 24. * scale / 21;
      for (auto r : std::vector<std::array<int, 4>>{{8, 1, 5, 5},
                                                    {8, 15, 5, 5},
                                                    {1, 8, 5, 5},
                                                    {15, 8, 5, 5},
                                                    {4, 4, 4, 4},
                                                    {13, 4, 4, 4},
                                                    {4, 13, 4, 4},
                                                    {13, 13, 4, 4},
                                                    {5, 5, 11, 11}})
        rect(gx + r[0] * unit, gy + r[1] * unit, r[2] * unit, r[3] * unit,
             color(1, 1, 1));
      rect(gx + 8 * unit, gy + 8 * unit, 5 * unit, 5 * unit, blue);
      text("1.0.0", w - 92, h - 34, 78, 24, 18);
      return;
    }
    rect(0, 0, w * scale, h * scale, color(0, 0, 0, .6));
    if (settingsOpen) {
      drawSettings();
      return;
    }
    button(
        "x", 12, 12, 46, 46, red,
        [this] {
          editing.clear();
          scroll = 0;
          game.state = game.state == "count"   ? "modes"
                       : game.state == "setup" ? "count"
                                               : "title";
        },
        "back");
    if (game.state == "modes") {
      std::vector<std::string> m = {"classic", "oneBoat", "fast"};
      for (int i = 0; i < 3; ++i)
        button(
            tr(m[i]), w / 2 - 190, h / 2 - 185 + i * 98, 380, 80,
            i == 0   ? data.uiColors["Main Menu"]["2 Players"]
            : i == 1 ? yellow
                     : green,
            [this, mode = m[i]] { game.chooseMode(mode); }, "mode-" + m[i]);
    } else if (game.state == "count") {
      for (int i = 0; i < 4; ++i) {
        int n = i + 1;
        button(
            tr("playerCount", {{"count", n}}),
            w / 2 + (i % 2 ? 128 : -128) - 112, h / 2 - 150 + (i / 2) * 155,
            224, 135,
            n == 1 ? color(.6, .25, .9)
                   : data.uiColors["Main Menu"][std::to_string(n) + " Players"],
            [this, n] { game.chooseCount(n); }, "count-" + std::to_string(n));
      }
    } else if (game.state == "setup") {
      double bw=std::min(790.,w*.96),x=(w-bw)/2,y=80-scroll;
      int columns=w<=680?1:2,rows=(int(game.setup.size())+columns-1)/columns;
      double cardHeight=207,inner=bw-38,cw=(inner-(columns-1)*10)/columns;
      double total=19+34.5+4+12+28.6+12+rows*cardHeight+(rows-1)*10+12+56.6+19;
      panelClip(x,80,bw,std::max(100.,h-100),total);y=80-scroll;
      rect(x*scale,(y+6)*scale,bw*scale,total*scale,color(16./255,21./255,35./255));
      rect(x*scale,y*scale,bw*scale,total*scale,color(17./255,21./255,30./255));
      rect((x+3)*scale,(y+3)*scale,(bw-6)*scale,(total-6)*scale,color(35./255,51./255,69./255));
      text(tr("setupLabel"),x+19,y+19,inner,34.5,30,{255,255,255,255},false);
      text(tr("colorHelp"),x+19,y+69.5,inner,28.6,22,{255,255,255,255},false);
      double gy=y+110.1;
      for(int i=0;i<int(game.setup.size());++i){auto &slot=game.setup[i];double cx=x+19+(i%columns)*(cw+10),cy=gy+(i/columns)*(cardHeight+10),tx=cx+84,tw=cw-96;
        rect(cx*scale,cy*scale,cw*scale,cardHeight*scale,color(99./255,131./255,155./255));
        rect((cx+2)*scale,(cy+2)*scale,(cw-4)*scale,(cardHeight-4)*scale,color(35./255,51./255,69./255));
        if(i)button(tr(slot.type=="ai"?"ai":"human"),tx,cy+12,tw,43,slot.type=="ai"?color(.6,.25,.9):green,[this,i]{game.toggleAI(i);},"ai-"+std::to_string(i),true,21);
        else text(tr("human"),tx,cy+12,tw,27,21,{255,255,255,255},false);
        playerPreview(slot.color,(cx+12)*scale,(cy+44)*scale,60*scale,120*scale);
        if(slot.type=="ai"){
          text(tr("difficulty",{{"number",i+1}}),tx,cy+58,tw,24,19,{255,255,255,255},false,false);
          button(tr(slot.aiDifficulty),tx,cy+89,tw,40,blue,[this,i]{auto &d=game.setup[i].aiDifficulty;d=d=="easy"?"medium":d=="medium"?"hard":"easy";},"difficulty-"+std::to_string(i),true,21);
        }else{
          text(tr("nameLabel",{{"number",i+1}}),tx,cy+58,tw,24,19,{255,255,255,255},false,false);
          field("name-"+std::to_string(i),slot.name,tx,cy+89,tw,43,[]{});
        }
        if(slot.type != "ai") button("■",tx,cy+149,tw,43,data.original["playerColors"][slot.color],[this,i]{if(game.setup[i].type != "ai") game.setSetupColor(i,game.setup[i].color+1);},"color-"+std::to_string(i),true,21);
      }
      button(tr("start"),x+19,gy+rows*cardHeight+(rows-1)*10+12,inner,56.6,green,[this]{editing.clear();if(!game.start())error=tr("invalidName");else scroll=0;},"start",true,24);
      endClip();
    } else if (game.state == "achievements") {
      double bw=std::min(740.,w-40),x=(w-bw)/2,top=80,inner=bw-38,tw=inner-92;
      rect(x*scale,top*scale,bw*scale,(h-top-20)*scale,color(.067,.082,.118));
      rect((x+3)*scale,(top+3)*scale,(bw-6)*scale,(h-top-26)*scale,color(.137,.2,.27));
      text(tr("achievements"),x+19,top+19,inner,38,30,{255,255,255,255},false);
      std::vector<double> heights;double content=0;
      for(auto &a:data.achievements){std::string id=a["id"],r=a["rarity"];double height=30*wrap(tr("achievement_"+id)+" · "+tr("rarity_"+r),tw,24).size()+27*wrap(tr("achievement_desc_"+id),tw,21).size()+54;heights.push_back(height);content+=height+12;}
      panelClip(x+16,top+65,bw-32,std::max(50.,h-top-103),std::max(0.,content-12));
      double y=top+65-scroll;int index=0;
      for(auto &a:data.achievements){std::string id=a["id"],r=a["rarity"];double height=heights[index++];bool unlocked=game.achievements.value["unlocked"].contains(id);buttons.push_back({{float(x+19),float(y),float(inner),float(height)},"achievement-"+id,"",[]{},true});if(y+height<top+65||y>h-38){y+=height+12;continue;}auto border=unlocked?rarityColor(r):color(127./255,137./255,146./255);
        rect((x+19)*scale,y*scale,inner*scale,height*scale,border);
        rect((x+22)*scale,(y+3)*scale,(inner-6)*scale,(height-6)*scale,unlocked?color(35./255,75./255,72./255):color(51./255,60./255,68./255));
        drawAchievementIcon(id,x+34,y+15,60,border,!unlocked);
        auto title=tr("achievement_"+id)+" · "+tr("rarity_"+r);wrapped(title,x+110,y+15,tw,24);double dy=y+15+30*wrap(title,tw,24).size();
        wrapped(tr("achievement_desc_"+id),x+110,dy+6,tw,21);
        double progress=std::min(a["target"].get<double>(),game.achievements.value["counters"].value(a["counter"].get<std::string>(),0.));
        text(tr(unlocked?"unlocked":"locked")+" · "+std::to_string(int(progress))+" / "+std::to_string(a["target"].get<int>()),x+110,y+height-34,tw,24,19,{213,226,240,255},false,false);y+=height+12;
      }
      endClip();
    }
  }

  void drawAchievementIcon(const std::string &id,double x,double y,double side,const Json &border,bool grayscale=false) {
    rect(x*scale,y*scale,side*scale,side*scale,border);
    rect((x+3)*scale,(y+3)*scale,(side-6)*scale,(side-6)*scale,color(.06,.1,.15));
    auto key="achievement-art-"+id+(grayscale?"-locked":"-unlocked");
    if(!textures.contains(key)){
      auto surface=SDL_CreateRGBSurfaceWithFormat(0,32,32,32,SDL_PIXELFORMAT_RGBA32);if(!surface)throw std::runtime_error(SDL_GetError());SDL_FillRect(surface,nullptr,0);
      for(auto&r:achievementArt.at(id)){++iconRects;auto hex=r.at("color").get<std::string>();int rgb=std::stoi(hex.substr(1),nullptr,16);if(grayscale){int g=int(.2126*((rgb>>16)&255)+.7152*((rgb>>8)&255)+.0722*(rgb&255));rgb=g*0x10101;}
        SDL_Rect area{int(r.at("x").get<double>()),int(r.at("y").get<double>()),int(r.at("w").get<double>()),int(r.at("h").get<double>())};SDL_FillRect(surface,&area,SDL_MapRGBA(surface->format,(rgb>>16)&255,(rgb>>8)&255,rgb&255,255));}
      auto t=SDL_CreateTextureFromSurface(renderer,surface);SDL_FreeSurface(surface);if(!t)throw std::runtime_error(SDL_GetError());textures[key]={t,32,32};
    }sprite(key,(x+3)*scale,(y+3)*scale,(side-6)*scale,(side-6)*scale);

  }
  void drawGame() {
    auto green = color(.2, .7, .25), blue = color(.15, .5, .95),
         red = color(.9, .2, .2);
    text(std::to_string(int(roundEven(game.finalDistance.is_number()
                                          ? game.finalDistance.get<double>()
                                          : game.distance))) +
             " m",
         w - 185, 8, 172, 45, 36);
    if (game.state == "ready") {
      text(tr("readyHelp"), w / 2 - 330, 24, 660, 80, 40);
      std::vector<int> humans;
      for (auto &p : game.players)
        if (p.type == "human")
          humans.push_back(p.id);
      for (int j = 0; j < int(humans.size()); ++j) {
        int i = humans[j];
        double x = w * (j + .5) / humans.size();
        std::string key=pads.label(-1,pads.action(i));
        for(auto &[id,d]:pads.devices)if(d.slot==i)key=pads.label(id,pads.action(i));
        if (!game.touch)
          button(
              key, x - 45, h - 100, 90, 80,
              data.original["playerColors"][game.setup[i].color],
              [this, i] { game.ready(i); }, "ready-" + std::to_string(i),
              !game.players[i].ready, 28);
      }
    }
    if (settingsOpen) {
      rect(0, 0, w * scale, h * scale, color(0, 0, 0, .6));
      drawSettings();
      return;
    }
    if (game.state == "paused" || game.pauseOverlay) {
      rect(0, 0, w * scale, h * scale, color(0, 0, 0, .6));
      button(
          tr("resume"), w / 2 - 180, h / 2 - 140, 360, 80, green,
          [this] { game.resume(); }, "resume");
      button(
          tr("settings"), w / 2 - 180, h / 2 - 38, 360, 80, blue,
          [this] { openSettings(); }, "pause-settings");
      button(
          tr("menu"), w / 2 - 180, h / 2 + 64, 360, 80, red,
          [this] { localMenu(); }, "menu");
    }
    if (game.state == "over") {
      rect(0, 0, w * scale, h * scale, color(0, 0, 0, .65));
      auto winner=std::find_if(game.players.begin(),game.players.end(),[&](auto&p){return p.id==game.winner;});
      bool showWinner=game.mode!="fast"&&winner!=game.players.end()&&game.winner>=0;
      auto title =
          game.mode == "fast"
              ? tr(game.players.size() > 1 ? "fastTeamLost" : "fastSoloLost")
          : showWinner
              ? tr("winner", {{"name", winner->name}})
              : tr("gameOver");
      double bw=std::min(660.,w-40),x=(w-bw)/2,ph=showWinner?500:380,top=std::max(80.,(h-ph)/2);
      rect(x*scale,top*scale,bw*scale,ph*scale,color(.067,.082,.118));rect((x+3)*scale,(top+3)*scale,(bw-6)*scale,(ph-6)*scale,color(.137,.2,.27));
      double titleY=top+18;for(auto &line:wrap(title,bw-40,30)){text(line,x+20,titleY,bw-40,38,30,{255,255,255,255},false,true);titleY+=38;}double y=std::max(top+72,titleY+8);
      resultTitle=title;resultPreview=showWinner?winner->id:-1;
      if(showWinner){int tint=0;double best=1e30;for(int i=0;i<int(data.original["playerColors"].size());i++){auto c=data.original["playerColors"][i];double d=std::abs(c["r"].get<double>()-winner->pants["r"].get<double>())+std::abs(c["g"].get<double>()-winner->pants["g"].get<double>())+std::abs(c["b"].get<double>()-winner->pants["b"].get<double>());if(d<best){best=d;tint=i;}}playerPreview(tint,(w/2-32)*scale,y*scale,64*scale,128*scale);y+=136;}
      text(tr("finalDistance",{{"distance",int(roundEven(game.finalDistance.is_number()?game.finalDistance.get<double>():game.distance))}}),x+20,y,bw-40,50,32,{255,255,255,255},false);y+=58;
      text(tr("runTime",{{"seconds",int(game.result.value("durationMs",0.)/1000)}}),x+20,y,bw-40,36,23,{255,255,255,255},false);y+=48;
      button(tr("menu"),x+19,y,bw-38,50,red,[this]{localMenu();},"menu",true,24);y+=62;
      button(tr("again"),x+19,y,bw-38,50,green,[this]{game.start();},"again",true,24);

    }
    if (game.mode == "fast" && !game.gameOver) {
      int i = 0;
      for (auto &p : game.players)
        if (!p.active && std::isfinite(p.respawnAt)) {
          int seconds = int(std::ceil(p.respawnAt - game.time));
          text(tr("respawnIn", {{"name", p.name},
                                {"timer", std::to_string(seconds / 60) + ":" +
                                              (seconds % 60 < 10 ? "0" : "") +
                                              std::to_string(seconds % 60)}}),
               20, 60 + i++ * 35, 400, 30, 22);
        }
    }
    if (game.touch && (game.state == "ready" || game.state == "playing")) {
      for (int i = 0; i < 4; ++i)
        if (localControl(i)) {
          auto r = controlRect(i);
          rect(r.x, r.y, r.w, r.h,
               data.original["playerColors"][localColor(i)]);
          if (game.held[i])
            rect(r.x + 4, r.y + 4, r.w - 8, r.h - 8, color(1, 1, 1, .25));
        }
      if (game.state == "playing")
        button(
            "Ⅱ", w - 62, 60, 50, 50, blue,
            [this] {
              clearPointers();
              game.pause();
            },
            "touch-pause");
    }
    if (SDL_GetTicks64() / 1000. > toastEnd &&
        !game.achievements.queue.empty()) {
      toast = game.achievements.queue.front();
      game.achievements.queue.erase(game.achievements.queue.begin());
      toastEnd = SDL_GetTicks64() / 1000. + 4.2;
    }
    if (!settingsOpen&&!game.pauseOverlay&&(game.state=="playing"||game.state=="paused")&&!toast.empty()&&SDL_GetTicks64()/1000.<toastEnd) {
      std::string rarity="common";for(auto&a:data.achievements)if(a["id"]==toast)rarity=a["rarity"];
      double tx=w*.05,ty=h-92,bw=std::min(424.,w*.9);auto c=rarityColor(rarity);
      rect(tx*scale,ty*scale,bw*scale,80*scale,c);rect((tx+4)*scale,(ty+4)*scale,(bw-8)*scale,72*scale,color(.094,.231,.235,.95));
      drawAchievementIcon(toast,tx+12,ty+22,32,c);
      wrapped(tr("unlocked")+" · "+tr("achievement_"+toast)+" · "+tr("rarity_"+rarity),tx+58,ty+10,bw-70,17);
    }
  }

  void draw() {
    int width, height;
    SDL_GetWindowSize(window, &width, &height);
    scale = game.touch ? std::min({1., width / 390., height / 340.})
                       : std::min({1., width / 800., height / 600.});
    if(!game.touch&&settingsOpen)scale=std::min(width/1280.,height/720.);
    w = width / scale;
    h = height / scale;
    auto oldFocus=(focus>=0&&focus<int(buttons.size()))?buttons[focus].id:std::string();
    buttons.clear();sliders.clear();contentClip.reset();scrollable=false;scrollLimit=0;endClip();
    if(width!=logicalWidth||height!=logicalHeight){SDL_RenderSetLogicalSize(renderer,width,height);logicalWidth=width;logicalHeight=height;}
    auto context=game.state+"/"+(settingsOpen?"settings":"")+(confirm?"confirm":"")+(padSettingsOpen?"pads":"")+(editor?"editor":"");
    bool changed=context!=focusContext;
    if(changed){if(!focusContext.empty())focusMemory[focusContext]=oldFocus;focusContext=context;pads.clear();}
    auto drawStart=SDL_GetPerformanceCounter();drawWorld();worldMs=milliseconds(drawStart);auto uiStart=SDL_GetPerformanceCounter();
    if (editor) {
      editorScreen();
    } else if (game.scene == "menu")
      drawMenu();
    else
      drawGame();
    endClip();



    if (!error.empty())
      text(error, w / 2 - 300, h - 50, 600, 42, 22, {255, 100, 100, 255});
    if(changed||focus>=int(buttons.size())||(!buttons.empty()&&!buttons[focus].enabled)) {
      std::vector<std::string> preferred;
      if(focusMemory.contains(context))preferred.push_back(focusMemory[context]);
      if(confirm)preferred.push_back("confirm-cancel");
      else if(padSettingsOpen)preferred.push_back("pad-device-0");
      else if(settingsOpen)preferred.push_back("settings-language");
      else if(game.state=="over")preferred.push_back("again");
      else if(game.state=="paused"||game.pauseOverlay)preferred.push_back("resume");
      else if(game.state=="setup")preferred.push_back("name-0");
      else if(game.state=="modes")preferred.push_back("mode-classic");
      else if(game.state=="count")preferred.push_back("count-2");
      else if(game.state=="achievements"&&!data.achievements.empty())preferred.push_back("achievement-"+data.achievements[0]["id"].get<std::string>());
      else if(game.state=="title")preferred.push_back("play");
      focus=-1;for(auto&id:preferred){for(int i=0;i<int(buttons.size());i++)if(buttons[i].id==id&&buttons[i].enabled){focus=i;break;}if(focus>=0)break;}
      if(focus<0){double best=1e30;for(int i=0;i<int(buttons.size());i++){auto&b=buttons[i];if(!b.enabled||b.id=="back"||b.id=="settings-close"||b.id=="credits")continue;auto r=b.rect;double score=std::abs(r.x+r.w/2-w/2)+std::abs(r.y+r.h/2-h/2);if(score<best){best=score;focus=i;}}}
      if(focus<0)focus=0;
    }
    if(focusVisible&&focus<int(buttons.size())) {
      auto r=buttons[focus].rect;bool card=buttons[focus].id.starts_with("achievement-");
      if(card&&contentClip){auto c=*contentClip;SDL_Rect clip{int(c.x*scale),int(c.y*scale),int(c.w*scale),int(c.h*scale)};SDL_RenderSetClipRect(renderer,&clip);}
      // Integer exterior black separation + solid white ring. Independent of hover.
      int thickness=std::max(2,int(std::round(3*scale)));int x=int(std::round(r.x*scale)),y=int(std::round(r.y*scale)),bw=int(std::round(r.w*scale)),bh=int(std::round(r.h*scale));
      SDL_SetRenderDrawColor(renderer,0,0,0,255);SDL_Rect outer{x-thickness-2,y-thickness-2,bw+2*thickness+4,bh+2*thickness+4};SDL_RenderDrawRect(renderer,&outer);
      SDL_SetRenderDrawColor(renderer,255,255,255,255);for(int i=1;i<=thickness;i++){SDL_Rect ring{x-i,y-i,bw+2*i,bh+2*i};SDL_RenderDrawRect(renderer,&ring);}endClip();
    }
    uiMs=milliseconds(uiStart);auto presentStart=SDL_GetPerformanceCounter();SDL_RenderPresent(renderer);presentMs=milliseconds(presentStart);
  }
  std::string keyCode(SDL_Scancode s) {
    if (s >= SDL_SCANCODE_A && s <= SDL_SCANCODE_Z)
      return "Key" + std::string(1, char('A' + s - SDL_SCANCODE_A));
    if (s >= SDL_SCANCODE_1 && s <= SDL_SCANCODE_9)
      return "Digit" + std::to_string(s - SDL_SCANCODE_1 + 1);
    if (s == SDL_SCANCODE_0)
      return "Digit0";
    if (s == SDL_SCANCODE_SPACE)
      return "Space";
    if (s == SDL_SCANCODE_LEFT)
      return "ArrowLeft";
    if (s == SDL_SCANCODE_RIGHT)
      return "ArrowRight";
    if (s == SDL_SCANCODE_UP)
      return "ArrowUp";
    if (s == SDL_SCANCODE_DOWN)
      return "ArrowDown";
    return "";
  }
  void activate(int index) {
    if (index < 0 || index >= int(buttons.size()) || !buttons[index].enabled)
      return;
    auto fn = buttons[index].action;
    const auto &id=buttons[index].id;
    if(game.touch&&!game.testMode&&immersiveFailures<2&&(id=="play"||id.starts_with("mode-")||id.starts_with("count-")||id=="start"||id=="resume")&&!(SDL_GetWindowFlags(window)&SDL_WINDOW_FULLSCREEN)){if(SDL_SetWindowFullscreen(window,SDL_WINDOW_FULLSCREEN_DESKTOP)!=0)++immersiveFailures;else{immersiveFailures=0;clearPointers();}}

    finishText(true);
    error.clear();
    audio->trigger("button");
    try{fn();}catch(const std::exception &e){error=tr(e.what());}
  }
  bool pointIn(const SDL_FRect &r, double x, double y) {
    return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
  }
  void pointerDown(int64_t id, double x, double y) {
    focusVisible=false;
    if(settingsOpen&&!editor&&!confirm)for(auto &[r,key]:sliders)if(pointIn(r,x/scale,y/scale)){sliderPointer=id;sliderBounds=r;sliderKey=key;settingsDraft[key]=int(std::round(clamp((x/scale-r.x)/r.w,0,1)*100));audio->volumes(settingsDraft);return;}
    if (editor) {
      for (int i = 0; i < 4; ++i)
        if (pointIn(controlRect(i, true), x, y)) {
          pointers[id] = {i, x, y};
          anchor(i);
          return;
        }
    } else if (game.touch && game.scene == "game" && !settingsOpen &&
               (game.state == "ready" || game.state == "playing")) {
      for (int i = 0; i < 4; ++i)
        if (localControl(i) && !game.pauseOverlay && pointIn(controlRect(i), x, y)) {
          pointers[id] = {i, x, y};
          game.held[i] = true;
          game.pressed[i] = true;
          return;
        }
    }
    for (int i = int(buttons.size()) - 1; i >= 0; --i)
      if (pointIn(buttons[i].rect, x / scale, y / scale) && (!contentClip || !scrollable || pointIn(*contentClip,x/scale,y/scale) || buttons[i].id=="save-settings" || buttons[i].id=="settings-close" || buttons[i].id=="back")) {
        focus = i;
        activate(i);
        return;
      }
    editing.clear();
  }
  void anchor(int slot) {
    std::vector<Pointer> pts;
    for (auto &[id, p] : pointers)
      if (p.slot == slot)
        pts.push_back(p);
    if (pts.empty()) {
      gestures.erase(slot);
      return;
    }
    auto origin = draftLayout[slot];
    if (pts.size() == 1)
      gestures[slot] = {{"origin", origin},
                        {"x", pts[0].x},
                        {"y", pts[0].y},
                        {"distance", 0}};
    else
      gestures[slot] = {
          {"origin", origin},
          {"x", (pts[0].x + pts[1].x) / 2},
          {"y", (pts[0].y + pts[1].y) / 2},
          {"distance",
           std::max(1., std::hypot(pts[0].x - pts[1].x, pts[0].y - pts[1].y))}};
  }
  void pointerMove(int64_t id, double x, double y) {
    if(sliderPointer&&*sliderPointer==id){settingsDraft[sliderKey]=int(std::round(clamp((x/scale-sliderBounds.x)/sliderBounds.w,0,1)*100));audio->volumes(settingsDraft);return;}
    if (!editor || !pointers.count(id))
      return;
    auto &point = pointers.at(id);
    point.x = x;
    point.y = y;
    int slot = point.slot;
    auto g = gestures.at(slot), origin = g["origin"];
    std::vector<Pointer> pts;
    for (auto &[key, p] : pointers)
      if (p.slot == slot)
        pts.push_back(p);
    double nx = x, ny = y, s = origin.value("scale", 1.);
    if (pts.size() >= 2) {
      nx = (pts[0].x + pts[1].x) / 2;
      ny = (pts[0].y + pts[1].y) / 2;
      s = clamp(s * std::hypot(pts[0].x - pts[1].x, pts[0].y - pts[1].y) /
                    g["distance"].get<double>(),
                .65, 1.65);
    }
    Json pos = {{"x", origin["x"].get<double>() +
                          (nx - g["x"].get<double>()) / (w * scale)},
                {"y", origin["y"].get<double>() +
                          (ny - g["y"].get<double>()) / (h * scale)},
                {"scale", s}};
    auto center = clampCenter(
        pos, w * scale, h * scale,
        scaledButtonSize(buttonSize(w * scale), s, w * scale, h * scale), true);
    draftLayout[slot] = {{"x", center["x"].get<double>() / (w * scale)},
                         {"y", center["y"].get<double>() / (h * scale)},
                         {"scale", s}};
  }
  void pointerUp(int64_t id) {
    if(sliderPointer&&*sliderPointer==id){sliderPointer.reset();return;}
    if (!pointers.count(id))
      return;
    int slot = pointers[id].slot;
    pointers.erase(id);
    if (editor)
      anchor(slot);
    else {
      bool any = false;
      for (auto &[key, p] : pointers)
        if (p.slot == slot)
          any = true;
      game.held[slot] = any;
    }
  }
  void back() {
    if(!editing.empty()){finishText(false);}
    else if(padSettingsOpen){padSettingsOpen=false;padCapture=-1;scroll=0;clearPointers();}
    else if(editor){editor=false;clearPointers();}
    else if(settingsOpen)closeSettings();
    else if(game.pauseOverlay||game.state=="paused"){clearPointers();game.resume();}
    else if(game.state=="playing"){clearPointers();game.pause();}
    else if(game.state=="over"){localMenu();}
    else if(game.scene=="menu"){game.state=game.state=="setup"?"count":game.state=="count"?"modes":"title";editing.clear();scroll=0;}
  }
  void handle(const SDL_Event &e) {
    if(!editing.empty()&&(e.type==SDL_TEXTINPUT||e.type==SDL_TEXTEDITING||e.type==SDL_KEYDOWN)) {
      if(e.type==SDL_TEXTINPUT)textEdit.insert(e.text.text);
      else if(e.type==SDL_TEXTEDITING)textEdit.composition=e.edit.text;
      else {auto key=e.key.keysym.scancode;bool ctrl=e.key.keysym.mod&KMOD_CTRL,shift=e.key.keysym.mod&KMOD_SHIFT;
        if(key==SDL_SCANCODE_BACKSPACE)textEdit.erase();else if(key==SDL_SCANCODE_DELETE)textEdit.erase(true);
        else if(key==SDL_SCANCODE_RETURN)finishText(true);else if(key==SDL_SCANCODE_ESCAPE)finishText(false);
        else if(key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_RIGHT)textEdit.move(key==SDL_SCANCODE_LEFT?-1:1,shift);
        else if(key==SDL_SCANCODE_HOME||key==SDL_SCANCODE_END){textEdit.cursor=key==SDL_SCANCODE_HOME?0:textEdit.value.size();if(!shift)textEdit.anchor=textEdit.cursor;}
        else if(ctrl&&key==SDL_SCANCODE_A){textEdit.anchor=0;textEdit.cursor=textEdit.value.size();}
        else if(ctrl&&key==SDL_SCANCODE_V){auto value=SDL_GetClipboardText();if(value){textEdit.insert(value);SDL_free(value);}}
      }return;
    }
    if (e.type == SDL_QUIT)
      quit = true;
    else if (e.type == SDL_CONTROLLERDEVICEADDED)
      openController(e.cdevice.which);
    else if (e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP || e.type == SDL_CONTROLLERAXISMOTION) {
      if(!pads.event(e)) return;
      focusVisible=true;
      auto id=e.cbutton.which; int b=e.cbutton.button;
      if(!windowFocused) return;
      if(padCapture>=0) {
        if(b==SDL_CONTROLLER_BUTTON_START||b==SDL_CONTROLLER_BUTTON_BACK) padCapture=-1;
        else if(Controllers::allowed(SDL_GameControllerButton(b))) { padDraft["actions"][padCapture]=SDL_GameControllerGetStringForButton(SDL_GameControllerButton(b)); padCapture=-1; }
        clearPointers(); return;
      }
      if(b==SDL_CONTROLLER_BUTTON_START) {
        if(!editing.empty()) finishText(true);
        else if(!padSettingsOpen&&!settingsOpen&&(game.state=="playing"||game.state=="paused"||game.pauseOverlay))back();
      } else if(menuInput()) {
        if(b==pads.backButton()) back();
        else if(b==pads.confirmButton()) { activate(focus); }
      }
    }
    else if (e.type == SDL_CONTROLLERDEVICEREMOVED) {
      pads.remove(e.cdevice.which);clearPointers();
      if(game.state=="playing"&&!game.online)game.pause();
    } else if (e.type == SDL_WINDOWEVENT) {
      if(e.window.event==SDL_WINDOWEVENT_CLOSE){clearPointers();quit=true;return;}
      if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST ||
          e.window.event == SDL_WINDOWEVENT_HIDDEN) {
        windowFocused=false; clearPointers();
        game.accumulator = 0;
      }
      if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED || e.window.event == SDL_WINDOWEVENT_SHOWN) {windowFocused=true;clearPointers();}
      if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
        clearPointers();
        scroll = 0;
      }
    } else if (e.type == SDL_MOUSEWHEEL) {
      if(scrollable&&!confirm&&!padSettingsOpen)scroll=std::clamp(scroll-e.wheel.y*45,0,scrollLimit);
    }
    else if (e.type == SDL_MOUSEBUTTONDOWN &&
             e.button.which != SDL_TOUCH_MOUSEID)
      pointerDown(-1, e.button.x, e.button.y);
    else if (e.type == SDL_MOUSEBUTTONUP)
      pointerUp(-1);
    else if (e.type == SDL_MOUSEMOTION)
      pointerMove(-1, e.motion.x, e.motion.y);
    else if (e.type == SDL_FINGERDOWN)
      pointerDown(e.tfinger.fingerId, e.tfinger.x * w * scale,
                  e.tfinger.y * h * scale);
    else if (e.type == SDL_FINGERMOTION)
      pointerMove(e.tfinger.fingerId, e.tfinger.x * w * scale,
                  e.tfinger.y * h * scale);
    else if (e.type == SDL_FINGERUP)
      pointerUp(e.tfinger.fingerId);
    else if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
      bool down = e.type == SDL_KEYDOWN;
      auto code = keyCode(e.key.keysym.scancode);
      if(!down){for(int i=0;i<4;i++)if(game.settings["bindings"][i]==code){keyboard[i]=false;game.held[i]=false;}return;}
      if(bindingCapture<0 && (e.key.repeat || (e.key.keysym.mod&(KMOD_CTRL|KMOD_ALT|KMOD_GUI))))return;
      if (bindingCapture >= 0 && down) {
        if (e.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
          bindingCapture = -1;
          return;
        }
        auto bindings = settingsDraft["bindings"];
        bindings[bindingCapture] = code;
        if (!e.key.repeat &&
            !(e.key.keysym.mod & (KMOD_CTRL | KMOD_ALT | KMOD_GUI)) &&
            validBindings(bindings)) {
          settingsDraft["bindings"] = bindings;
          bindingCapture = -1;
          error.clear();
        } else
          error = tr("bindingConflict");
        return;
      }
      if (down && e.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
        back();
        return;
      }
      if(menuInput() && editing.empty() && (e.key.keysym.scancode==SDL_SCANCODE_DOWN||e.key.keysym.scancode==SDL_SCANCODE_UP||e.key.keysym.scancode==SDL_SCANCODE_LEFT||e.key.keysym.scancode==SDL_SCANCODE_RIGHT)) {
        navigate(e.key.keysym.scancode==SDL_SCANCODE_RIGHT?1:e.key.keysym.scancode==SDL_SCANCODE_LEFT?-1:0,e.key.keysym.scancode==SDL_SCANCODE_DOWN?1:e.key.keysym.scancode==SDL_SCANCODE_UP?-1:0);return;
      }
      if (down && e.key.keysym.scancode == SDL_SCANCODE_TAB) {
        focusVisible=true;
        for(size_t i=0;i<buttons.size();++i){focus=(focus+((e.key.keysym.mod&KMOD_SHIFT)?-1:1)+int(buttons.size()))%std::max(1,int(buttons.size()));if(buttons[focus].enabled)break;}
        return;
      }
      if (down && e.key.keysym.scancode == SDL_SCANCODE_RETURN) {
        activate(focus);
        return;
      }
      for (int i = 0; i < 4; i++)
        if (game.settings["bindings"][i] == code) {
          if (down && !e.key.repeat && !game.held[i])
            game.pressed[i] = true;
          keyboard[i] = down;
          game.held[i] = down;
        }
    }
  }
  void gamepad() {
    game.held = keyboard;
    for (auto &[id, p] : pointers)
      if (!editor && p.slot >= 0 && p.slot < 4)
        game.held[p.slot] = true;
    if(menuInput()) {
      auto [dx,dy]=pads.navigation(navigationTime);
      if(dx||dy){if(!editing.empty())finishText(true);navigate(dx,dy);}
    }
    for(auto &[id,d]:pads.devices) {
      if(d.slot<0)continue;
      bool action=pads.held(d);
      if(windowFocused&&!menuInput()&&localControl(d.slot)&&action) { game.held[d.slot]=true; }
      if(windowFocused&&game.state=="ready"&&!settingsOpen&&localControl(d.slot)&&action)game.pressed[d.slot]=true;
    }
    if(!windowFocused||!editing.empty()||settingsOpen||padSettingsOpen||game.pauseOverlay||game.state=="paused")game.held.fill(false);
  }

  void capture(const std::string &path) {
    int width, height;
    SDL_GetRendererOutputSize(renderer, &width, &height);
    auto surface = SDL_CreateRGBSurfaceWithFormat(0, width, height, 32,
                                                  SDL_PIXELFORMAT_RGBA32);
    if (!surface ||
        SDL_RenderReadPixels(renderer, nullptr, SDL_PIXELFORMAT_RGBA32,
                             surface->pixels, surface->pitch) < 0)
      throw std::runtime_error("Screenshot capture failed");
    if (SDL_SaveBMP(surface, path.c_str()) != 0) {
      SDL_FreeSurface(surface);
      throw std::runtime_error("Screenshot write failed");
    }
    SDL_FreeSurface(surface);
  }
};
} // namespace
int runApp(const AppOptions &o) {
  SDL_SetMainReady();
#if defined(_WIN32) && defined(SDL_HINT_WINDOWS_DPI_AWARENESS)
  SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
#endif
  Uint32 init=SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_EVENTS;
#ifndef __SWITCH__
  init|=SDL_INIT_GAMECONTROLLER;
#endif
  if (SDL_Init(init) != 0)
    throw std::runtime_error(SDL_GetError());
  if (TTF_Init() != 0) {
    SDL_Quit();
    throw std::runtime_error(TTF_GetError());
  }
  int result = 0;
  try {
    AppOptions resolved = o;
    if (o.root == ".") {
      char *base = SDL_GetBasePath();
      if (base) {
        std::filesystem::path executable = std::filesystem::u8path(base);
        SDL_free(base);
        for (auto candidate :
             {executable, executable / "..", executable / "../share/tubejumpers"})
          if (std::filesystem::exists(candidate / "data")) {
            resolved.root = std::filesystem::weakly_canonical(candidate);
            break;
          }
      }
    }
    App app(resolved);
    if(!o.frames){auto progressStorage=std::make_shared<Storage>(resolved.saveDirectory.empty()?App::defaultSave():resolved.saveDirectory);
      app.progressWriter=std::make_unique<AsyncProgress>([progressStorage](const Json& snapshot){return progressStorage->write("tubejumpers.expanded.achievements",snapshot);});
      app.game.achievements.persist=[&](const Json&){app.progressDirty=true;};}

    app.smoothMotion=!o.frames;
    if(app.smoothMotion)app.game.beforeVisualStep=[&]{app.captureVisual();};
    Json scripted = o.events.empty() ? Json::array() : loadJson(o.events);
    Json observations = Json::array(), performance=Json::array();
    std::map<int,SDL_Joystick*> virtualPads;
    auto previous = SDL_GetPerformanceCounter();
    int frames = 0;
    std::error_code diagnosticError;bool diagnostic=std::filesystem::exists(resolved.saveDirectory/"performance.enabled",diagnosticError);
    SDL_RendererInfo pacingInfo{};SDL_GetRendererInfo(app.renderer,&pacingInfo);
    const double frequency=double(SDL_GetPerformanceFrequency());
    const double period=frequency/60.;double deadline=SDL_GetPerformanceCounter();
    const bool vsync=(pacingInfo.flags&SDL_RENDERER_PRESENTVSYNC)&&(pacingInfo.flags&SDL_RENDERER_ACCELERATED);
    struct Sample{double start,interval,presentInterval,input,simulation,world,ui,present,total,wait,backlog;int substeps,entities,particles,waves;uint64_t misses;char state[32];};
    std::vector<Sample> samples;if(diagnostic)samples.reserve(36000);
    uint64_t lastStart=0,lastPresent=0;

    auto initialDraw=SDL_GetPerformanceCounter();app.draw();double firstDrawMs=App::milliseconds(initialDraw);
    while (!app.quit) {
      auto frameStart=SDL_GetPerformanceCounter();
#ifdef __SWITCH__
      auto native=app.pads.pollNative();
      if(native.changed){app.controllersDirty=true;app.clearPointers();if(native.removed&&app.game.state=="playing")app.game.pause();}for(auto&e:native.events)app.handle(e);
#endif
#ifdef __SWITCH__
      if(!appletMainLoop())break;
#endif
      for (auto &row : scripted) {
        if (row.at("frame") != frames)
          continue;
        auto type = row.at("type").get<std::string>();
        SDL_Event event{};
        if(type=="controllerAdd") {
          int index=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,SDL_CONTROLLER_AXIS_MAX,SDL_CONTROLLER_BUTTON_MAX,0);
          if(index<0)throw std::runtime_error(SDL_GetError());
          virtualPads[row.value("device",0)]=SDL_JoystickOpen(index);app.openController(index);
        } else if(type=="controllerButton"||type=="controllerAxis") {
          auto joy=virtualPads.at(row.value("device",0));
          if(type=="controllerButton")SDL_JoystickSetVirtualButton(joy,SDL_GameControllerGetButtonFromString(row.at("button").get<std::string>().c_str()),row.value("down",false));
          else SDL_JoystickSetVirtualAxis(joy,SDL_GameControllerGetAxisFromString(row.at("axis").get<std::string>().c_str()),row.at("value"));
          SDL_JoystickUpdate();
        } else if(type=="controllerRemove") {
          auto joy=virtualPads.at(row.value("device",0));auto id=SDL_JoystickInstanceID(joy);int index=-1;for(int j=0;j<SDL_NumJoysticks();++j)if(SDL_JoystickGetDeviceInstanceID(j)==id)index=j;
          SDL_JoystickClose(joy);virtualPads.erase(row.value("device",0));if(index>=0)SDL_JoystickDetachVirtual(index);
        } else if(type=="qaResult"&&o.seeded&&o.frames) {
          app.game.chooseMode(row.at("mode"));app.game.chooseCount(row.at("count"));app.game.start();for(int i=0;i<int(app.game.players.size());i++)app.game.ready(i);
          int winner=row.value("winner",-1);app.game.winner=winner;app.game.gameOver=true;app.game.state="over";app.game.finalDistance=123.;app.game.result={{"durationMs",90000}};
          if(row.value("ai",false)&&winner>=0)app.game.setup[winner].type="ai";
        } else if(type=="locale"&&o.seeded&&o.frames){app.game.locale=row.at("locale");
        } else if(type=="unlock"&&o.seeded&&o.frames){app.game.achievements.value["unlocked"][row.at("id").get<std::string>()]=true;app.game.achievements.queue.push_back(row.at("id"));
        } else if(type=="clickId") {
          for(auto &button:app.buttons)if(button.id==row.at("id").get<std::string>()){event.type=SDL_MOUSEBUTTONDOWN;event.button.button=SDL_BUTTON_LEFT;event.button.x=int((button.rect.x+button.rect.w/2)*app.scale);event.button.y=int((button.rect.y+button.rect.h/2)*app.scale);SDL_PushEvent(&event);event.type=SDL_MOUSEBUTTONUP;SDL_PushEvent(&event);break;}
        } else if(type=="wheel") {event.type=SDL_MOUSEWHEEL;event.wheel.y=row.at("y");SDL_PushEvent(&event);
        } else if (type == "click") {
          event.type = SDL_MOUSEBUTTONDOWN;
          event.button.button = SDL_BUTTON_LEFT;
          event.button.x = row.at("x");
          event.button.y = row.at("y");
          SDL_PushEvent(&event);
          event.type = SDL_MOUSEBUTTONUP;
          SDL_PushEvent(&event);
        } else if (type == "keyDown" || type == "keyUp") {
          event.type = type == "keyDown" ? SDL_KEYDOWN : SDL_KEYUP;
          event.key.keysym.scancode =
              SDL_GetScancodeFromName(row.at("key").get<std::string>().c_str());
          event.key.keysym.sym =
              SDL_GetKeyFromScancode(event.key.keysym.scancode);
          SDL_PushEvent(&event);
        } else if (type == "text") {
          event.type = SDL_TEXTINPUT;
          auto text = row.at("text").get<std::string>();
          SDL_strlcpy(event.text.text, text.c_str(), sizeof(event.text.text));
          SDL_PushEvent(&event);
        } else if (type == "touchDown" || type == "touchMove" ||
                   type == "touchUp") {
          event.type = type == "touchDown"   ? SDL_FINGERDOWN
                       : type == "touchMove" ? SDL_FINGERMOTION
                                             : SDL_FINGERUP;
          event.tfinger.fingerId = row.at("id");
          event.tfinger.x = row.at("x");
          event.tfinger.y = row.at("y");
          SDL_PushEvent(&event);
        } else if(type=="windowClose") {event.type=SDL_WINDOWEVENT;event.window.event=SDL_WINDOWEVENT_CLOSE;SDL_PushEvent(&event);
        } else if (type == "focusLost" || type=="focusGained") {
          event.type = SDL_WINDOWEVENT;
          event.window.event = type=="focusLost"?SDL_WINDOWEVENT_FOCUS_LOST:SDL_WINDOWEVENT_FOCUS_GAINED;
          SDL_PushEvent(&event);
        } else if (type == "resize")
          SDL_SetWindowSize(app.window, row.at("width"), row.at("height"));
      }
      SDL_Event e;
      while (SDL_PollEvent(&e))
        app.handle(e);
      auto now = SDL_GetPerformanceCounter();
      double dt = double(now - previous) / SDL_GetPerformanceFrequency();
      previous = now;
      if(app.progressWriter&&app.progressWriter->failed()&&app.game.scene=="menu")app.error=app.tr("storageError");
      app.navigationTime=o.frames?uint64_t(frames)*20:SDL_GetTicks64();
      app.gamepad();
      double elapsed=o.frames?.02:dt;
      double beforeAccumulator=app.game.accumulator;bool running=app.game.scaled();
      auto sessionStart=SDL_GetPerformanceCounter();
      double sessionMs=App::milliseconds(sessionStart);auto simulationStart=SDL_GetPerformanceCounter();
      if(!app.game.remoteView)app.game.frame(elapsed);
      if(app.progressDirty){app.progressWriter->submit(app.game.achievements.value);app.progressDirty=false;}
      double simulationMs=App::milliseconds(simulationStart);auto renderStart=SDL_GetPerformanceCounter();app.draw();double renderMs=App::milliseconds(renderStart);
      if(!o.report.empty())performance.push_back({{"frame",frames},{"renderMs",renderMs},{"worldMs",app.worldMs},{"uiMs",app.uiMs},{"presentMs",app.presentMs},{"sessionMs",sessionMs},{"simulationMs",simulationMs},{"textMisses",app.textMisses},{"wrapMeasurements",app.wrapMeasures},{"iconRectangles",app.iconRects}});
      if (!o.report.empty()) {
        Json ready=Json::array(),names=Json::array(),types=Json::array(),colors=Json::array();
        for(auto &p:app.game.players)ready.push_back(p.ready);
        for(auto &p:app.game.setup){names.push_back(p.name);types.push_back(p.type);colors.push_back(p.color);}
        observations.push_back({{"frame", frames},
                                {"state", app.game.state},
                                {"editor", app.editor},
                                {"settingsOpen", app.settingsOpen},
                                {"held", app.game.held},
                                {"settings", app.game.settings},
                                {"scroll",app.scroll},{"scrollLimit",app.scrollLimit},
                                {"textEntry",!app.editing.empty()},{"editing",app.editing},{"editValue",app.textEdit.value},
                                {"buttonBounds",[&]{Json rows=Json::array();for(auto&b:app.buttons)rows.push_back({{"id",b.id},{"rect",{b.rect.x,b.rect.y,b.rect.w,b.rect.h}}});return rows;}()},{"buttonIds",[&]{Json ids=Json::array();for(auto&b:app.buttons)ids.push_back(b.id);return ids;}()},{"uiSize",{app.w,app.h}},{"focus",app.buttons.empty()?"":app.buttons[std::clamp(app.focus,0,int(app.buttons.size())-1)].id},
                                {"padConfig",app.pads.config},{"padDraft",app.padDraft},{"padCapture",app.padCapture},
                                {"names",names},{"types",types},{"colors",colors},{"ready",ready},
                                {"devices",app.pads.devices.size()},{"resultTitle",app.resultTitle},{"resultPreview",app.resultPreview},{"focusRing",app.focusVisible}});
        if (observations.size() > 1024)
          observations.erase(observations.begin());
      }
      if(diagnostic&&samples.size()<36000){
        Sample row{};auto end=SDL_GetPerformanceCounter();row.start=frameStart/frequency;row.interval=lastStart?1000.*(frameStart-lastStart)/frequency:0;row.presentInterval=lastPresent?1000.*(end-lastPresent)/frequency:0;
        row.input=1000.*(simulationStart-frameStart)/frequency;row.simulation=simulationMs;row.world=app.worldMs;row.ui=app.uiMs;row.present=app.presentMs;row.backlog=app.game.accumulator;row.substeps=running?int(std::round((beforeAccumulator+std::min(elapsed,.33333334)-row.backlog)/.02)):0;row.entities=app.game.entities.size();row.particles=app.game.particles.size();row.waves=app.game.waves.size();row.misses=app.textMisses;std::snprintf(row.state,sizeof(row.state),"%s%s",app.game.state.c_str(),app.settingsOpen?"/settings":"");samples.push_back(row);lastStart=frameStart;lastPresent=end;
      }
      ++frames;
      if (o.frames && frames >= o.frames)
        break;
      auto waitStart=SDL_GetPerformanceCounter();
      if(!o.frames&&!vsync){deadline=nextFrameDeadline(deadline,SDL_GetPerformanceCounter(),period);double remaining=(deadline-SDL_GetPerformanceCounter())*1000./frequency;if(remaining>0)SDL_Delay(Uint32(std::ceil(remaining)));else if(remaining < -1000./60.)deadline=SDL_GetPerformanceCounter();}
      if(diagnostic&&!samples.empty()){samples.back().wait=App::milliseconds(waitStart);samples.back().total=App::milliseconds(frameStart);}

    }
    bool progressSaveOK=app.progressWriter?app.progressWriter->flush():true;
    if(diagnostic){
      // No SD activity per sample. One bounded report, written only on clean exit.
      auto folder=resolved.saveDirectory/"performance";
      if(safesave::mkdirs(folder.string())){
        auto stamp=std::to_string(SDL_GetPerformanceCounter());std::ofstream meta(folder/(stamp+"-metadata.json"));int ow=0,oh=0;SDL_GetRendererOutputSize(app.renderer,&ow,&oh);
        meta<<Json{{"build","1.0.0"},{"visualInterpolation",app.smoothMotion},{"asyncProgressSave",bool(app.progressWriter)},{"progressSaveOK",progressSaveOK},{"physicsHz",50},{"renderer",pacingInfo.name?pacingInfo.name:"unknown"},{"flags",pacingInfo.flags},{"vsyncPolicy",vsync},{"output",{ow,oh}},{"targetFPS",60},{"seed",app.game.rng.initial},{"capacity",36000},{"samples",samples.size()},{"presentMeaning","CPU return; not scanout or button-to-photon"}}.dump(2);
        std::ofstream csv(folder/(stamp+"-frames.csv"));csv.precision(15);csv<<"start_s,frame_interval_ms,present_return_interval_ms,input_ms,simulation_ms,world_ms,ui_ms,present_ms,total_ms,wait_ms,backlog_s,substeps,entities,particles,waves,text_misses,state\n";
        for(auto&v:samples)csv<<v.start<<','<<v.interval<<','<<v.presentInterval<<','<<v.input<<','<<v.simulation<<','<<v.world<<','<<v.ui<<','<<v.present<<','<<v.total<<','<<v.wait<<','<<v.backlog<<','<<v.substeps<<','<<v.entities<<','<<v.particles<<','<<v.waves<<','<<v.misses<<','<<v.state<<'\n';
      }
    }
    for(auto &[id,joy]:virtualPads)SDL_JoystickClose(joy);
    if (!o.screenshot.empty())
      app.capture(o.screenshot);
    if (!o.report.empty()) {
      std::ofstream report(o.report);
      SDL_RendererInfo info{};SDL_GetRendererInfo(app.renderer,&info);
      report << Json{{"performance",{{"firstDrawMs",firstDrawMs},{"renderer",info.name},{"rendererFlags",info.flags},{"frames",performance}}},{"snapshot", app.game.snapshot()},
                     {"observations", observations},
                     {"audioEvents", app.audio->events},
                     {"audio", app.audio->stats()},
                     {"layout", app.layout},
                     {"error", app.error}}
                    .dump(2);
      if (!report)
        throw std::runtime_error("Cannot write runtime report");
    }
  } catch (...) {
    TTF_Quit();
    SDL_Quit();
    throw;
  }
  TTF_Quit();
  SDL_Quit();
  return result;
}
} // namespace tj
