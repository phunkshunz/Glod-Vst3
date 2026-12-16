#include "../vst3/Source/Fusion.h"
int main(){
  for(int rate:{44100,48000,96000,192000}){
    Controls p;
    p.effectMode=2;p.stereo=0;p.phaseInvert=1;p.width=1;
    p.imperfection=0;p.dryWet=.5f;p.output=1;p.feedback=0;
    fusion::Engine engine;engine.prepare(rate);
    double side=0;
    for(int i=0;i<rate;++i){
      float in=.17f*std::sin(6.283185307*220*i/rate);
      auto y=engine.run(in,in,p,120,true,.37f);
      if(std::abs(engine.monitorMod-.37f)>1.e-6f)return 1;
      if(i<rate/2)continue;
      if(std::abs(y[0]+y[1]-in)>.0001f)return 2;
      side+=std::abs(y[0]-y[1]);
    }
    if(!std::isfinite(side)||side<1)return 3;
  }
}
