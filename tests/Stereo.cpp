#include "../vst3/Source/Fusion.h"
int main(){
  for(int rate:{44100,48000,96000,192000}){
    for(bool external:{false,true}){
      fusion::Engine engine;
      engine.prepare(rate);
      Controls p;
      p.inLevel=0; p.imperfection=0; p.target=5; p.cvSource=1;
      p.dryWet=.5; p.stereo=.5; p.modFreq=0; p.amount=.4;
      for(int i=0;i<rate;++i) engine.run(0,0,p,120,external,.5);
      auto pair=engine.run(.5,.5,p,120,external,.5);
      if(external ? std::abs(pair[0]-pair[1])>1e-6 :
                    std::abs(pair[0]-pair[1])<.05) return 1;
    }
  }
}
