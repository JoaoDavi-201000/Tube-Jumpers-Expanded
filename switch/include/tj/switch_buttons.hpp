#pragma once
#include <SDL.h>
#include <array>
#include <cstdint>
namespace tj {
enum class NintendoStyle {Full,Handheld,Pair,Left,Right};
inline std::array<bool,SDL_CONTROLLER_BUTTON_MAX> nintendoButtons(uint64_t held,NintendoStyle style){
 std::array<bool,SDL_CONTROLLER_BUTTON_MAX>b{};auto set=[&](int button,int bit){b[button]=(held&(uint64_t(1)<<bit))!=0;};
 set(SDL_CONTROLLER_BUTTON_A,style==NintendoStyle::Left?15:0);set(SDL_CONTROLLER_BUTTON_B,style==NintendoStyle::Left?12:1);set(SDL_CONTROLLER_BUTTON_X,style==NintendoStyle::Left?14:2);set(SDL_CONTROLLER_BUTTON_Y,style==NintendoStyle::Left?13:3);
 set(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,style==NintendoStyle::Left?24:style==NintendoStyle::Right?26:6);set(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,style==NintendoStyle::Left?25:style==NintendoStyle::Right?27:7);
 set(SDL_CONTROLLER_BUTTON_START,style==NintendoStyle::Left?11:10);set(SDL_CONTROLLER_BUTTON_BACK,11);
 if(style!=NintendoStyle::Left){set(SDL_CONTROLLER_BUTTON_DPAD_LEFT,12);set(SDL_CONTROLLER_BUTTON_DPAD_UP,13);set(SDL_CONTROLLER_BUTTON_DPAD_RIGHT,14);set(SDL_CONTROLLER_BUTTON_DPAD_DOWN,15);}return b;
}
inline std::pair<int,int> nintendoStick(int x,int y,NintendoStyle style){if(style==NintendoStyle::Left)return {-y,-x};if(style==NintendoStyle::Right)return {y,x};return {x,-y};}
}
