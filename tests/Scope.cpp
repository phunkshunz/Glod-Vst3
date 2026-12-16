#include "../vst3/Source/LiveScope.h"
int main(){
  LiveScope s;
  for(int rate:{44100,48000,96000,192000}){
    s.prepare(rate);
    for(int i=0;i<rate*3;++i){
      s.audio.push(i%2?-.75f:.25f);
      s.control.push(0);
    }
    if(s.control.head.load()<256) return 1;
    for(auto& v:s.audio.data){
      auto pair=v.load();
      if(std::abs(ScopeTrace::decode(pair)+.75f)>.0001f ||
         std::abs(ScopeTrace::decode(pair>>16)-.25f)>.0001f) return 2;
    }
    for(auto& v:s.control.data) if(v.load()) return 3;
  }
}
