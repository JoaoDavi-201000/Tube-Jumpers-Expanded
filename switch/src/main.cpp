#include "tj/app.hpp"
#include <iostream>
#include <SDL.h>
#ifdef __SWITCH__
#include <switch.h>
struct SwitchRuntime {
 SwitchRuntime(){if(R_FAILED(romfsInit()))throw std::runtime_error("RomFS initialization failed");if(!fsdevGetDeviceFileSystem("sdmc"))fsdevMountSdmc();}
 ~SwitchRuntime(){romfsExit();}
};
#endif
int main(int argc, char **argv) {
  try {
    tj::AppOptions o;
#ifdef __SWITCH__
    SwitchRuntime runtime;
    o.root="romfs:/";o.saveDirectory="sdmc:/switch/TubeJumpersExpanded";
#endif
    for (int i = 1; i < argc; ++i) {
      std::string a = argv[i];
      auto next = [&]() {
        if (++i >= argc)
          throw std::runtime_error("Missing argument for " + a);
        return std::string(argv[i]);
      };
      if (a == "--data")
        o.root = next();
      else if (a == "--saves")
        o.saveDirectory = next();
      else if (a == "--touch")
        o.touch = true;
      else if (a == "--seed") {
        o.seed = std::stoul(next());
        o.seeded = true;
      } else if (a == "--frames")
        o.frames = std::stoi(next());
      else if (a == "--width")
        o.width = std::stoi(next());
      else if (a == "--height")
        o.height = std::stoi(next());
      else if (a == "--screen")
        o.screen = next();
      else if (a == "--screenshot")
        o.screenshot = next();
      else if (a == "--events")
        o.events = next();
      else if (a == "--report")
        o.report = next();
      else if (a == "--help") {
        std::cout << "tubejumpers --data PATH [--touch] [--saves PATH] [--seed "
                     "N] [--frames N] [--screen "
                     "title|modes|setup|ready|playing|settings|achievements] "
                     "[--screenshot FILE.bmp]\n";
        return 0;
      } else
        throw std::runtime_error("Unknown argument " + a);
    }
    return tj::runApp(o);
  } catch (const std::exception &e) {
    std::cerr << "Tube Jumpers: " << e.what() << '\n';
    if(argc==1)SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Tube Jumpers",e.what(),nullptr);
    return 1;
  }
}
