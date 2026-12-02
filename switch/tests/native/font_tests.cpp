#include "tj/pixel_text.hpp"
#include <filesystem>
#include <iostream>
int main(int argc,char**argv){SDL_SetMainReady();if(TTF_Init())return 1;auto root=std::filesystem::path(argv[1]);auto canvas=SDL_CreateRGBSurfaceWithFormat(0,1280,650,32,SDL_PIXELFORMAT_RGBA32);SDL_FillRect(canvas,nullptr,SDL_MapRGBA(canvas->format,20,30,45,255));int y=10,checked=0;for(int size:{18,24,32,42}){auto p=TTF_OpenFont((root/"assets/fonts/Flappy-Bird.ttf").string().c_str(),size),f=TTF_OpenFont((root/"assets/fonts/Fallback-DejaVuSans.ttf").string().c_str(),size);if(!p||!f)return 2;
 for(Uint32 cp:{'F','f','Z','z'}){auto out=tj::pixeltext::render(p,f,std::string(1,char(cp)),{255,255,255,255});auto original=TTF_RenderGlyph32_Blended(p,cp,{255,255,255,255});int pad=4*std::max(1,TTF_FontHeight(p)/24);
  for(int yy=0;yy<original->h;yy++)for(int x=0;x<std::min(original->w,out->w);x++){auto a=static_cast<Uint32*>(original->pixels)[yy*original->pitch/4+x]>>24;auto b=static_cast<Uint32*>(out->pixels)[(yy+pad)*out->pitch/4+x]>>24;if(a!=b)return 3;}SDL_FreeSurface(out);SDL_FreeSurface(original);++checked;}
 auto sample=tj::pixeltext::render(p,f,"F f Z z E É R 5 2 - Música - Rápido - Configurações",{255,255,255,255});SDL_Rect dst{12,y,sample->w,sample->h};SDL_BlitSurface(sample,nullptr,canvas,&dst);y+=sample->h+14;SDL_FreeSurface(sample);TTF_CloseFont(p);TTF_CloseFont(f);}
 if(argc>2)SDL_SaveBMP(canvas,argv[2]);SDL_FreeSurface(canvas);TTF_Quit();std::cout<<"PASS "<<checked<<" original F/f/Z/z alpha masks at4 sizes; per-glyph accented-word render sheet generated\n";return 0;}
