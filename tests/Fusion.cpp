#include "../vst3/Source/Fusion.h"
#include <cassert>
#include <limits>
int main() {
  for (int rate : {44100, 48000, 96000, 192000}) {
    fusion::Engine engine;
    engine.prepare(rate);
    Controls p;
    p.dryWet = 1;
    p.output = 1;
    p.feedback = 1;
    p.modFreq = 1;
    p.overdrive = 1;
    double energy = 0;
    for (int i = 0; i < rate * 4; ++i) {
      p.effectMode = (i / 6000) % 3;
      p.range = (i / 8000) % 2;
      p.delayTime = (i / 4000) % 2;
      p.colour = (i / 11000) % 2;
      p.shape = (i / 7000) % 6;
      p.negative = (i / 9000) % 2;
      p.target = (i / 3500) % 6;
      float x = i == 21        ? std::numeric_limits<float>::quiet_NaN()
                : i % 701 == 0 ? 4.f
                               : 0.f;
      auto pair = engine.run(x, x, p, 130, i % 2048 < 128, .75f);
      for (float sample : pair) {
        assert(std::isfinite(sample) && std::abs(sample) <= 1);
        energy += sample * sample;
      }
    }
    engine.meters();
    assert(energy > 0 && std::abs(engine.correlation) <= 1 &&
           engine.side >= 0 && engine.side <= 1);
  }
}
