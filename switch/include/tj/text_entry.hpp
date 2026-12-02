#pragma once
#include <unicode/utf8.h>
#include <string>
#include <algorithm>
namespace tj {
// Platform text transaction. SDL_TEXTINPUT is the Windows/Linux backend. A future
// console may supply a native system dialog result here; no game keyboard exists.
struct TextEntry {
 std::string value,original,composition;size_t cursor=0,anchor=0;int limit=24;bool code=false;
 void begin(std::string s,int max,bool roomCode=false){original=value=std::move(s);cursor=anchor=value.size();limit=max;code=roomCode;composition.clear();}
 static size_t previous(const std::string&s,size_t p){if(!p)return 0;--p;while(p&&(static_cast<unsigned char>(s[p])&0xc0)==0x80)--p;return p;}
 static size_t next(const std::string&s,size_t p){if(p>=s.size())return s.size();++p;while(p<s.size()&&(static_cast<unsigned char>(s[p])&0xc0)==0x80)++p;return p;}
 void eraseSelection(){auto a=std::min(cursor,anchor),b=std::max(cursor,anchor);value.erase(a,b-a);cursor=anchor=a;}
 void move(int d,bool select=false){if(!select&&cursor!=anchor)cursor=d<0?std::min(cursor,anchor):std::max(cursor,anchor);else cursor=d<0?previous(value,cursor):next(value,cursor);if(!select)anchor=cursor;}
 void erase(bool forward=false){if(cursor!=anchor){eraseSelection();return;}auto a=forward?cursor:previous(value,cursor),b=forward?next(value,cursor):cursor;value.erase(a,b-a);cursor=anchor=a;}
 void insert(const std::string&s){eraseSelection();int count=0;for(unsigned char c:value)if((c&0xc0)!=0x80)++count;for(int32_t i=0;i<int32_t(s.size())&&count<limit;){int start=i;UChar32 cp;U8_NEXT(s.data(),i,int32_t(s.size()),cp);if(cp<32||cp==127||cp<0)continue;auto part=s.substr(start,i-start);if(code){if(!((cp>='a'&&cp<='z')||(cp>='A'&&cp<='Z')||(cp>='0'&&cp<='9')))continue;if(cp>='a'&&cp<='z')part=char(cp-'a'+'A');}value.insert(cursor,part);cursor+=part.size();++count;}anchor=cursor;composition.clear();}
};
}
