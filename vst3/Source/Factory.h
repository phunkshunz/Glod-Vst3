#pragma once
#include "Controls.h"
#include <algorithm>
#include <string>
namespace factory {
struct Family {
  const char *name;
  int mode;
  float time, feedback, colour, drive, rate, depth, mix;
  int stages, shape, route;
};
inline constexpr Family families[] = {
    {"Tape Slap", 0, .44, .28, .67, .38, .22, .07, .29, 1, 0, 0},
    {"Dub Return", 0, .92, .78, .56, .27, .12, .02, .46, 1, 0, 1},
    {"Sub Chamber", 0, .83, .66, .23, .39, .2, .08, .56, 1, 1, 1},
    {"Spring Metal", 0, .68, .82, .8, .28, .31, .06, .47, 0, 0, 0},
    {"Valve Bus", 0, .02, .04, .89, .73, .11, .015, .66, 0, 0, 1},
    {"Clock Dust", 0, .66, .41, .69, .45, .53, .74, .5, 1, 5, 0},
    {"Reverse Comb", 1, .53, .45, .77, .32, .28, .59, .49, 0, 1, 0},
    {"Jet Sweep", 1, .28, .66, .86, .27, .22, .84, .55, 0, 0, 0},
    {"Steel Teeth", 1, .12, .72, .72, .59, .52, .34, .48, 0, 2, 2},
    {"Slow Rotor", 1, .47, .29, .69, .19, .04, .87, .53, 0, 1, 1},
    {"String Choir", 2, .59, .16, .75, .19, .34, .48, .42, 0, 0, 0},
    {"Glass Keys", 2, .37, .11, .88, .14, .48, .29, .44, 0, 0, 1},
    {"Velvet Drift", 2, .86, .27, .51, .41, .14, .55, .49, 0, 1, 0},
    {"Night Chorus", 2, .54, .39, .59, .34, .27, .69, .34, 0, 0, 2},
    {"Orbit Echo", 2, .74, .62, .65, .25, .32, .27, .54, 1, 4, 0},
    {"Feedback Lab", 0, .46, .91, .7, .56, .45, .32, .38, 1, 1, 0}};
struct Treatment {
  const char *name;
  float time, feedback, tone, rate, depth, width, bias;
  int sync, destination;
  float amount;
};
inline constexpr Treatment scenes[] = {
    {"Close", .57, -.09, .07, 0, .52, .58, .03, 0, 0, 0},
    {"Afterglow", 1.04, .04, -.11, -.06, .77, 1.08, .24, 0, 2, .07},
    {"Ping Pong", .82, -.04, .05, .04, .85, 1.48, -.14, 3, 1, .08},
    {"Flutter", .96, -.12, .08, .37, .46, .89, .31, 0, 3, -.17},
    {"Pendulum", .74, .01, -.05, -.08, 1.23, 1.21, .09, 2, 4, .024},
    {"Hollow", 1.08, -.05, -.09, .08, .95, 1.66, -.28, 0, 2, -.12},
    {"Pressure", .91, .07, .03, .13, .61, 1.04, .19, 4, 3, .15},
    {"Tide", .67, -.03, .01, -.09, 1.5, 1.34, .04, 0, 5, .19}};
inline std::string name(int id) {
  return std::string(families[id / 8].name) + " / " + scenes[id % 8].name;
}
inline Controls make(int id) {
  auto f = families[id / 8];
  auto a = scenes[id % 8];
  Controls p;
  auto unit = [](float v) { return std::clamp(v, 0.f, 1.f); };
  p.effectMode = f.mode;
  p.range = f.stages;
  p.delayTime = unit(f.time * a.time);
  p.feedback = unit(f.feedback + a.feedback);
  p.colour = unit(f.colour + a.tone);
  p.overdrive = unit(f.drive + (id % 8 == 6 ? .17f : 0));
  p.modFreq = unit(f.rate + a.rate);
  p.cvLevel = unit(f.depth * a.depth);
  p.dryWet = f.mix;
  p.output = id >= 120 ? .43f : .73f;
  p.tubePath = f.route;
  p.bias = a.bias;
  p.warmth = .25f + .06f * (id % 8);
  p.tubeMix = id / 8 == 4 ? 1.f : .61f;
  p.filterPath = id % 8 == 5 ? 2 : 0;
  p.shape = f.shape;
  p.sync = a.sync;
  p.target = a.destination;
  p.amount = a.amount;
  p.stereo = .1f * (id % 8);
  p.phase = .0625f * (id % 8);
  p.width = a.width;
  p.cvSource = id / 8 == 5 ? 3 : f.mode == 2 ? 0 : 1;
  p.negative = (id / 8 == 6 || id / 8 == 8);
  p.resonance = id / 8 == 8 ? .66f : .23f;
  p.fast = 3.1f + .52f * (id % 8);
  p.phaseInvert = id % 8 == 5 || id % 8 == 2;
  p.cross = id % 8 == 2 || id % 8 == 7;
  p.syncTime = (id / 8 == 1 && id % 8 == 2) ? 5 : 0;
  p.imperfection = id / 8 == 5 ? .7f : .05f;
  return p;
}
} // namespace factory
namespace factory {
inline constexpr int classic = 24, count = classic + 128;
inline const char *const originals[] = {"Tape drift",
                                        "Tape drift / Wide",
                                        "Dark BBD",
                                        "Dark BBD / Wide",
                                        "Dub return",
                                        "Dub return / Wide",
                                        "Sub echo",
                                        "Sub echo / Wide",
                                        "Vintage ensemble",
                                        "Vintage ensemble / Wide",
                                        "Warm chorus",
                                        "Warm chorus / Wide",
                                        "Industrial comb",
                                        "Industrial comb / Wide",
                                        "Valve bus",
                                        "Valve bus / Wide",
                                        "Regeneration",
                                        "Regeneration / Wide",
                                        "Broken clock",
                                        "Broken clock / Wide",
                                        "Hypnotic pulse",
                                        "Hypnotic pulse / Wide",
                                        "Fog",
                                        "Fog / Wide"};
inline std::string title(int id) {
  return id < classic ? originals[id] : name(id - classic);
}
inline Controls program(int id) {
  if (id >= classic)
    return make(id - classic);
  Controls p;
  switch (id + 1) {
  case 1:
    p.effectMode = 0.0f;
    p.delayTime = 0.76f;
    p.feedback = 0.53f;
    p.colour = 0.58f;
    p.overdrive = 0.34f;
    p.cvLevel = 0.06f;
    p.modFreq = 0.22f;
    p.range = 1.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 2:
    p.effectMode = 0.0f;
    p.delayTime = 0.76f;
    p.feedback = 0.53f;
    p.colour = 0.58f;
    p.overdrive = 0.34f;
    p.cvLevel = 0.06f;
    p.modFreq = 0.22f;
    p.range = 1.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 3:
    p.effectMode = 0.0f;
    p.delayTime = 0.9f;
    p.feedback = 0.57f;
    p.colour = 0.39f;
    p.overdrive = 0.39f;
    p.cvLevel = 0.04f;
    p.modFreq = 0.3f;
    p.range = 1.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 4:
    p.effectMode = 0.0f;
    p.delayTime = 0.9f;
    p.feedback = 0.57f;
    p.colour = 0.39f;
    p.overdrive = 0.39f;
    p.cvLevel = 0.04f;
    p.modFreq = 0.3f;
    p.range = 1.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 5:
    p.effectMode = 0.0f;
    p.delayTime = 1.0f;
    p.feedback = 0.75f;
    p.colour = 0.53f;
    p.overdrive = 0.18f;
    p.cvLevel = 0.015f;
    p.modFreq = 0.1f;
    p.range = 1.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 6:
    p.effectMode = 0.0f;
    p.delayTime = 1.0f;
    p.feedback = 0.75f;
    p.colour = 0.53f;
    p.overdrive = 0.18f;
    p.cvLevel = 0.015f;
    p.modFreq = 0.1f;
    p.range = 1.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 7:
    p.effectMode = 0.0f;
    p.delayTime = 0.89f;
    p.feedback = 0.73f;
    p.colour = 0.15f;
    p.overdrive = 0.4f;
    p.cvLevel = 0.12f;
    p.modFreq = 0.17f;
    p.range = 1.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 8:
    p.effectMode = 0.0f;
    p.delayTime = 0.89f;
    p.feedback = 0.73f;
    p.colour = 0.15f;
    p.overdrive = 0.4f;
    p.cvLevel = 0.12f;
    p.modFreq = 0.17f;
    p.range = 1.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 9:
    p.effectMode = 2.0f;
    p.delayTime = 0.52f;
    p.feedback = 0.15f;
    p.colour = 0.69f;
    p.overdrive = 0.32f;
    p.cvLevel = 0.6f;
    p.modFreq = 0.35f;
    p.range = 0.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 10:
    p.effectMode = 2.0f;
    p.delayTime = 0.52f;
    p.feedback = 0.15f;
    p.colour = 0.69f;
    p.overdrive = 0.32f;
    p.cvLevel = 0.6f;
    p.modFreq = 0.35f;
    p.range = 0.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 11:
    p.effectMode = 2.0f;
    p.delayTime = 0.7f;
    p.feedback = 0.21f;
    p.colour = 0.6f;
    p.overdrive = 0.5f;
    p.cvLevel = 0.5f;
    p.modFreq = 0.22f;
    p.range = 0.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 12:
    p.effectMode = 2.0f;
    p.delayTime = 0.7f;
    p.feedback = 0.21f;
    p.colour = 0.6f;
    p.overdrive = 0.5f;
    p.cvLevel = 0.5f;
    p.modFreq = 0.22f;
    p.range = 0.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 13:
    p.effectMode = 1.0f;
    p.delayTime = 0.21f;
    p.feedback = 0.83f;
    p.colour = 0.88f;
    p.overdrive = 0.57f;
    p.cvLevel = 0.82f;
    p.modFreq = 0.16f;
    p.range = 0.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.55f;
    break;
  case 14:
    p.effectMode = 1.0f;
    p.delayTime = 0.21f;
    p.feedback = 0.83f;
    p.colour = 0.88f;
    p.overdrive = 0.57f;
    p.cvLevel = 0.82f;
    p.modFreq = 0.16f;
    p.range = 0.0f;
    p.width = 1.5f;
    p.negative = 1.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.55f;
    break;
  case 15:
    p.effectMode = 0.0f;
    p.delayTime = 0.0f;
    p.feedback = 0.0f;
    p.colour = 1.0f;
    p.overdrive = 0.92f;
    p.cvLevel = 0.0f;
    p.modFreq = 0.0f;
    p.range = 0.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 16:
    p.effectMode = 0.0f;
    p.delayTime = 0.0f;
    p.feedback = 0.0f;
    p.colour = 1.0f;
    p.overdrive = 0.92f;
    p.cvLevel = 0.0f;
    p.modFreq = 0.0f;
    p.range = 0.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 17:
    p.effectMode = 0.0f;
    p.delayTime = 0.74f;
    p.feedback = 0.98f;
    p.colour = 0.85f;
    p.overdrive = 0.39f;
    p.cvLevel = 0.08f;
    p.modFreq = 0.28f;
    p.range = 1.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.55f;
    break;
  case 18:
    p.effectMode = 0.0f;
    p.delayTime = 0.74f;
    p.feedback = 0.98f;
    p.colour = 0.85f;
    p.overdrive = 0.39f;
    p.cvLevel = 0.08f;
    p.modFreq = 0.28f;
    p.range = 1.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.55f;
    break;
  case 19:
    p.effectMode = 1.0f;
    p.delayTime = 0.35f;
    p.feedback = 0.55f;
    p.colour = 0.72f;
    p.overdrive = 0.24f;
    p.cvLevel = 0.71f;
    p.modFreq = 0.64f;
    p.range = 0.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 5.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 20:
    p.effectMode = 1.0f;
    p.delayTime = 0.35f;
    p.feedback = 0.55f;
    p.colour = 0.72f;
    p.overdrive = 0.24f;
    p.cvLevel = 0.71f;
    p.modFreq = 0.64f;
    p.range = 0.0f;
    p.width = 1.5f;
    p.negative = 1.0f;
    p.cross = 1.0f;
    p.shape = 5.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 21:
    p.effectMode = 0.0f;
    p.delayTime = 0.77f;
    p.feedback = 0.62f;
    p.colour = 0.48f;
    p.overdrive = 0.21f;
    p.cvLevel = 0.44f;
    p.modFreq = 0.28f;
    p.range = 1.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 4.0f;
    p.output = 0.76f;
    break;
  case 22:
    p.effectMode = 0.0f;
    p.delayTime = 0.77f;
    p.feedback = 0.62f;
    p.colour = 0.48f;
    p.overdrive = 0.21f;
    p.cvLevel = 0.44f;
    p.modFreq = 0.28f;
    p.range = 1.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 4.0f;
    p.output = 0.76f;
    break;
  case 23:
    p.effectMode = 2.0f;
    p.delayTime = 0.61f;
    p.feedback = 0.41f;
    p.colour = 0.42f;
    p.overdrive = 0.45f;
    p.cvLevel = 0.44f;
    p.modFreq = 0.11f;
    p.range = 0.0f;
    p.width = 1.0f;
    p.negative = 0.0f;
    p.cross = 0.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  case 24:
    p.effectMode = 2.0f;
    p.delayTime = 0.61f;
    p.feedback = 0.41f;
    p.colour = 0.42f;
    p.overdrive = 0.45f;
    p.cvLevel = 0.44f;
    p.modFreq = 0.11f;
    p.range = 0.0f;
    p.width = 1.5f;
    p.negative = 0.0f;
    p.cross = 1.0f;
    p.shape = 0.0f;
    p.sync = 0.0f;
    p.output = 0.76f;
    break;
  }
  return p;
}
} // namespace factory
