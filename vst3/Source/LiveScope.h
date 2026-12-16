#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>

// One writer on the audio thread. Publish both extrema as a single word.
// A slow editor can skip columns without delaying the processor.
struct ScopeTrace {
  static constexpr unsigned size = 256;
  static_assert(std::atomic<uint32_t>::is_always_lock_free);
  std::array<std::atomic<uint32_t>, size> data{};
  std::atomic<uint32_t> head{0};
  int stride = 1, used = 0;
  float lo = 1, hi = -1;
  ScopeTrace() { reset(1); }
  void reset(int samples) noexcept {
    stride = std::max(1, samples);
    used = 0;
    lo = 1;
    hi = -1;
    for (auto &d : data)
      d.store(0, std::memory_order_relaxed);
    head.store(0, std::memory_order_release);
  }
  static uint32_t encode(float x) noexcept {
    return uint32_t(int(std::clamp(x, -1.f, 1.f) * 32767.f)) & 65535u;
  }
  static float decode(uint32_t x) noexcept {
    int v = int(x & 65535u);
    return float(v > 32767 ? v - 65536 : v) / 32767.f;
  }
  void push(float sample) noexcept {
    if (!std::isfinite(sample))
      sample = 0;
    lo = std::min(lo, sample);
    hi = std::max(hi, sample);
    if (++used < stride)
      return;
    auto i = head.load(std::memory_order_relaxed);
    data[i % size].store(encode(lo) | (encode(hi) << 16),
                         std::memory_order_relaxed);
    head.store(i + 1, std::memory_order_release);
    used = 0;
    lo = 1;
    hi = -1;
  }
};
struct LiveScope {
  ScopeTrace audio, control;
  void prepare(double rate) noexcept {
    audio.reset(int(std::round(rate * .048 / ScopeTrace::size)));
    control.reset(int(std::round(rate * 2 / ScopeTrace::size)));
  }
};
