#include "tj/safe_save.hpp"
#include "tj/controller.hpp"
#include <iostream>
#include <stdexcept>
using namespace tj;
void check(bool ok,const char*what){if(!ok)throw std::runtime_error(what);}
int main(){try{
 auto dir=std::filesystem::temp_directory_path()/"tj offline save tests";std::filesystem::remove_all(dir);Storage store(dir);
 check(store.write("prefs",{{"language","pt-BR"},{"master",73}}),"first nonexistent directory save/readback");check(store.read("prefs",nullptr)["master"]==73,"first read");
 check(store.write("prefs",{{"language","es"},{"master",41}}),"replace existing saved preferences");check(store.read("prefs",nullptr)["master"]==41,"second read");
 for(auto stage:{"key","mkdir","open","write","flush","sync","close","readback","commit"}){
  auto r=safesave::write(dir,"prefs",{{"master",9}},[&](auto&s){return s==stage;});check(!r.ok,"injected fault must fail");check(store.read("prefs",nullptr)["master"]==41,"last valid save retained on fault");}
 check(safesave::checksum("123456789")==0xcbf43926u,"standard CRC32");
 auto good=safesave::record(safesave::slot(dir,"prefs",0));int inactive=good.valid&&good.value["master"]==41?1:0;
 std::ofstream(safesave::slot(dir,"prefs",inactive))<<"{partial power interruption";check(store.read("prefs",nullptr)["master"]==41,"partial inactive slot ignored");
 std::ofstream(dir/"legacy.json")<<Json{{"music",26}};check(store.read("legacy",nullptr)["music"]==26,"legacy save accepted");check(store.write("legacy",{{"music",34}}),"legacy migration");check(store.read("legacy",nullptr)["music"]==34,"migrated new generation chosen");
 check(!store.write("../bad",{}),"path traversal rejected");check(!safesave::write("romfs:/","prefs",{}).ok,"romfs write rejected");
 Controllers pads;pads.configure({{"swapConfirm",true},{"actions",{"b","a","x","y"}}});check(pads.confirmButton()==SDL_CONTROLLER_BUTTON_A&&pads.backButton()==SDL_CONTROLLER_BUTTON_B,"physical Nintendo A/B independent of old swap");check(pads.config["actions"][0]=="a"&&pads.config["actions"][1]=="b","migrate old SDL position actions to physical Nintendo");
 Controllers::Device a,b;a.identity="switch/npad/0";b.identity="switch/npad/1";pads.devices[0x1000]=a;pads.devices[0x1001]=b;pads.applyAssignments();check(pads.devices[0x1000].slot!=pads.devices[0x1001].slot,"Npad independent players");
 auto full=nintendoButtons(1,NintendoStyle::Pair);check(full[SDL_CONTROLLER_BUTTON_A]&&!full[SDL_CONTROLLER_BUTTON_B],"physical A is confirm");auto back=nintendoButtons(2,NintendoStyle::Right);check(back[SDL_CONTROLLER_BUTTON_B]&&!back[SDL_CONTROLLER_BUTTON_A],"physical B is cancel");
 auto left=nintendoButtons(1ULL<<15,NintendoStyle::Left);check(left[SDL_CONTROLLER_BUTTON_A],"left Joy-Con rotated face button");check(nintendoStick(100,200,NintendoStyle::Left)==std::pair(-200,-100),"left horizontal stick orientation");
 for(int id:{0x1000,0x1001}){auto&d=pads.devices[id];int action=pads.action(d.slot);SDL_Event e{};e.type=SDL_CONTROLLERBUTTONDOWN;e.cbutton.which=id;e.cbutton.button=action;check(pads.event(e),"fresh button down");check(!pads.event(e),"held does not repeat confirm");check(pads.held(d),"own slot receives held action");e.type=SDL_CONTROLLERBUTTONUP;check(!pads.event(e)&&!pads.held(d),"release clears held");}
 std::filesystem::remove_all(dir);std::cout<<"PASS journal readback, repeated saves,9 fault stages, partial-slot recovery, legacy migration, safe paths, Nintendo physical mapping, independent IDs and press/release edges\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
