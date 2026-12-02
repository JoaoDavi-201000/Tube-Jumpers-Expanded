#include "tj/core.hpp"
#include "tj/safe_save.hpp"
#include <fcntl.h>
#include <fstream>
#include <mutex>
#include <regex>
#include <unicode/normalizer2.h>
#include <unicode/uchar.h>
#include <unicode/unistr.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
namespace tj {
Curves curves(double level) {
  double n = clamp(level, 0, 1000) / 1000, p = n * n;
  return {p,
          2 - 1.3 * p,
          10 - 8.4 * n,
          3 * (1 + .5 * p),
          1 - .7 * p,
          8 + 3 * p,
          int(std::floor(14 + 18 * n + .5)),
          int(std::floor(12 + 12 * n + .5))};
}
Json loadJson(const std::filesystem::path &p) {
  std::ifstream f(p);
  if (!f)
    throw std::runtime_error("Cannot open " + p.string());
  return Json::parse(f);
}
Data::Data(std::filesystem::path p) : root(std::move(p)) {
  auto read = [&](auto name) {
    return loadJson(root / "data" / (std::string(name) + ".json"));
  };
  original = read("ORIGINAL");
  prefabs = read("PREFABS");
  scenes = read("SCENES");
  sprites = read("SPRITES");
  uiColors = read("UI_COLORS");
  patterns = read("WAVE_PATTERNS");
  achievements = read("ACHIEVEMENTS");
  for(auto locale:{"en","pt-BR","es"})texts[std::string("Switch_")+locale]=read(std::string("Switch_")+locale);
}
std::string Data::text(const std::string &key, const std::string &locale,
                       const Json &args, bool /*touch*/) const {
  auto it = texts.find(std::string("Switch_") + locale);
  if (it == texts.end())
    it = texts.find("Switch_en");
  Json value = it->second.contains(key)
                   ? it->second.at(key)
                   : texts.at("Switch_en").value(key, Json(key));
  if (value.is_object())
    value = value.at(args.value("count", 0) == 1 ? "one" : "other");
  std::string s = value.get<std::string>();
  for (auto a = args.begin(); a != args.end(); ++a) {
    auto token = "{" + a.key() + "}";
    auto replacement =
        a.value().is_string() ? a.value().get<std::string>() : a.value().dump();
    size_t pos = 0;
    while ((pos = s.find(token, pos)) != std::string::npos) {
      s.replace(pos, token.size(), replacement);
      pos += replacement.size();
    }
  }
  return s;
}
Json Storage::read(const std::string&key,const Json&fallback)const{return safesave::read(directory,key,fallback);}
bool Storage::write(const std::string&key,const Json&v)const{
 auto r=safesave::write(directory,key,v);lastFailure=r.ok?"":r.stage+" errno="+std::to_string(r.code);
 // Only technical stages/codes; never payload, names or passwords.
 if(auto f=std::fopen((directory/"storage_io.log").string().c_str(),"a")){std::fprintf(f,"%s step=%s errno=%d\n",r.ok?"OK":"FAIL",r.stage.c_str(),r.code);std::fclose(f);}return r.ok;
}
bool validBindings(const Json &v) {
  if (!v.is_array() || v.size() != 4)
    return false;
  std::vector<std::string> seen;
  std::regex re("Key[A-Z]|Digit[0-9]|Arrow(Left|Right|Up|Down)|Space");
  for (auto &k : v) {
    if (!k.is_string())
      return false;
    auto s = k.get<std::string>();
    if (!std::regex_match(s, re) ||
        std::find(seen.begin(), seen.end(), s) != seen.end())
      return false;
    seen.push_back(s);
  }
  return true;
}
Json normalizeSettings(const Json &v, const std::string &language) {
  Json d = {{"version", 1},  {"language", language},
            {"master", 100}, {"effects", 100},
            {"music", 100},  {"bindings", {"KeyW", "KeyI", "KeyZ", "KeyM"}}};
  if (!v.is_object())
    return d;
  for (auto k : {"master", "effects", "music"})
    if (v.contains(k) && v[k].is_number())
      d[k] = int(std::floor(clamp(v[k].get<double>(), 0, 100) + .5));
  if (v.contains("language") && v["language"].is_string()) {
    auto s = v["language"].get<std::string>();
    if (s == "en" || s == "pt-BR" || s == "es")
      d["language"] = s;
  }
  if (v.contains("bindings") && validBindings(v["bindings"]))
    d["bindings"] = v["bindings"];
  return d;
}
Json defaultLayout(double, double h, double side) {
  Json a = Json::array();
  for (double x : {.125, .375, .625, .875})
    a.push_back({{"x", x},
                 {"y", std::max(.1, 1 - (side / 2 + 23) / std::max(h, 1.))},
                 {"scale", 1}});
  return a;
}
bool validLayout(const Json &a) {
  if (!a.is_array() || a.size() != 4)
    return false;
  for (auto &p : a) {
    if (!p.is_object())
      return false;
    for (auto k : {"x", "y"})
      if (!p.contains(k) || !p[k].is_number() || p[k].get<double>() < 0 ||
          p[k].get<double>() > 1)
        return false;
    if (p.contains("scale") &&
        (!p["scale"].is_number() || p["scale"].get<double>() < .65 ||
         p["scale"].get<double>() > 1.65))
      return false;
  }
  return true;
}
double buttonSize(double w) { return clamp((w - 32) / 4 - 10, 44, 82); }
double scaledButtonSize(double b, double s, double w, double h) {
  double max = std::max(44., std::min({132., w * .36, h * .38})),
         min = std::min(max, 48.);
  return clamp(b * clamp(s, .65, 1.65), min, max);
}
Json clampCenter(const Json &p, double w, double h, double side, bool editor,
                 const Json &safe) {
  double half = side / 2,
         lower = std::min(w / 2, half + 5 + safe.value("safeLeft", 0.)),
         upper = std::max(lower, w - half - 5 - safe.value("safeRight", 0.)),
         top = editor ? std::min(h / 4, 76 + half + safe.value("safeTop", 0.))
                      : half + 5 + safe.value("safeTop", 0.),
         bottom = std::min(h / 2, half + 9 + safe.value("safeBottom", 0.)),
         minY = std::min(h - bottom, top), maxY = std::max(minY, h - bottom);
  return {{"x", clamp(p.at("x").get<double>() * w, lower, upper)},
          {"y", clamp(p.at("y").get<double>() * h, minY, maxY)}};
}
static std::string nameKey(const icu::UnicodeString &name) {
  UErrorCode error = U_ZERO_ERROR;
  icu::UnicodeString normalized;
  icu::Normalizer2::getNFKDInstance(error)->normalize(name, normalized, error);
  normalized.toLower();
  std::string s;
  for (int32_t i = 0; i < normalized.length();) {
    UChar32 c = normalized.char32At(i);
    i += U16_LENGTH(c);
    if (u_charType(c) == U_NON_SPACING_MARK)
      continue;
    std::string from = "01345789@$!", to = "oieastbgasi";
    auto pos = from.find(char(c));
    if (c < 128 && pos != std::string::npos)
      c = to[pos];
    if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
      s.push_back(char(c));
  }
  return s;
}
Json validateName(const std::string &raw) {
  auto bad = Json{{"ok", false}, {"error", "invalidName"}};
  icu::UnicodeString input = icu::UnicodeString::fromUTF8(raw);
  if (input.length() > 160)
    return bad;
  for (int i = 0; i < input.length();) {
    auto c = input.char32At(i);
    i += U16_LENGTH(c);
    auto t = u_charType(c);
    if (t == U_CONTROL_CHAR || t == U_FORMAT_CHAR || t == U_SURROGATE)
      return bad;
  }
  UErrorCode error = U_ZERO_ERROR;
  icu::UnicodeString n;
  icu::Normalizer2::getNFKCInstance(error)->normalize(input, n, error);
  icu::UnicodeString clean;
  bool space = false;
  for (int i = 0; i < n.length();) {
    auto c = n.char32At(i);
    i += U16_LENGTH(c);
    if (u_isUWhiteSpace(c) || c == 0xfeff) {
      if (!clean.isEmpty())
        space = true;
      continue;
    }
    if (space)
      clean.append(UChar(' '));
    space = false;
    if (!(u_isalpha(c) || u_charType(c) == U_DECIMAL_DIGIT_NUMBER ||
          u_charType(c) == U_LETTER_NUMBER ||
          u_charType(c) == U_OTHER_NUMBER) &&
        c != ' ' && c != '.' && c != '_' && c != '-' && c != '@' && c != '$' &&
        c != '!')
      return bad;
    clean.append(c);
  }
  auto key = nameKey(clean);
  if (clean.isEmpty() || key.empty() || clean.countChar32() > 24)
    return bad;
  const std::vector<std::vector<int>> codes = {
      {102, 117, 99, 107},
      {115, 104, 105, 116},
      {98, 105, 116, 99, 104},
      {97, 115, 115, 104, 111, 108, 101},
      {99, 117, 110, 116},
      {100, 105, 99, 107},
      {112, 117, 116, 97},
      {112, 117, 116, 111},
      {109, 101, 114, 100, 97},
      {99, 97, 114, 97, 108, 104, 111},
      {112, 111, 114, 114, 97},
      {102, 111, 100, 97},
      {112, 101, 110, 100, 101, 106, 111},
      {99, 97, 98, 114, 111, 110},
      {106, 111, 100, 101, 114},
      {99, 111, 106, 111, 110, 101, 115},
      {118, 97, 100, 105, 97},
      {98, 117, 99, 101, 116, 97}};
  std::vector<std::string> words;
  int start = 0;
  for (int i = 0; i <= clean.length(); ++i)
    if (i == clean.length() || clean[i] == ' ') {
      words.push_back(nameKey(clean.tempSubStringBetween(start, i)));
      start = i + 1;
    }
  for (auto &cs : codes) {
    std::string term;
    for (int c : cs)
      term += char(c);
    if (key == term || key == term + term ||
        std::find(words.begin(), words.end(), term) != words.end())
      return bad;
  }
  std::string result;
  clean.toUTF8String(result);
  return {{"ok", true}, {"name", result}, {"key", key}};
}
Json migrateAchievements(const Json &s) {
  Json d = {{"version", 3},
            {"counters", Json::object()},
            {"modes", Json::array()},
            {"unlocked", Json::object()},
            {"legacy", Json::object()},
            {"onlineSeen", Json::object()},
            {"rounds", Json::object()}};
  if (!s.is_object())
    return d;
  bool current = s.contains("version") && s["version"] == 3;
  if (s.contains("legacy") && s["legacy"].is_object())
    d["legacy"] = s["legacy"];
  if (current) {
    if (s.contains("counters") && s["counters"].is_object())
      for (auto &[k, v] : s["counters"].items())
        if (v.is_number() && std::isfinite(v.get<double>()) &&
            v.get<double>() >= 0)
          d["counters"][k] = v;
    if (s.contains("rounds") && s["rounds"].is_object())
      for (auto &[k, v] : s["rounds"].items())
        if (v.is_object() || v.is_array())
          d["rounds"][k] = v;
    while (d["rounds"].size() > 50)
      d["rounds"].erase(d["rounds"].begin());
  }
  std::vector<std::string> known{"ocean_1000"};
  for (auto mode :
       {std::string("classic"), std::string("oneBoat"), std::string("fast")}) {
    auto prefix = mode == "oneBoat" ? std::string("boat") : mode;
    for (auto suffix : {"_launch", "_wave", "_waves_10", "_distance_100",
                        "_distance_250", "_shark", "_drone", "_ball"})
      known.push_back(prefix + suffix);
    known.push_back(mode == "fast" ? "fast_first_30_seconds"
                                   : prefix + "_survival_30");
    known.push_back(mode == "classic"   ? "classic_victory"
                    : mode == "oneBoat" ? "one_boat_victory"
                                        : "fast_first_respawn");
  }
  if (s.contains("unlocked") && s["unlocked"].is_object())
    for (auto &[k, v] : s["unlocked"].items())
      if (v.is_string()) {
        bool compatible = k == "classic_victory" || k == "one_boat_victory" ||
                          k == "fast_first_30_seconds" ||
                          k == "fast_first_respawn" || k == "fast_distance_250";
        bool exists = std::find(known.begin(), known.end(), k) != known.end();
        d[exists && (current || compatible) ? "unlocked" : "legacy"][k] = v;
      }
  return d;
}
Achievements::Achievements(const Data &d, Storage &s)
    : data(d), storage(s),
      value(migrateAchievements(
          s.read("tubejumpers.expanded.achievements", Json::object()))) {}
void Achievements::event(const Json &e, const std::string &m,
                         const std::string &round, double time,
                         const Json &players, int winner, bool test) {
  if (test || round.empty())
    return;
  auto owned = [&](int i) {
    return i >= 0 && i < int(players.size()) &&
           players[i].value("type", "") == "human";
  };
  bool human = false, active = false;
  for (auto &p : players)
    if (p.value("type", "") == "human") {
      human = true;
      active |= p.value("active", false);
    }
  if (!human)
    return;
  auto &r = value["rounds"][round];
  if (!r.is_object())
    r = {{"events", Json::array()}, {"played", false}};
  auto type = e.value("type", "");
  std::string key = e.value("id", e.dump());
  if (std::find(r["events"].begin(), r["events"].end(), Json(key)) !=
      r["events"].end())
    return;
  int player = e.value("player", -1);
  bool eligible = owned(player) && players[player].value("active", false),
       add = false;
  std::string metric;
  double v = 0;
  if (type == "all-ready") {
    if (r.value("played", false))
      return;
    r["played"] = true;
    metric = "launch";
    v = 1;
    add = true;
  } else if (active && (type == "wave_passed" || type == "shark_passed" ||
                        type == "drone_passed")) {
    metric = type == "wave_passed"    ? "waves"
             : type == "shark_passed" ? "sharks"
                                      : "drones";
    v = 1;
    add = true;
  } else if (type == "ball_player_contact" && eligible) {
    metric = "balls";
    v = 1;
    add = true;
  } else if (type == "distance_progress" && active &&
             e.value("distance", -1.) >= 0 &&
             e.value("distance", 1e20) <= time * 3.5 + 2) {
    metric = "distance";
    v = e["distance"];
    value["counters"]["validDistance"] =
        std::max(value["counters"].value("validDistance", 0.), v);
  } else if ((type == "human_survival" || type == "fast_survival") &&
             eligible && e.value("seconds", -1.) >= 0 &&
             e.value("seconds", 1e20) <= time + 1) {
    metric = "seconds";
    v = e["seconds"];
  } else if (type == "fast_respawn" && m == "fast" && owned(player) &&
             e.value("total", 0) > 0) {
    auto k =
        "respawn:" + players[player].value("profile", std::to_string(player));
    int prior = r.value(k, 0), total = e["total"];
    if (total <= prior)
      return;
    metric = "respawns";
    v = total - prior;
    add = true;
    r[k] = total;
  } else if (type == "result" && owned(winner)) {
    if (r.value("result", false))
      return;
    r["result"] = true;
    metric = "wins";
    v = 1;
    add = true;
  }
  if (metric.empty())
    return;
  r["events"].push_back(key);
  if (r["events"].size() > 1024)
    r["events"].erase(r["events"].begin());
  auto counter = m + ":" + metric;
  double previous = value["counters"].value(counter, 0.);
  value["counters"][counter] = add ? previous + v : std::max(previous, v);
  for (auto &a : data.achievements) {
    auto id = a["id"].get<std::string>();
    if ((a["mode"] == m || a["mode"] == "any") &&
        !value["unlocked"].contains(id) &&
        value["counters"].value(a["counter"].get<std::string>(), 0.) >=
            a["target"].get<double>()) {
      std::time_t now = std::time(nullptr);
      char timestamp[40];
      std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ",
                    std::gmtime(&now));
      value["unlocked"][id] = timestamp;
      queue.push_back(id);
    }
  }
  while (value["rounds"].size() > 50)
    value["rounds"].erase(value["rounds"].begin());
  if(persist)persist(value);else storage.write("tubejumpers.expanded.achievements", value);
}
} // namespace tj
