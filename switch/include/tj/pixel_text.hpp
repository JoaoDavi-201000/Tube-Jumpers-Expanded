#pragma once
#include <SDL_ttf.h>
#include <unicode/normalizer2.h>
#include <unicode/unistr.h>
#include <unicode/utf8.h>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
namespace tj::pixeltext {
// The bundled historical font is never modified. Accents are independent pixel
// marks composited above its original glyph; unrelated scripts fall back per glyph.
struct Glyph {UChar32 cp,base;std::vector<UChar32> marks;int advance;bool fallback=false,symbol=false;};
inline std::string nfc(const std::string &s){UErrorCode e=U_ZERO_ERROR;auto n=icu::Normalizer2::getNFCInstance(e);icu::UnicodeString out;n->normalize(icu::UnicodeString::fromUTF8(s),out,e);std::string r;out.toUTF8String(r);return U_SUCCESS(e)?r:s;}
inline Glyph glyph(TTF_Font *primary,TTF_Font *fallback,UChar32 cp){
 Glyph g{cp,cp,{},0};
 if(!TTF_GlyphIsProvided32(primary,cp)){
  UErrorCode e=U_ZERO_ERROR;auto n=icu::Normalizer2::getNFDInstance(e);icu::UnicodeString in,out;in.append(cp);n->normalize(in,out,e);
  if(U_SUCCESS(e)&&out.length()>1&&out.char32At(0)<128&&TTF_GlyphIsProvided32(primary,out.char32At(0))){
   g.base=out.char32At(0);for(int i=1;i<out.length();){auto m=out.char32At(i);g.marks.push_back(m);i+=U16_LENGTH(m);}
   for(auto m:g.marks)if(m!=0x300&&m!=0x301&&m!=0x302&&m!=0x303&&m!=0x308&&m!=0x327)g.fallback=true;
  }else if(cp==0x2212||cp==0x2013||cp==0x2014){g.base='-';g.symbol=true;}
  else if(cp==0xb7||cp==0x2026){g.base='.';g.symbol=true;}
  else if(cp==0xd7){g.base='x';}
  else if(cp>=0x2190&&cp<=0x2193){g.base='M';g.symbol=true;}
  else g.fallback=true;
 }
 int a=0;auto f=g.fallback?fallback:primary;auto c=g.fallback?cp:g.base;
 if(!TTF_GlyphIsProvided32(f,c)){c=0xfffd;g.base=c;g.fallback=true;f=fallback;}
 TTF_GlyphMetrics32(f,c,nullptr,nullptr,nullptr,nullptr,&a);g.advance=std::max(1,a);
 if(cp==0x2026)g.advance*=3;
 return g;
}
inline std::vector<Glyph> plan(TTF_Font *p,TTF_Font *f,const std::string &s){std::vector<Glyph> result;auto normalized=nfc(s);int32_t i=0;while(i<int32_t(normalized.size())){UChar32 cp;U8_NEXT(normalized.data(),i,int32_t(normalized.size()),cp);result.push_back(glyph(p,f,cp<0?0xfffd:cp));}return result;}
inline int width(TTF_Font *p,TTF_Font *f,const std::string &s){int w=0;for(auto &g:plan(p,f,s))w+=g.advance;return w;}
inline SDL_Surface *render(TTF_Font *p,TTF_Font *f,const std::string &s,SDL_Color color){
 auto gs=plan(p,f,s);int unit=std::max(1,TTF_FontHeight(p)/24),pad=4*unit,w=0;for(auto &g:gs)w+=g.advance;
 auto out=SDL_CreateRGBSurfaceWithFormat(0,std::max(1,w),TTF_FontHeight(p)+pad+3*unit,32,SDL_PIXELFORMAT_RGBA32);if(!out)return nullptr;SDL_FillRect(out,nullptr,0);auto ink=SDL_MapRGBA(out->format,color.r,color.g,color.b,color.a);
 auto dot=[&](int x,int y,int dx=1,int dy=1){SDL_Rect r{x,y,unit*dx,unit*dy};SDL_FillRect(out,&r,ink);};
 int x=0;
 for(auto &g:gs){
  auto face=g.fallback?f:p;auto cp=g.fallback?g.cp:g.base;if(!TTF_GlyphIsProvided32(face,cp))cp=0xfffd;
  auto image=TTF_RenderGlyph32_Blended(face,cp,color);int top=pad,bottom=pad;
  if(image){
   int minx=0;TTF_GlyphMetrics32(face,cp,&minx,nullptr,nullptr,nullptr,nullptr);
   int gy=pad+TTF_FontAscent(p)-TTF_FontAscent(face);
   SDL_SetSurfaceBlendMode(image,SDL_BLENDMODE_NONE);
   SDL_Rect dst{x+std::min(0,minx),gy,image->w,image->h};
   if(!g.symbol)SDL_BlitSurface(image,nullptr,out,&dst);
   bool found=false;for(int y=0;y<image->h;y++)for(int xx=0;xx<image->w;xx++){Uint8 r,b,c,a;Uint32 px;std::memcpy(&px,static_cast<Uint8*>(image->pixels)+y*image->pitch+xx*image->format->BytesPerPixel,4);SDL_GetRGBA(px,image->format,&r,&b,&c,&a);if(a){if(!found)top=gy+y;bottom=gy+y;found=true;}}
   SDL_FreeSurface(image);
  }
  int mid=x+g.advance/2-unit/2;
  if(g.symbol){
   int center=pad+TTF_FontAscent(p)/2;
   if(g.cp==0xb7)dot(mid,center);
   else if(g.cp==0x2026){dot(x,center+3*unit);dot(x+g.advance/3,center+3*unit);dot(x+2*g.advance/3,center+3*unit);}
   else if(g.cp>=0x2190&&g.cp<=0x2193){for(int k=-2;k<=2;k++){if(g.cp==0x2190||g.cp==0x2192)dot(mid+k*unit,center);else dot(mid,center+k*unit);}for(int k=1;k<=2;k++){if(g.cp==0x2190||g.cp==0x2192){int sign=g.cp==0x2190?-1:1;dot(mid+sign*(2-k)*unit,center-k*unit);dot(mid+sign*(2-k)*unit,center+k*unit);}else {int sign=g.cp==0x2191?-1:1;dot(mid-k*unit,center+sign*(2-k)*unit);dot(mid+k*unit,center+sign*(2-k)*unit);}}}
   else dot(x+unit,center,std::max(1,g.advance/unit-2));
  }
  for(auto mark:g.marks){int y=top-3*unit;
   if(mark==0x301){dot(mid+unit,y);dot(mid,y+unit);}
   else if(mark==0x300){dot(mid-unit,y);dot(mid,y+unit);}
   else if(mark==0x302){dot(mid,y);dot(mid-unit,y+unit);dot(mid+unit,y+unit);}
   else if(mark==0x303){dot(mid-unit,y+unit);dot(mid,y);dot(mid+unit,y);dot(mid+2*unit,y+unit);}
   else if(mark==0x308){dot(mid-unit,y);dot(mid+unit,y);}
   else if(mark==0x327){dot(mid,bottom+unit);dot(mid-unit,bottom+2*unit);}
  }
  x+=g.advance;
 }
 return out;
}
} // namespace tj::pixeltext
