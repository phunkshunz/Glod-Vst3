#include "../vst3/Source/Fusion.h"
#include <cassert>
int main() {
  Controls p;
  p.dryWet = 1;
  p.output = 1;
  p.feedback = 0;
  p.cvLevel = 0;
  p.colour = 1;
  p.tubeMix = 0;
  p.delayTime = 1;
  p.imperfection = 0;
  for (int k = 0; k < 2; k++) {
    p.range = k;
    fusion::Engine e;
    e.prepare(48000);
    int first = -1;
    for (int i = 0; i < 13000; i++) {
      auto pair = e.run(i == 0 ? .5f : 0.f, 0, p, 120, false, 0);
      if (std::abs(pair[0]) > 1e-5 && first < 0)
        first = i;
      assert(pair[1] == 0);
    }
    assert(std::abs(first - (k ? 9600 : 960)) < 4);
  }
  p.dryWet = 0;
  for (int k = -1; k <= 1; k++) {
    fusion::Engine e;
    e.prepare(48000);
    for (int j = 0; j < 9600; ++j)
      e.run(.25f, k * .25f, p, 120, false, 0);
    e.meters();
    assert(std::abs(e.correlation - k) < 1e-4);
    assert(std::abs(e.side - (1 - k) * .5) < 1e-4);
  }
  p.dryWet = 1;
  p.feedback = .8f;
  p.cvLevel = .8f;
  p.delayTime = .4f;
  fusion::Engine a, b;
  a.prepare(48000);
  b.prepare(48000);
  for (int i = 0; i < 96000; ++i) {
    auto x = a.run(.2f, .15f, p, 124, true, .5f);
    auto q = p;
    q.modFreq = 1;
    q.phase = .67f;
    q.shape = 1;
    auto y = b.run(.2f, .15f, q, 124, true, .5f);
    assert(x == y);
  }
}
