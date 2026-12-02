#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <functional>
#include <map>
#include <nlohmann/json.hpp>
#include <random>
#include <string>
#include <vector>
#ifdef __SWITCH__
#include <switch.h>
#endif
namespace tj {
inline uint32_t entropy32(){
#ifdef __SWITCH__
 return static_cast<uint32_t>(randomGet64());
#else
 return std::random_device{}();
#endif
}
using Json = nlohmann::json;
inline double f32(double v) { return static_cast<float>(v); }
inline double clamp(double v, double a, double b) {
  return std::max(a, std::min(b, v));
}
inline double lerp(double a, double b, double t) {
  return f32(f32(a) + f32(f32(b - a) * clamp(t, 0, 1)));
}
inline double roundEven(double v) {
  double lo = std::floor(v), p = v - lo;
  return p < .5 ? lo : p > .5 ? lo + 1 : std::fmod(lo, 2) == 0 ? lo : lo + 1;
}
inline double distanceFor(double x) { return f32(std::abs(f32(x - 4)) * .5); }
inline double levelFor(double d) {
  return !std::isfinite(d) ? 0
                           : clamp(std::floor((d + 1e-8) / 25) * 25, 0, 1000);
}
struct Curves {
  double pressure, spawnMin, spawnMax, waveSpeed, gapScale, waveHeight;
  int maxObjects, maxWaves;
};
Curves curves(double level);
struct RNG {
  uint32_t state, initial;
  explicit RNG(uint32_t seed = entropy32())
      : state(seed), initial(seed) {}
  double next() {
    state = state * 1664525u + 1013904223u;
    return double(state) / 4294967296.;
  }
  double uniform(double a, double b) { return f32(a + (b - a) * next()); }
  int integer(int a, int b) { return a + int(std::floor(next() * (b - a))); }
};
struct Data {
  std::filesystem::path root;
  Json original, prefabs, scenes, sprites, uiColors, patterns, achievements;
  std::map<std::string, Json> texts;
  explicit Data(std::filesystem::path);
  std::string text(const std::string &, const std::string &,
                   const Json &args = Json::object(), bool touch = false) const;
};
Json loadJson(const std::filesystem::path &);
class Storage {
  std::filesystem::path directory;
  mutable std::string lastFailure;

public:
  explicit Storage(std::filesystem::path p) : directory(std::move(p)) {}
  Json read(const std::string &, const Json &) const;
  bool write(const std::string &, const Json &) const;
  std::string lastError()const{return lastFailure;}
};
bool validBindings(const Json &);
Json normalizeSettings(const Json &, const std::string &language = "en");
Json defaultLayout(double width, double height, double side = 64);
bool validLayout(const Json &);
double buttonSize(double width);
double scaledButtonSize(double base, double scale, double width, double height);
Json clampCenter(const Json &pos, double width, double height, double side,
                 bool editor = false, const Json &safe = Json::object());
Json validateName(const std::string &);
std::string bindProfile(Storage &, const std::string &id,
                        const std::string &name, int color, int localIndex);
Json migrateAchievements(const Json &);
class Achievements {
  const Data &data;
  Storage &storage;

public:
  Json value;
  std::function<void(const Json&)> persist;
  std::vector<std::string> queue;
  Achievements(const Data &, Storage &);
  void event(const Json &, const std::string &mode, const std::string &round,
             double time, const Json &players, int winner = -1,
             bool test = false);
};
} // namespace tj
