#include "tj/game.hpp"
#include <iostream>
using namespace tj;
void check(bool ok,const char*m){if(!ok)throw std::runtime_error(m);}
int main(int argc,char**argv){auto path=std::filesystem::temp_directory_path()/"tj-offline-achievements";std::filesystem::remove_all(path);try{Data data(argv[1]);Storage storage(path);
    Achievements achievements(data, storage);
    Json players =
        Json::array({{{"type", "human"}, {"active", true}, {"profile", "p1"}}});
    for (auto mode : {std::string("classic"), std::string("oneBoat"),
                      std::string("fast")}) {
      std::string round = "round-" + mode;
      int sequence = 0;
      auto send = [&](Json e) {
        e["id"] = mode + ":" + std::to_string(++sequence);
        achievements.event(e, mode, round, 1000, players, 0);
        achievements.event(e, mode, round, 1000, players, 0);
      };
      send({{"type", "all-ready"}});
      for (int i = 0; i < 10; i++)
        send({{"type", "wave_passed"}});
      send({{"type", "shark_passed"}});
      send({{"type", "drone_passed"}});
      send({{"type", "ball_player_contact"}, {"player", 0}});
      send({{"type", "distance_progress"}, {"distance", 1000}});
      send({{"type", "human_survival"}, {"player", 0}, {"seconds", 30}});
      if (mode == "fast")
        send({{"type", "fast_respawn"}, {"player", 0}, {"total", 1}});
      else
        send({{"type", "result"}});
      check(achievements.value["counters"][mode + ":waves"] == 10,
            "duplicate event deduplication");
    }
    check(achievements.value["unlocked"].size() == 31,
          "all 31 source-derived objectives unlock");
    Achievements reloaded(data, storage);
    check(reloaded.value["unlocked"].size() == 31, "achievement persistence");
Json ids=Json::array();for(auto&[id,v]:achievements.value["unlocked"].items())ids.push_back(id);std::cout<<Json{{"counters",achievements.value["counters"]},{"unlocked",ids}}.dump();std::filesystem::remove_all(path);return 0;}catch(const std::exception&e){std::cerr<<e.what();return 1;}}
