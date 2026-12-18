#pragma once
#include "Tele.h"
#include "LiveScope.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
// Shared front panel adapted from KUGGE 1.2.0, src/Gui.h.

// Vintage Korg-inspirerad front: mörk emalj, varmvita tryck, tegelröd accent
// och gröna statuslampor.
namespace ArmColours {
const juce::Colour ground{0xff201f1b};
const juce::Colour panel{0xff45463e};
const juce::Colour raised{0xff373730};
const juce::Colour line{0xff716952};
const juce::Colour line2{0xffa99471};
const juce::Colour text{0xfff8eed2};
const juce::Colour muted{0xffe3d6ba};
const juce::Colour sodium{0xffefba68};
const juce::Colour sodiumDk{0xffb98343};
const juce::Colour cold{0xffd9c79d};
const juce::Colour coldDk{0xffbfa67b};
const juce::Colour concrete{0xffe1d2b1};

inline juce::Colour lane(int i) {
  static const juce::Colour c[] = {sodium, cold, coldDk, concrete};
  return c[(size_t)juce::jlimit(0, 3, i)];
}
} // namespace ArmColours

class ArmLnF : public juce::LookAndFeel_V4 {
public:
  ArmLnF() {
    using namespace ArmColours;
    setColour(juce::ResizableWindow::backgroundColourId, ground);
    setColour(juce::TextEditor::backgroundColourId, raised);
    setColour(juce::TextEditor::textColourId, text);
    setColour(juce::TextEditor::outlineColourId, line2);
    setColour(juce::TextEditor::focusedOutlineColourId, sodium);
    setColour(juce::TextEditor::highlightColourId, coldDk);
    setColour(juce::TextEditor::highlightedTextColourId, ground);
    setColour(juce::TextButton::buttonColourId, raised);
    setColour(juce::TextButton::buttonOnColourId, sodium);
    setColour(juce::TextButton::textColourOffId, text);
    setColour(juce::TextButton::textColourOnId, ground);
    setColour(juce::ComboBox::backgroundColourId, raised);
    setColour(juce::ComboBox::textColourId, text);
    setColour(juce::ComboBox::outlineColourId, line2);
    setColour(juce::ComboBox::arrowColourId, sodium);
    setColour(juce::PopupMenu::backgroundColourId, panel);
    setColour(juce::PopupMenu::textColourId, text);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, sodium);
    setColour(juce::PopupMenu::highlightedTextColourId, ground);
    setColour(juce::PopupMenu::headerTextColourId, muted);
    setColour(juce::Slider::rotarySliderFillColourId, sodium);
    setColour(juce::Slider::textBoxTextColourId, text);
    setColour(juce::Slider::textBoxBackgroundColourId, raised);
    setColour(juce::Slider::textBoxOutlineColourId, line2);
    setColour(juce::Label::textColourId, text);
    setColour(juce::ListBox::backgroundColourId, panel);
    setColour(juce::ScrollBar::thumbColourId, line2);
    setColour(juce::ToggleButton::textColourId, text);
    setColour(juce::ToggleButton::tickColourId, sodium);
  }

  juce::Slider::SliderLayout getSliderLayout(juce::Slider &s) override {
    auto layout = juce::LookAndFeel_V4::getSliderLayout(s);
    if (s.isRotary())
      layout.sliderBounds = layout.sliderBounds.withTrimmedBottom(12);
    return layout;
  }
  juce::Label *createSliderTextBox(juce::Slider &s) override {
    auto *l = juce::LookAndFeel_V4::createSliderTextBox(s);
    l->setFont(juce::FontOptions(11.f, juce::Font::bold));
    return l;
  }
  void drawRotarySlider(juce::Graphics &g, int x, int y, int w, int h,
                        float pos, float startAngle, float endAngle,
                        juce::Slider &s) override {
    using namespace ArmColours;
    auto bounds = juce::Rectangle<float>((float)x, (float)y, (float)w, (float)h)
                      .reduced(2.0f);
    const float size = juce::jmin(bounds.getWidth(), bounds.getHeight());
    auto r = juce::Rectangle<float>(size, size).withCentre(bounds.getCentre());
    tele::dial(g,r.getCentreX(),r.getCentreY(),size*.49f,startAngle+pos*(endAngle-startAngle),startAngle,endAngle,s.isMouseOverOrDragging()?sodium:cold);
  }

  void drawButtonBackground(juce::Graphics &g, juce::Button &b,
                            const juce::Colour &bg, bool over,
                            bool down) override {
    using namespace ArmColours;
    auto r = b.getLocalBounds().toFloat().reduced(0.5f);
    auto c = b.getToggleState()
                 ? b.findColour(juce::TextButton::buttonOnColourId)
                 : bg;
    if (down)
      c = c.brighter(0.15f);
    else if (over)
      c = c.brighter(0.06f);
    tele::metal(g,r,c);
    g.setColour(b.getToggleState() ? c
                                   : (over ? sodium.withAlpha(0.6f) : line2));
    g.drawRoundedRectangle(r, 2.0f, 1.0f);
  }

  juce::Font getTextButtonFont(juce::TextButton &, int h) override {
    return juce::FontOptions(juce::jmin(13.0f, h * 0.5f), juce::Font::bold);
  }
  juce::Font getComboBoxFont(juce::ComboBox &) override {
    return juce::FontOptions(13.0f, juce::Font::bold);
  }
  juce::Font getPopupMenuFont() override { return juce::FontOptions(14.0f); }

  void drawComboBox(juce::Graphics &g, int w, int h, bool, int, int, int, int,
                    juce::ComboBox &box) override {
    using namespace ArmColours;
    auto r = juce::Rectangle<float>(0, 0, (float)w, (float)h).reduced(0.5f);
    tele::metal(g,r,ground);
    g.setColour(box.hasKeyboardFocus(true) ? sodium : line2);
    g.drawRoundedRectangle(r, 4.0f, 1.0f);
    juce::Path arrow;
    const float ax = (float)w - 14.0f, ay = (float)h * 0.5f;
    arrow.addTriangle(ax - 4, ay - 2, ax + 4, ay - 2, ax, ay + 3);
    g.setColour(sodium);
    g.fillPath(arrow);
  }

  void positionComboBoxText(juce::ComboBox &box, juce::Label &label) override {
    label.setBounds(6, 1, box.getWidth() - 24, box.getHeight() - 2);
    label.setFont(getComboBoxFont(box));
  }
};
// Rubrik + lätt upphöjd emaljpanel, med nästan raka hörn som äldre hårdvara.
inline void drawPanel(juce::Graphics &g, juce::Rectangle<int> r,
                      const juce::String &title, const juce::String &sub = {}) {
  using namespace ArmColours;
  tele::enamel(g,r.toFloat());
  if (title.isNotEmpty()) {
    auto t = r.reduced(17, 8).removeFromTop(16);
    g.setColour(sodium);
    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.drawText(title, t, juce::Justification::centredLeft, true);
    if (sub.isNotEmpty()) {
      g.setColour(muted);
      g.setFont(juce::FontOptions(10.0f));
      g.drawText(sub, t, juce::Justification::centredRight, true);
    }
  }
}

inline void heading(juce::Graphics &g, juce::String name, juce::String family) {
  using namespace ArmColours;
  tele::chassis(g,1290,780);
  tele::plaque(g,{15,6,180,39},name);
  g.setColour(muted);
  g.setFont(juce::FontOptions(11.5f,juce::Font::bold));
  g.drawFittedText(family,206,0,205,50,juce::Justification::centredLeft,2);
}
inline void configureDial(juce::Slider &s, juce::Label &l) {
  s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
  s.setRotaryParameters(1.25f * juce::MathConstants<float>::pi,
                        2.75f * juce::MathConstants<float>::pi, true);
  s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 90, 14);
  s.setColour(juce::Slider::textBoxOutlineColourId,
              juce::Colours::transparentBlack);
  s.setColour(juce::Slider::textBoxBackgroundColourId,
              juce::Colours::transparentBlack);
  l.setFont(juce::FontOptions(9.5f));
  l.setJustificationType(juce::Justification::centred);
  l.setColour(juce::Label::textColourId, ArmColours::muted);
}
inline void putDial(juce::Slider &s, juce::Label &l, juce::Rectangle<int> r,
                    int colour) {
  s.setColour(juce::Slider::rotarySliderFillColourId, ArmColours::lane(colour));
  l.setBounds(r.withY(r.getBottom() - 26).withHeight(12));
  l.setInterceptsMouseClicks(false, false);
  l.toFront(false);
  s.setBounds(r);
}

inline void frame(juce::Graphics &g, juce::String left, juce::String main,
                  juce::String lower, juce::String centre) {
  drawPanel(g, {12, 56, 238, 522}, left);
  drawPanel(g, {260, 56, 1018, 522}, main);
  drawPanel(g, {12, 588, 320, 186}, lower);
  drawPanel(g, {342, 588, 541, 186}, centre);
  drawPanel(g, {893, 588, 385, 186}, "PRESETS");
}
inline void presets(juce::Button &prev, juce::ComboBox &bank,
                    juce::Button &next, juce::Button &save,
                    juce::Button &open) {
  prev.setBounds(905, 616, 28, 25);
  bank.setBounds(937, 616, 297, 25);
  next.setBounds(1238, 616, 28, 25);
  open.setBounds(905, 657, 110, 30);
  save.setBounds(1021, 657, 110, 30);
}

inline void drawTrace(juce::Graphics &g, const ScopeTrace &trace, int x,
                      juce::String label, juce::Colour ink,
                      bool envelope = false, int top = 6) {
  juce::Graphics::ScopedSaveState saved(g);
  g.addTransform(juce::AffineTransform::translation(0.f, float(top - 6)));
  tele::metal(g,{float(x),6,375,40},juce::Colour(0xff171713));
  g.setColour(ArmColours::line);
  g.drawRoundedRectangle(float(x) + .5f, 6.5f, 374, 39, 3, 1);
  g.setFont(juce::FontOptions(11.f, juce::Font::bold));
  g.setColour(ink);
  g.drawText(label, x + 10, 7, 78, 38, juce::Justification::centredLeft);
  const float start = float(x + 91);
  const float zero = envelope ? 41.f : 26.f;
  g.setColour(ArmColours::line.withAlpha(.65f));
  g.drawHorizontalLine(int(zero), start, start + 274);
  for (int j = 0; j <= 8; ++j)
    g.drawVerticalLine(int(start + j * 34.25f), 11, 41);
  juce::Path mid, bars;
  const auto head = trace.head.load(std::memory_order_acquire);
  for (unsigned j = 0; j < ScopeTrace::size; ++j) {
    auto v = trace.data[(head + j) % ScopeTrace::size].load(
        std::memory_order_relaxed);
    float px = start + j * 274.f / 255.f;
    float a = zero - ScopeTrace::decode(v) * (envelope ? 30.f : 15.f);
    float b = zero - ScopeTrace::decode(v >> 16) * (envelope ? 30.f : 15.f);
    float y = envelope ? b : (a + b) * .5f;
    if (j == 0)
      mid.startNewSubPath(px, y);
    else
      mid.lineTo(px, y);
    bars.startNewSubPath(px, envelope ? zero : a);
    bars.lineTo(px, b);
  }
  g.setColour(ink.withAlpha(envelope ? .38f : .8f));
  g.strokePath(bars, juce::PathStrokeType(1.05f));
  g.setColour(ink);
  g.strokePath(mid, juce::PathStrokeType(1.25f, juce::PathStrokeType::curved));
}
