#pragma once
#include "Controls.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
namespace fusion {
inline float sat(float x, float a = 0, float b = 1) {
  return std::clamp(x, a, b);
}
inline float wrap(float x) { return x - std::floor(x); }
constexpr float tau = 6.283185307f;
struct Valve {
  float energy = 0, prev = 0, z = 0, lp = 0, dc = 0;
  float run(float x, float drive, const Controls &p, float sr) {
    // Four interpolated substeps, grid bias and level-dependent gain.
    float v = 0;
    for (int j = 1; j <= 4; ++j) {
      float in = prev + (x - prev) * (.25f * j);
      energy += (std::abs(in) - energy) * (30 / sr);
      float bias = p.bias + .1f * drive - energy * .08f;
      float u = in * (1 + drive * 8) / (1 + energy * p.warmth * 2);
      float stage = std::tanh(u + bias) - std::tanh(bias);
      float triode = std::atan(stage * (1 + drive * 2)) * (1 - .12f * stage);
      z += .42f * (triode - z);
      lp += .45f * (z - lp);
      v += lp * .25f;
    }
    prev = x;
    dc += (v - dc) * (45 / sr);
    return x + p.tubeMix * ((v - dc) * p.trim - x);
  }
};
struct Chip {
  std::vector<float> ring;
  int pos = 0;
  float anti = 0, anti2 = 0, recon = 0, phase = 0, held = 0, prev = 0,
        delay = 0, wet = 0, fb = 0, ret = 0;
  Valve output, feedback;
  float brightness = 0, detector = 0;
  // Input overload reduces bandwidth before the BBD clock samples the signal.
  float preamp(float input, float sr) {
    float rate = std::abs(input) > detector ? 520.f : 9.f;
    detector += (std::abs(input) - detector) * rate / sr;
    float overload = sat((detector - .65f) * 1.6f);
    float cutoff = std::min(.44f * sr, 20000.f / (1 + overload * 4));
    brightness += (input - brightness) * (1 - std::exp(-tau * cutoff / sr));
    return input + (std::tanh(brightness * 1.35f) - input) * overload;
  }

  float read(float samples) const {
    float index = pos - sat(samples, 1, float(ring.size() - 2));
    if (index < 0)
      index += ring.size();
    int i = int(index) % int(ring.size());
    return ring[i] + (ring[(i + 1) % ring.size()] - ring[i]) *
                         (index - std::floor(index));
  }
  void push(float x, float ms, float stages, float sr, float jitter) {
    if (delay == 0)
      delay = ms * .001f * sr;
    delay += ((ms * .001f * sr) - delay) * std::min(1.f, 500 / sr);
    float clock = stages * sr / std::max(delay, 1.f);
    float a = 1 - std::exp(-tau * std::min(.43f, clock * .21f / sr));
    anti += a * (x - anti);
    anti2 += a * (anti - anti2);
    float inc = std::min(1.f, clock / sr);
    phase += inc;
    if (phase >= 1) {
      phase -= 1;
      held = anti2 + (prev - anti2) * phase / inc;
    }
    prev = anti2;
    recon += a * (held - recon);
    ring[pos] = std::tanh(recon + jitter * (phase - .5f));
    pos = (pos + 1) % int(ring.size());
  }
};
struct Engine {
  float monitorMod=0;
  Chip chips[2];
  float sr = 48000, phase = 0, fast = 0, held = 0, old = 0, base = 0, peak = 0,
        correlation = 0, side = 0;
  uint32_t rng = 101;
  double ll = 0, rr = 0, lr = 0;
  Controls s;
  bool ready = false;
  void prepare(float rate) {
    *this = Engine{};
    sr = rate;
    for (auto &c : chips)
      c.ring.assign(int(rate * .3f) + 8, 0);
  }
  float noise() {
    rng = 1664525u * rng + 1013904223u;
    return rng / 2147483648.f - 1;
  }
  float wave(float t, int shape) {
    t = wrap(t);
    switch (shape) {
    case 1:
      return 1 - 4 * std::abs(t - .5f);
    case 2:
      return t * 2 - 1;
    case 3:
      return t < .5f ? 1 : -1;
    case 4:
      return old + t * (held - old);
    case 5:
      return held;
    default:
      return std::sin(t * tau);
    }
  }
  std::array<float, 2> run(float l, float r, const Controls &p, float bpm,
                           bool ext, float cv) {
    if (!std::isfinite(l))
      l = 0;
    if (!std::isfinite(r))
      r = 0;
    if (!std::isfinite(cv))
      cv = 0;
    if (!ready) {
      s = p;
      ready = true;
    }
    float alpha = std::min(1.f, 100 / sr);
#define SMOOTH(x) s.x += alpha * (p.x - s.x)
    SMOOTH(modFreq);
    SMOOTH(delayTime);
    SMOOTH(feedback);
    SMOOTH(cvLevel);
    SMOOTH(colour);
    SMOOTH(dryWet);
    SMOOTH(inLevel);
    SMOOTH(overdrive);
    SMOOTH(output);
    SMOOTH(width);
    SMOOTH(bias);
    SMOOTH(warmth);
    SMOOTH(tubeMix);
    SMOOTH(trim);
    SMOOTH(amount);
#undef SMOOTH
    float hz = p.sync ? bpm / 60 * std::exp2(p.sync - 4)
                      : .1f * std::pow(300.f, s.modFreq);
    phase += sat(hz, .1f, 30) / sr;
    if (phase >= 1) {
      phase -= 1;
      old = held;
      held = noise();
    }
    fast = wrap(fast + p.fast / sr);
    int mode = int(p.effectMode);
    float maxMs = mode == 1 ? 10 : p.range ? 200 : 20;
    base = p.syncTime
               ? sat(60000 / bpm * std::exp2(p.syncTime - 7), .15f, maxMs)
               : .15f + (maxMs - .15f) * std::pow(s.delayTime, 1.35f);
    float in[] = {sat(l, -8, 8), sat(r, -8, 8)}, wet[2],
          previous[] = {chips[0].ret, chips[1].ret};
    float offsets[] = {p.offset1, p.offset2, p.offset3,
                       p.offset4, p.offset5, p.offset6};
    float mixMod[2]{};
    for (int i = 0; i < 2; ++i) {
      auto &c = chips[i];
      float t = phase + p.phase + i * p.stereo;
      float mod = wave(t, int(p.shape));
      if (p.cvSource == 0)
        mod = .8f * mod + .2f * std::sin(tau * fast);
      if (p.cvSource == 2)
        mod = .7f * mod + .3f * std::sin(tau * fast * .1f);
      if (p.cvSource == 3)
        mod = held;
      if (ext)
        mod = sat(cv, -1, 1);
      if(i==0) monitorMod=mod;
      auto patch = [&](int dst) {
        return int(p.target) == dst ? mod * s.amount : 0.f;
      };
      mixMod[i] = patch(5);
      float drive = sat(s.overdrive + patch(3)),
            colour = sat(s.colour + patch(2));
      float feedback = sat(s.feedback + patch(1)) * 1.18f;
      // Compensate small-signal gain of the feedback triode, preserving
      // deliberate regeneration only near the top of the control.
      float slope = (1 + 8 * drive) * (1 + 2 * drive) * s.trim;
      if (p.tubePath != 1)
        feedback /= std::max(1.f, 1 + s.tubeMix * (slope - 1));
      if (mode == 1)
        feedback =
            (p.negative ? -1 : 1) * (feedback * (1 + p.resonance * .28f));
      float ms = sat(base + patch(4) * maxMs +
                         mod * s.cvLevel *
                             (mode == 1   ? 3
                              : mode == 2 ? 4
                                          : 1.2f),
                     .15f, maxMs);
      float input = c.preamp(in[i] * s.inLevel * 1.6f, sr) +
                    previous[p.cross ? 1 - i : i] * feedback;
      c.push(input, ms, p.range ? 4096 : 1024, sr,
             p.imperfection * .0002f * noise() *
                 std::min(1.f, 4 * std::abs(input)));
      float raw = c.read(c.delay);
      if (mode == 2) {
        raw = 0;
        for (int j = 0; j < 6; ++j) {
          float slow = ext ? mod : wave(t + offsets[j], int(p.shape));
          float spread = ext ? 0 : std::sin(tau * (fast + offsets[j]));
          raw +=
              c.read(c.delay + sr * .001f *
                                   (.65f * j + s.cvLevel * (slow * 1.7f +
                                                            .35f * spread))) /
              6;
        }
      }
      float a =
          1 -
          std::exp(-tau * std::min(.45f, 18 * std::pow(1200.f, colour) / sr));
      if (colour > .995f)
        a = 1;
      float feed = p.tubePath == 1 ? raw : c.feedback.run(raw, drive, s, sr);
      c.fb += a * (feed - c.fb);
      c.ret = sat(p.filterPath == 1 ? feed : c.fb, -1, 1);
      float y = p.tubePath == 2 ? raw : c.output.run(raw, drive, s, sr);
      c.wet += a * (y - c.wet);
      wet[i] = (p.filterPath == 2 ? y : c.wet) *
               (i && mode == 2 && p.phaseInvert ? -1 : 1);
    }
    float mid = .5f * (wet[0] + wet[1]),
          diff = .5f * (wet[0] - wet[1]) * s.width;
    auto out = [&](float x, float y, int channel) {
      float mix = sat(s.dryWet + mixMod[channel]);
      float v = (x * (1 - mix) + y * mix) * s.output;
      return std::abs(v) < .9f
                 ? v
                 : std::copysign(
                       .9f + .1f * std::tanh((std::abs(v) - .9f) * 10), v);
    };
    float a = out(in[0], mid + diff, 0), b = out(in[1], mid - diff, 1);
    double k = 6.667 / sr;
    ll += k * (a * a - ll);
    rr += k * (b * b - rr);
    lr += k * (a * b - lr);
    peak = std::max(peak * (1 - 10 / sr), std::max(std::abs(a), std::abs(b)));
    return {a, b};
  }
  void meters() {
    double norm = std::sqrt(ll * rr);
    correlation = norm > 1e-12 ? sat(lr / norm, -1, 1) : 0;
    side = ll + rr > 1e-12 ? sat(.5 - lr / (ll + rr)) : 0;
  }
};
} // namespace fusion
