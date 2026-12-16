#include "../vst3/Source/Factory.h"
#include "../vst3/Source/Fusion.h"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <set>
int main() {
  std::set<std::string> names;
  std::set<uint64_t> renders;
  for (int id = 0; id < factory::count; id++) {
    auto p = factory::program(id);
    assert(names.insert(factory::title(id)).second);
    uint64_t hash = 1469598103934665603ULL;
    double energy = 0;
    auto sample = [&](double v) {
      assert(std::isfinite(v) && std::abs(v) <= 1.0001);
      energy += v * v;
      hash = (hash ^ uint32_t(int(v * 100000))) * 1099511628211ULL;
    };
    fusion::Engine e;
    e.prepare(48000);
    for (int j = 0; j < 28800; j++) {
      float x = j < 14400
                    ? .23f * std::sin(.042f * j) + .12f * std::sin(.113f * j)
                    : 0;
      auto pair = e.run(x, .65f * x, p, 126, false, 0);
      sample(pair[0]);
      sample(pair[1]);
    }
    if (!(energy > .000001 && renders.insert(hash).second)) {
      std::cerr << "Silent or duplicate: " << factory::title(id) << "\n";
      return 1;
    }
  }
  std::cout << renders.size() << " distinct renders\n";
}