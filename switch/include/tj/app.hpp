#pragma once
#include "tj/game.hpp"
#include <memory>
namespace tj {
struct AppOptions {
  std::filesystem::path root = ".", saveDirectory;
  int width = 1280, height = 720, frames = 0;
  uint32_t seed = 0;
  bool seeded = false, touch = false;
  std::string screenshot, screen = "title", events, report;
};
int runApp(const AppOptions &);
} // namespace tj
