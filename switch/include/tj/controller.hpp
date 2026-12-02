#pragma once
#include "tj/core.hpp"
#include <SDL.h>
#include <array>
#include "tj/switch_buttons.hpp"
#include <map>
namespace tj {
// SDL semantic button events drive both real and synthetic controllers.
class Controllers {
public:
  struct Device {
    SDL_GameController *handle=nullptr;
    int slot=-1;
    std::string identity,name;
    SDL_GameControllerType type=SDL_CONTROLLER_TYPE_UNKNOWN;
    std::array<bool,SDL_CONTROLLER_BUTTON_MAX> buttons{};
    std::array<Sint16,SDL_CONTROLLER_AXIS_MAX> axes{};
    bool blocked=true, navigationBlocked=false;
    NintendoStyle nintendoStyle=NintendoStyle::Full;
    int navX=0,navY=0;
    uint64_t repeatAt=0;
  };
  Json config={{"actions",{"a","a","a","a"}},{"swapConfirm",false},{"assignments",Json::object()}};
  std::map<SDL_JoystickID,Device> devices;
  void configure(const Json &j) {
    if(!j.is_object())return;
    if(j.contains("swapConfirm")&&j["swapConfirm"].is_boolean())config["swapConfirm"]=j["swapConfirm"];
    if(j.contains("assignments")&&j["assignments"].is_object()) config["assignments"]=j["assignments"];
    if(j.contains("actions")&&j["actions"].is_array()&&j["actions"].size()==4)
      for(int i=0;i<4;++i)if(j["actions"][i].is_string()&&allowed(SDL_GameControllerGetButtonFromString(j["actions"][i].get<std::string>().c_str()))) config["actions"][i]=j["actions"][i];
#ifdef TJ_SWITCH_UI
    if(j.contains("actions")&&(!j.contains("navigationVersion")||!j["navigationVersion"].is_number_integer()||j["navigationVersion"].get<int>()<2)){for(auto&a:config["actions"]){auto v=a.get<std::string>();a=v=="a"?"b":v=="b"?"a":v=="x"?"y":v=="y"?"x":v;}}
    config["swapConfirm"]=false;config["navigationVersion"]=2;
#endif
    applyAssignments();
  }
  void applyAssignments() {
    std::array<bool,4> used{};
    for(auto &[id,d]:devices){d.slot=-1;auto it=config["assignments"].find(d.identity);if(it!=config["assignments"].end()&&it->is_number_integer()){int slot=*it;if(slot>=0&&slot<4&&!used[slot]){d.slot=slot;used[slot]=true;}}}
    for(auto &[id,d]:devices)if(d.slot<0)for(int slot=0;slot<4;++slot)if(!used[slot]){d.slot=slot;used[slot]=true;config["assignments"][d.identity]=slot;break;}
    clear();
  }
  static bool allowed(SDL_GameControllerButton b) {return b==SDL_CONTROLLER_BUTTON_A||b==SDL_CONTROLLER_BUTTON_B||b==SDL_CONTROLLER_BUTTON_X||b==SDL_CONTROLLER_BUTTON_Y||b==SDL_CONTROLLER_BUTTON_LEFTSHOULDER||b==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER;}
  int action(int slot) const {return SDL_GameControllerGetButtonFromString(config["actions"][slot].get<std::string>().c_str());}
  bool occupied(int slot)const {for(auto &[id,d]:devices)if(d.slot==slot)return true;return false;}
  bool open(int index) {
    if(!SDL_IsGameController(index))return false;
    auto h=SDL_GameControllerOpen(index);if(!h)return false;
    auto joystick=SDL_GameControllerGetJoystick(h);auto id=SDL_JoystickInstanceID(joystick);
    if(devices.count(id)){SDL_GameControllerClose(h);return false;}
    char guid[64];SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(joystick),guid,sizeof(guid));
    std::string base=guid;
    if(auto serial=SDL_GameControllerGetSerial(h);serial&&*serial)base+="/serial/"+std::string(serial);
#if SDL_VERSION_ATLEAST(2,24,0)
    else if(auto devicePath=SDL_GameControllerPath(h);devicePath&&*devicePath)base+="/path/"+std::string(devicePath);
#endif
    Device d;d.handle=h;d.name=SDL_GameControllerName(h)?SDL_GameControllerName(h):"Controller";d.type=SDL_GameControllerGetType(h);
    for(int ordinal=0;ordinal<16;++ordinal) {
      auto identity=base+"/"+std::to_string(ordinal);bool used=false;for(auto &[other,x]:devices)if(x.identity==identity)used=true;
      if(!used){d.identity=identity;break;}
    }
    auto &assign=config["assignments"];
    if(assign.contains(d.identity)&&assign[d.identity].is_number_integer()){int s=assign[d.identity];if(s>=0&&s<4&&!occupied(s))d.slot=s;}
    if(d.slot<0)for(int s=0;s<4;++s)if(!occupied(s)){d.slot=s;break;}
    if(d.slot>=0)assign[d.identity]=d.slot;
    devices[id]=d;return true;
  }
  void remove(SDL_JoystickID id){auto it=devices.find(id);if(it!=devices.end()){if(it->second.handle)SDL_GameControllerClose(it->second.handle);devices.erase(it);}}
  void clear(){for(auto &[id,d]:devices){d.blocked=d.slot>=0&&d.buttons[action(d.slot)];d.navigationBlocked=d.buttons[SDL_CONTROLLER_BUTTON_DPAD_UP]||d.buttons[SDL_CONTROLLER_BUTTON_DPAD_DOWN]||d.buttons[SDL_CONTROLLER_BUTTON_DPAD_LEFT]||d.buttons[SDL_CONTROLLER_BUTTON_DPAD_RIGHT]||std::abs(d.axes[SDL_CONTROLLER_AXIS_LEFTX])>11000||std::abs(d.axes[SDL_CONTROLLER_AXIS_LEFTY])>11000;d.navX=d.navY=0;d.repeatAt=0;}}
  bool event(const SDL_Event&e) {
    if(e.type!=SDL_CONTROLLERBUTTONDOWN&&e.type!=SDL_CONTROLLERBUTTONUP&&e.type!=SDL_CONTROLLERAXISMOTION)return false;
    auto id=e.type==SDL_CONTROLLERAXISMOTION?e.caxis.which:e.cbutton.which;
    if(!devices.count(id))return false;auto &d=devices.at(id);
    if(e.type==SDL_CONTROLLERAXISMOTION){if(e.caxis.axis<SDL_CONTROLLER_AXIS_MAX)d.axes[e.caxis.axis]=e.caxis.value;return false;}
    if(e.cbutton.button>=SDL_CONTROLLER_BUTTON_MAX)return false;
    bool down=e.type==SDL_CONTROLLERBUTTONDOWN;bool fresh=down&&!d.buttons[e.cbutton.button];d.buttons[e.cbutton.button]=down;
    return fresh;
  }
  std::pair<int,int> navigation(uint64_t now) {
    for(auto &[id,d]:devices) {
      auto axis=[](int v,int old){return v>18000?1:v<-18000?-1:std::abs(v)<11000?0:old;};
      int x=d.buttons[SDL_CONTROLLER_BUTTON_DPAD_RIGHT]?1:d.buttons[SDL_CONTROLLER_BUTTON_DPAD_LEFT]?-1:axis(d.axes[SDL_CONTROLLER_AXIS_LEFTX],d.navX);
      int y=d.buttons[SDL_CONTROLLER_BUTTON_DPAD_DOWN]?1:d.buttons[SDL_CONTROLLER_BUTTON_DPAD_UP]?-1:axis(d.axes[SDL_CONTROLLER_AXIS_LEFTY],d.navY);
      if(d.navigationBlocked){if(!x&&!y)d.navigationBlocked=false;else continue;}
      bool changed=x!=d.navX||y!=d.navY;d.navX=x;d.navY=y;
      if(!x&&!y){d.repeatAt=0;continue;}
      if(changed||now>=d.repeatAt){d.repeatAt=now+(changed?350:110);return {x,y};}
    }return {0,0};
  }
  bool held(Device&d) {
    if(d.slot<0)return false;
    bool down=d.buttons[action(d.slot)];
    if(!down)d.blocked=false;
    return down&&!d.blocked;
  }
  int confirmButton()const{return SDL_CONTROLLER_BUTTON_A;}
  int backButton()const{return SDL_CONTROLLER_BUTTON_B;}
  std::string label(SDL_JoystickID id,int b)const{
#ifdef TJ_SWITCH_UI
    auto found=devices.find(id);bool left=found!=devices.end()&&found->second.nintendoStyle==NintendoStyle::Left;bool single=found!=devices.end()&&(left||found->second.nintendoStyle==NintendoStyle::Right);
    if(b==SDL_CONTROLLER_BUTTON_A)return left?"↓":"A";if(b==SDL_CONTROLLER_BUTTON_B)return left?"←":"B";if(b==SDL_CONTROLLER_BUTTON_X)return left?"→":"X";if(b==SDL_CONTROLLER_BUTTON_Y)return left?"↑":"Y";if(b==SDL_CONTROLLER_BUTTON_LEFTSHOULDER)return single?"SL":"L";if(b==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)return single?"SR":"R";return SDL_GameControllerGetStringForButton(SDL_GameControllerButton(b));
#else
    auto it=devices.find(id);auto type=it==devices.end()?SDL_CONTROLLER_TYPE_UNKNOWN:it->second.type;
    if(type==SDL_CONTROLLER_TYPE_PS4||type==SDL_CONTROLLER_TYPE_PS5){if(b==SDL_CONTROLLER_BUTTON_A)return "Cross";if(b==SDL_CONTROLLER_BUTTON_B)return "Circle";if(b==SDL_CONTROLLER_BUTTON_X)return "Square";if(b==SDL_CONTROLLER_BUTTON_Y)return "Triangle";if(b==SDL_CONTROLLER_BUTTON_LEFTSHOULDER)return "L1";if(b==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)return "R1";}
    if(b==SDL_CONTROLLER_BUTTON_A)return "A";if(b==SDL_CONTROLLER_BUTTON_B)return "B";if(b==SDL_CONTROLLER_BUTTON_X)return "X";if(b==SDL_CONTROLLER_BUTTON_Y)return "Y";
    if(b==SDL_CONTROLLER_BUTTON_LEFTSHOULDER)return type==SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO?"L":"LB";
    if(b==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)return type==SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO?"R":"RB";
    auto s=SDL_GameControllerGetStringForButton(SDL_GameControllerButton(b));return s?s:"?";
#endif
  }
#ifdef __SWITCH__
  std::array<PadState,4> nativePads{};
  void initNative(){padConfigureInput(4,HidNpadStyleSet_NpadStandard);padInitializeDefault(&nativePads[0]);for(int i=1;i<4;i++)padInitialize(&nativePads[i],HidNpadIdType(i));}
  struct NativePoll {std::vector<SDL_Event> events;bool changed=false,removed=false;};
  NativePoll pollNative(){
    static_assert(HidNpadButton_A==(1ULL<<0)&&HidNpadButton_B==(1ULL<<1)&&HidNpadButton_LeftSL==(1ULL<<24));
    NativePoll result;
    for(int i=0;i<4;i++){
      auto&pad=nativePads[i];padUpdate(&pad);SDL_JoystickID id=0x1000+i;bool connected=padIsConnected(&pad);
      if(!connected){if(devices.contains(id)){devices.erase(id);result.changed=result.removed=true;}continue;}
      auto flags=padGetStyleSet(&pad);NintendoStyle style=(flags&HidNpadStyleTag_NpadHandheld)?NintendoStyle::Handheld:(flags&HidNpadStyleTag_NpadJoyDual)?NintendoStyle::Pair:(flags&HidNpadStyleTag_NpadJoyLeft)?NintendoStyle::Left:(flags&HidNpadStyleTag_NpadJoyRight)?NintendoStyle::Right:NintendoStyle::Full;
      auto buttons=nintendoButtons(padGetButtons(&pad),style);bool fresh=!devices.contains(id);
      if(fresh){Device d;d.identity="switch/npad/"+std::to_string(i);d.slot=i;d.buttons=buttons;d.nintendoStyle=style;d.navigationBlocked=true;devices[id]=d;applyAssignments();result.changed=true;}
      auto&d=devices.at(id);
      if(d.nintendoStyle!=style){d.buttons=buttons;d.nintendoStyle=style;d.blocked=true;result.changed=true;}
      d.name=style==NintendoStyle::Left?"Joy-Con L":style==NintendoStyle::Right?"Joy-Con R":style==NintendoStyle::Pair?"Joy-Con L+R":style==NintendoStyle::Handheld?"Switch portátil/Lite":"Switch Pro";
      for(int b=0;b<SDL_CONTROLLER_BUTTON_MAX;b++)if(buttons[b]!=d.buttons[b]){SDL_Event e{};e.type=buttons[b]?SDL_CONTROLLERBUTTONDOWN:SDL_CONTROLLERBUTTONUP;e.cbutton.which=id;e.cbutton.button=b;result.events.push_back(e);}
      auto stick=padGetStickPos(&pad,style==NintendoStyle::Right?1:0);auto [x,y]=nintendoStick(stick.x,stick.y,style);
      for(int axis=0;axis<2;axis++){int value=std::clamp(axis?y:x,-32768,32767);if(d.axes[axis]!=value){SDL_Event e{};e.type=SDL_CONTROLLERAXISMOTION;e.caxis.which=id;e.caxis.axis=axis;e.caxis.value=value;result.events.push_back(e);}}
    }return result;
  }
#endif
  ~Controllers(){for(auto &[id,d]:devices)if(d.handle)SDL_GameControllerClose(d.handle);}
};
}
