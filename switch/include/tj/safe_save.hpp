#pragma once
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include <functional>
#include <cstdio>
#include <cerrno>
#include <cstdint>
#include <mutex>
#include <sys/stat.h>
#ifndef _WIN32
#include <unistd.h>
#else
#include <io.h>
#endif
namespace tj::safesave {
using J=nlohmann::json;
struct Result {bool ok=false;std::string stage;int code=0;};
inline std::mutex lock;
inline uint32_t checksum(const std::string&s){uint32_t c=~0u;for(unsigned char b:s){c^=b;for(int i=0;i<8;i++)c=(c>>1)^(0xedb88320u&uint32_t(-int(c&1)));}return ~c;}
struct Record {bool valid=false;uint64_t generation=0;J value;};
inline Record record(const std::filesystem::path&p){try{std::ifstream f(p);if(!f)return {};f.seekg(0,std::ios::end);auto size=f.tellg();if(size<0||size>8*1024*1024)return {};f.seekg(0);auto j=J::parse(f);if(j.value("format","")!="tj-save-2"||!j["generation"].is_number_unsigned()||!j.contains("value")||!j["crc32"].is_number_unsigned())return {};if(j["crc32"].get<uint32_t>()!=checksum(j["value"].dump()))return {};return {true,j["generation"].get<uint64_t>(),j["value"]};}catch(...){return {};}}
inline std::filesystem::path slot(const std::filesystem::path&d,const std::string&key,int n){return d/(key+".slot"+std::to_string(n)+".json");}
inline bool validKey(const std::string&key){return !key.empty()&&key.find("..") == std::string::npos&&key.find_first_of("/\\:")==std::string::npos;}
inline J read(const std::filesystem::path&d,const std::string&key,const J&fallback){std::lock_guard guard(lock);if(!validKey(key))return fallback;auto a=record(slot(d,key,0)),b=record(slot(d,key,1));if(a.valid||b.valid)return a.valid&&(!b.valid||a.generation>=b.generation)?a.value:b.value;try{std::ifstream f(d/(key+".json"));if(!f)return fallback;f.seekg(0,std::ios::end);if(f.tellg()>8*1024*1024)return fallback;f.seekg(0);return J::parse(f);}catch(...){return fallback;}}
inline bool mkdirs(const std::filesystem::path&d){auto s=d.string();if(s.rfind("romfs:",0)==0){errno=EROFS;return false;}for(size_t i=1;i<=s.size();i++){if(i<s.size()&&s[i]!='/')continue;auto p=s.substr(0,i);if(p.empty()||p.back()==':')continue;struct stat st{};if(stat(p.c_str(),&st)==0){if(!S_ISDIR(st.st_mode)){errno=ENOTDIR;return false;}continue;}
#ifdef _WIN32
 if(_mkdir(p.c_str())!=0&&errno!=EEXIST)return false;
#else
 if(::mkdir(p.c_str(),0777)!=0&&errno!=EEXIST)return false;
#endif
 }return true;}
// Two independent checksum+generation slots; only inactive slot is overwritten.
// No rename-replacement or mkstemp dependency. Last valid generation is retained.
inline Result write(const std::filesystem::path&d,const std::string&key,const J&value,const std::function<bool(const std::string&)>&fault={}){
 std::lock_guard guard(lock);Result r;FILE*f=nullptr;std::filesystem::path inactive;
 auto step=[&](const char*name){r.stage=name;if(fault&&fault(name)){errno=EIO;throw 1;}};
 try{step("key");if(!validKey(key)){errno=EINVAL;throw 1;}step("mkdir");if(!mkdirs(d))throw 1;
  auto a=record(slot(d,key,0)),b=record(slot(d,key,1));int n=!a.valid?0:!b.valid?1:a.generation<=b.generation?0:1;auto generation=std::max(a.generation,b.generation)+1;
  J envelope={{"format","tj-save-2"},{"generation",generation},{"crc32",checksum(value.dump())},{"value",value}};auto bytes=envelope.dump();
  inactive=slot(d,key,n);step("open");f=fopen(inactive.string().c_str(),"wb");if(!f)throw 1;
  step("write");size_t at=0;while(at<bytes.size()){size_t count=fwrite(bytes.data()+at,1,std::min(size_t(16384),bytes.size()-at),f);if(!count)throw 1;at+=count;}
  step("flush");if(fflush(f))throw 1;step("sync");
#ifdef _WIN32
  if(_commit(_fileno(f)))throw 1;
#else
  if(fsync(fileno(f)))throw 1;
#endif
  step("close");if(fclose(f)){f=nullptr;throw 1;}f=nullptr;
  step("readback");auto check=record(inactive);if(!check.valid||check.generation!=generation||check.value!=value){errno=EIO;throw 1;}
  step("commit");r.ok=true;r.code=0;return r;
 }catch(...){r.code=errno?errno:EIO;if(f)fclose(f);if(!inactive.empty())std::remove(inactive.string().c_str());return r;}
}
}
