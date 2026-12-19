#pragma once
#include "KuggePanel.h"
namespace glass {
inline void paint(juce::Graphics &g, float heat, float modulation,
                  bool external,
                  const std::array<std::atomic<float>, 4> &ports) {
  using namespace ArmColours;
  const auto dark = juce::Colour(0xff10110f);
  const auto hot = sodium.interpolatedWith(juce::Colour(0xffffdf93), heat);
  g.setColour(line);
  for (int j = 0; j < 3; ++j) {
    g.drawRoundedRectangle(390.f - j * 3, 170.f - j * 3, 96.f + j * 6,
                           215.f + j * 6, 27, 1);
  }
  g.setColour(dark);
  g.fillRoundedRectangle(393, 173, 90, 209, 26);
  g.setGradientFill(
      juce::ColourGradient(raised, 402, 181, dark, 472, 361, false));
  g.fillRoundedRectangle(403, 184, 70, 181, 30);
  g.setColour(line2);
  g.drawRoundedRectangle(403, 184, 70, 181, 30, 1);
  for (int j : {416, 458}) {
    g.setColour(concrete);
    g.fillRect(j, 219, 2, 130);
    g.setColour(line2);
    g.fillRect(j + 5, 213, 1, 132);
  }
  for (int j : {216, 233, 324, 341}) {
    g.setColour(raised);
    g.fillRoundedRectangle(409.f, float(j), 58, 8, 2);
    g.setColour(line2);
    g.fillRect(410, j, 56, 1);
  }
  g.setGradientFill(juce::ColourGradient(sodium.withAlpha(.15f + .77f * heat),
                                         438, 283, sodium.withAlpha(0.f), 495,
                                         283, true));
  g.fillEllipse(381, 220, 114, 126);
  for (int j = 0; j < 14; ++j) {
    float y = 245.f + j * 5.4f;
    g.setColour(dark.withAlpha(.8f));
    g.drawLine(413, y, 463, y, 2);
    g.setColour(hot.withAlpha(.52f + .48f * heat));
    g.drawLine(428, y, 448, y + 3, 1.8f);
  }
  g.setColour(tema::paperHi.withAlpha(.20f));
  g.fillRoundedRectangle(408, 206, 5, 121, 2);
  g.setColour(tema::paperHi.withAlpha(.48f));
  g.fillRoundedRectangle(421, 191, 34, 4, 2);
  g.setColour(sodium.withAlpha(
      .35f + .65f * std::clamp(.5f + .5f * modulation, 0.f, 1.f)));
  g.fillEllipse(408, 87, 9, 9);
  g.setFont(juce::FontOptions(10.f, juce::Font::bold));
  g.drawText(external ? "CV" : "LFO", 422, 84, 38, 15,
             juce::Justification::centredLeft);
  const char *labels[] = {"INPUT", "CV IN", "L OUT", "R OUT"};
  for (int j = 0; j < 4; ++j) {
    int x = 307 + j * 87;
    g.setColour(muted);
    g.drawText(labels[j], x - 40, 518, 80, 14, juce::Justification::centred);
    g.setColour(line2);
    g.fillEllipse(float(x - 13), 536, 26, 26);
    g.setColour(dark);
    g.fillEllipse(float(x - 10), 539, 20, 20);
    g.setColour((j == 1 ? tema::screenInk : sodium)
                    .withAlpha(std::min(1.f, .08f + ports[j].load() * 2)));
    g.fillEllipse(float(x - 7), 542, 14, 14);
  }
}
} // namespace glass
