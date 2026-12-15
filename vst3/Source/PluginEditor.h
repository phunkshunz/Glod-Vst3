#pragma once
#include "PluginProcessor.h"
#include <juce_audio_utils/juce_audio_utils.h>
class GlodAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                       private juce::Timer {
  using State = juce::AudioProcessorValueTreeState;
  GlodAudioProcessor &synth;
  State &state;
  struct Dial : juce::LookAndFeel_V4 {
    void drawRotarySlider(juce::Graphics &g, int x, int y, int w, int h,
                          float pos, float lo, float hi,
                          juce::Slider &) override {
      float r = float(juce::jmin(w, h)) * .42f, cx = x + w * .5f,
            cy = y + h * .5f;
      g.setColour(juce::Colour(0xff080909));
      g.fillEllipse(cx - r, cy - r + 3, 2 * r, 2 * r);
      g.setGradientFill(juce::ColourGradient(juce::Colour(0xff525555), cx,
                                             cy - r, juce::Colour(0xff191b1d),
                                             cx, cy + r, false));
      g.fillEllipse(cx - r, cy - r, 2 * r, 2 * r);
      juce::Path arc;
      arc.addCentredArc(cx, cy, r + 3, r + 3, 0, lo, lo + (hi - lo) * pos,
                        true);
      g.setColour(juce::Colour(0xffffae50));
      g.strokePath(arc, juce::PathStrokeType(2));
      g.drawLine(
          juce::Line<float>({cx, cy},
                            juce::Point<float>(cx, cy).getPointOnCircumference(
                                r - 2, lo + (hi - lo) * pos)),
          2);
    }
  } dial;
  struct Control {
    int page;
    juce::Slider s;
    juce::Label label;
    std::unique_ptr<State::SliderAttachment> link;
  };
  std::vector<std::unique_ptr<Control>> controls;
  juce::OwnedArray<juce::TextButton> tabs;
  juce::ComboBox bank;
  juce::TextButton save{"SAVE"}, open{"LOAD"};
  std::unique_ptr<juce::FileChooser> chooser;
  int page = 0;
  void set(juce::String key, float value) {
    if (auto *p = state.getParameter(key)) {
      p->beginChangeGesture();
      p->setValueNotifyingHost(p->convertTo0to1(value));
      p->endChangeGesture();
    }
  }
  void tab(juce::String name) {
    int i = tabs.size();
    auto *t = tabs.add(new juce::TextButton(name));
    addAndMakeVisible(t);
    t->onClick = [this, i] {
      page = i;
      if (i < 3)
        set("effectMode", float(i));
      resized();
      repaint();
    };
  }
  void knob(int i, juce::String key, juce::String name, float a, float b,
            float step) {
    auto &k = *controls.emplace_back(std::make_unique<Control>());
    k.page = i;
    k.s.setLookAndFeel(&dial);
    k.s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    k.s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 84, 20);
    k.s.setRange(a, b, step);
    k.s.setColour(juce::Slider::textBoxOutlineColourId,
                  juce::Colours::transparentBlack);
    k.label.setText(name, juce::dontSendNotification);
    k.label.setJustificationType(juce::Justification::centred);
    k.label.setColour(juce::Label::textColourId, juce::Colour(0xfff1debe));
    addChildComponent(k.s);
    addChildComponent(k.label);
    k.link = std::make_unique<State::SliderAttachment>(state, key, k.s);
  }
  void file(bool write) {
    chooser =
        std::make_unique<juce::FileChooser>("Preset", juce::File{}, "*.xml");
    using F = juce::FileBrowserComponent;
    chooser->launchAsync(
        (write ? F::saveMode | F::warnAboutOverwriting : F::openMode) |
            F::canSelectFiles,
        [safe = juce::Component::SafePointer<GlodAudioProcessorEditor>(this),
         write](const juce::FileChooser &f) {
          if (!safe || f.getResult() == juce::File{})
            return;
          auto path = f.getResult();
          if (write) {
            if (safe->state.copyState().createXml()->writeTo(
                    path.withFileExtension("xml")))
              return;
          } else if (auto xml = juce::XmlDocument::parse(path)) {
            if (xml->hasTagName(safe->state.state.getType().toString())) {
              safe->state.replaceState(juce::ValueTree::fromXml(*xml));
              safe->bank.setTextWhenNothingSelected(
                  path.getFileNameWithoutExtension());
              safe->bank.setSelectedId(0, juce::dontSendNotification);
              return;
            }
          }
          juce::AlertWindow::showMessageBoxAsync(
              juce::MessageBoxIconType::WarningIcon, "GLOD",
              "Preset file error");
        });
  }
  void timerCallback() override {
    int active = int(state.getRawParameterValue("effectMode")->load());
    if (page < 3 && page != active) {
      page = active;
      resized();
      repaint();
    }
    repaint(0, 98, getWidth(), 66);
  }

public:
  explicit GlodAudioProcessorEditor(GlodAudioProcessor &p)
      : AudioProcessorEditor(p), synth(p), state(p.apvts) {
    tab("DELAY");
    knob(0, "delayTime", "Time", 0.0f, 1.0f, 0.001f);
    knob(0, "range", "BBD stages", 0.0f, 1.0f, 1.0f);
    knob(0, "feedback", "Feedback", 0.0f, 1.0f, 0.001f);
    knob(0, "overdrive", "Drive", 0.0f, 1.0f, 0.001f);
    knob(0, "colour", "Colour", 0.0f, 1.0f, 0.001f);
    knob(0, "modFreq", "Rate", 0.0f, 1.0f, 0.001f);
    knob(0, "cvLevel", "Depth", 0.0f, 1.0f, 0.001f);
    knob(0, "syncTime", "Delay sync", 0.0f, 6.0f, 1.0f);
    knob(0, "imperfection", "Clock noise", 0.0f, 1.0f, 0.001f);
    tab("FLANGER");
    knob(1, "negative", "Negative FB", 0.0f, 1.0f, 1.0f);
    knob(1, "resonance", "Resonance", 0.0f, 1.0f, 0.001f);
    tab("ENSEMBLE");
    knob(2, "phaseInvert", "Invert R", 0.0f, 1.0f, 1.0f);
    knob(2, "width", "Width", 0.0f, 2.0f, 0.001f);
    knob(2, "fast", "Fast Hz", 0.1f, 15.0f, 0.001f);
    knob(2, "offset1", "Tap 1", 0.0f, 1.0f, 0.001f);
    knob(2, "offset2", "Tap 2", 0.0f, 1.0f, 0.001f);
    knob(2, "offset3", "Tap 3", 0.0f, 1.0f, 0.001f);
    knob(2, "offset4", "Tap 4", 0.0f, 1.0f, 0.001f);
    knob(2, "offset5", "Tap 5", 0.0f, 1.0f, 0.001f);
    knob(2, "offset6", "Tap 6", 0.0f, 1.0f, 0.001f);
    tab("TUBE");
    knob(3, "bias", "Bias", -0.5f, 0.5f, 0.001f);
    knob(3, "warmth", "Warmth", 0.0f, 1.0f, 0.001f);
    knob(3, "tubeMix", "Tube mix", 0.0f, 1.0f, 0.001f);
    knob(3, "trim", "Tube level", 0.0f, 1.5f, 0.001f);
    tab("MODULATION");
    knob(4, "cvSource", "Source", 0.0f, 3.0f, 1.0f);
    knob(4, "shape", "Waveform", 0.0f, 5.0f, 1.0f);
    knob(4, "sync", "LFO sync", 0.0f, 7.0f, 1.0f);
    knob(4, "phase", "Phase", 0.0f, 1.0f, 0.001f);
    knob(4, "stereo", "Stereo phase", 0.0f, 1.0f, 0.001f);
    tab("PATCHER");
    knob(5, "target", "Mod target", 0.0f, 5.0f, 1.0f);
    knob(5, "amount", "Amount", -1.0f, 1.0f, 0.001f);
    knob(5, "tubePath", "Tube path", 0.0f, 2.0f, 1.0f);
    knob(5, "filterPath", "Filter path", 0.0f, 2.0f, 1.0f);
    knob(5, "cross", "Cross return", 0.0f, 1.0f, 1.0f);

    knob(-1, "inLevel", "Input", 0.0f, 1.0f, 0.001f);
    knob(-1, "dryWet", "Dry / Wet", 0.0f, 1.0f, 0.001f);
    knob(-1, "output", "Output", 0.0f, 1.0f, 0.001f);
    knob(-1, "effectMode", "Mode", 0.0f, 2.0f, 1.0f);
    knob(1, "delayTime", "Time", 0.0f, 1.0f, 0.001f);
    knob(1, "feedback", "Feedback", 0.0f, 1.0f, 0.001f);
    knob(1, "overdrive", "Drive", 0.0f, 1.0f, 0.001f);
    knob(1, "colour", "Colour", 0.0f, 1.0f, 0.001f);
    knob(1, "modFreq", "Rate", 0.0f, 1.0f, 0.001f);
    knob(1, "cvLevel", "Depth", 0.0f, 1.0f, 0.001f);
    knob(2, "delayTime", "Time", 0.0f, 1.0f, 0.001f);
    knob(2, "feedback", "Feedback", 0.0f, 1.0f, 0.001f);
    knob(2, "overdrive", "Drive", 0.0f, 1.0f, 0.001f);
    knob(2, "colour", "Colour", 0.0f, 1.0f, 0.001f);
    knob(2, "modFreq", "Rate", 0.0f, 1.0f, 0.001f);
    knob(2, "cvLevel", "Depth", 0.0f, 1.0f, 0.001f);
    knob(2, "range", "BBD stages", 0.0f, 1.0f, 1.0f);
    knob(3, "overdrive", "Drive", 0.0f, 1.0f, 0.001f);
    knob(3, "colour", "Colour", 0.0f, 1.0f, 0.001f);
    knob(4, "modFreq", "Rate", 0.0f, 1.0f, 0.001f);
    knob(4, "cvLevel", "Depth", 0.0f, 1.0f, 0.001f);
    knob(5, "feedback", "Feedback", 0.0f, 1.0f, 0.001f);
    knob(5, "colour", "Colour", 0.0f, 1.0f, 0.001f);
    knob(5, "overdrive", "Drive", 0.0f, 1.0f, 0.001f);
    bank.addItem("Tape drift", 1);
    bank.addItem("Tape drift / Wide", 2);
    bank.addItem("Dark BBD", 3);
    bank.addItem("Dark BBD / Wide", 4);
    bank.addItem("Dub return", 5);
    bank.addItem("Dub return / Wide", 6);
    bank.addItem("Sub echo", 7);
    bank.addItem("Sub echo / Wide", 8);
    bank.addItem("Vintage ensemble", 9);
    bank.addItem("Vintage ensemble / Wide", 10);
    bank.addItem("Warm chorus", 11);
    bank.addItem("Warm chorus / Wide", 12);
    bank.addItem("Industrial comb", 13);
    bank.addItem("Industrial comb / Wide", 14);
    bank.addItem("Valve bus", 15);
    bank.addItem("Valve bus / Wide", 16);
    bank.addItem("Regeneration", 17);
    bank.addItem("Regeneration / Wide", 18);
    bank.addItem("Broken clock", 19);
    bank.addItem("Broken clock / Wide", 20);
    bank.addItem("Hypnotic pulse", 21);
    bank.addItem("Hypnotic pulse / Wide", 22);
    bank.addItem("Fog", 23);
    bank.addItem("Fog / Wide", 24);

    for (auto *c : std::array<juce::Component *, 3>{&save, &open, &bank})
      addAndMakeVisible(c);
    save.onClick = [this] { file(true); };
    open.onClick = [this] { file(false); };
    bank.setTextWhenNothingSelected("Factory presets");
    bank.onChange = [this] {
      if (!bank.getSelectedId())
        return;
      for (auto *p : synth.getParameters())
        p->setValueNotifyingHost(p->getDefaultValue());
      switch (bank.getSelectedId()) {
      case 1:
        set("effectMode", 0.0f);
        set("delayTime", 0.76f);
        set("feedback", 0.53f);
        set("colour", 0.58f);
        set("overdrive", 0.34f);
        set("cvLevel", 0.06f);
        set("modFreq", 0.22f);
        set("range", 1.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 2:
        set("effectMode", 0.0f);
        set("delayTime", 0.76f);
        set("feedback", 0.53f);
        set("colour", 0.58f);
        set("overdrive", 0.34f);
        set("cvLevel", 0.06f);
        set("modFreq", 0.22f);
        set("range", 1.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 3:
        set("effectMode", 0.0f);
        set("delayTime", 0.9f);
        set("feedback", 0.57f);
        set("colour", 0.39f);
        set("overdrive", 0.39f);
        set("cvLevel", 0.04f);
        set("modFreq", 0.3f);
        set("range", 1.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 4:
        set("effectMode", 0.0f);
        set("delayTime", 0.9f);
        set("feedback", 0.57f);
        set("colour", 0.39f);
        set("overdrive", 0.39f);
        set("cvLevel", 0.04f);
        set("modFreq", 0.3f);
        set("range", 1.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 5:
        set("effectMode", 0.0f);
        set("delayTime", 1.0f);
        set("feedback", 0.75f);
        set("colour", 0.53f);
        set("overdrive", 0.18f);
        set("cvLevel", 0.015f);
        set("modFreq", 0.1f);
        set("range", 1.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 6:
        set("effectMode", 0.0f);
        set("delayTime", 1.0f);
        set("feedback", 0.75f);
        set("colour", 0.53f);
        set("overdrive", 0.18f);
        set("cvLevel", 0.015f);
        set("modFreq", 0.1f);
        set("range", 1.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 7:
        set("effectMode", 0.0f);
        set("delayTime", 0.89f);
        set("feedback", 0.73f);
        set("colour", 0.15f);
        set("overdrive", 0.4f);
        set("cvLevel", 0.12f);
        set("modFreq", 0.17f);
        set("range", 1.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 8:
        set("effectMode", 0.0f);
        set("delayTime", 0.89f);
        set("feedback", 0.73f);
        set("colour", 0.15f);
        set("overdrive", 0.4f);
        set("cvLevel", 0.12f);
        set("modFreq", 0.17f);
        set("range", 1.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 9:
        set("effectMode", 2.0f);
        set("delayTime", 0.52f);
        set("feedback", 0.15f);
        set("colour", 0.69f);
        set("overdrive", 0.32f);
        set("cvLevel", 0.6f);
        set("modFreq", 0.35f);
        set("range", 0.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 10:
        set("effectMode", 2.0f);
        set("delayTime", 0.52f);
        set("feedback", 0.15f);
        set("colour", 0.69f);
        set("overdrive", 0.32f);
        set("cvLevel", 0.6f);
        set("modFreq", 0.35f);
        set("range", 0.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 11:
        set("effectMode", 2.0f);
        set("delayTime", 0.7f);
        set("feedback", 0.21f);
        set("colour", 0.6f);
        set("overdrive", 0.5f);
        set("cvLevel", 0.5f);
        set("modFreq", 0.22f);
        set("range", 0.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 12:
        set("effectMode", 2.0f);
        set("delayTime", 0.7f);
        set("feedback", 0.21f);
        set("colour", 0.6f);
        set("overdrive", 0.5f);
        set("cvLevel", 0.5f);
        set("modFreq", 0.22f);
        set("range", 0.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 13:
        set("effectMode", 1.0f);
        set("delayTime", 0.21f);
        set("feedback", 0.83f);
        set("colour", 0.88f);
        set("overdrive", 0.57f);
        set("cvLevel", 0.82f);
        set("modFreq", 0.16f);
        set("range", 0.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.55f);
        break;
      case 14:
        set("effectMode", 1.0f);
        set("delayTime", 0.21f);
        set("feedback", 0.83f);
        set("colour", 0.88f);
        set("overdrive", 0.57f);
        set("cvLevel", 0.82f);
        set("modFreq", 0.16f);
        set("range", 0.0f);
        set("width", 1.5f);
        set("negative", 1.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.55f);
        break;
      case 15:
        set("effectMode", 0.0f);
        set("delayTime", 0.0f);
        set("feedback", 0.0f);
        set("colour", 1.0f);
        set("overdrive", 0.92f);
        set("cvLevel", 0.0f);
        set("modFreq", 0.0f);
        set("range", 0.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 16:
        set("effectMode", 0.0f);
        set("delayTime", 0.0f);
        set("feedback", 0.0f);
        set("colour", 1.0f);
        set("overdrive", 0.92f);
        set("cvLevel", 0.0f);
        set("modFreq", 0.0f);
        set("range", 0.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 17:
        set("effectMode", 0.0f);
        set("delayTime", 0.74f);
        set("feedback", 0.98f);
        set("colour", 0.85f);
        set("overdrive", 0.39f);
        set("cvLevel", 0.08f);
        set("modFreq", 0.28f);
        set("range", 1.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.55f);
        break;
      case 18:
        set("effectMode", 0.0f);
        set("delayTime", 0.74f);
        set("feedback", 0.98f);
        set("colour", 0.85f);
        set("overdrive", 0.39f);
        set("cvLevel", 0.08f);
        set("modFreq", 0.28f);
        set("range", 1.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.55f);
        break;
      case 19:
        set("effectMode", 1.0f);
        set("delayTime", 0.35f);
        set("feedback", 0.55f);
        set("colour", 0.72f);
        set("overdrive", 0.24f);
        set("cvLevel", 0.71f);
        set("modFreq", 0.64f);
        set("range", 0.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 5.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 20:
        set("effectMode", 1.0f);
        set("delayTime", 0.35f);
        set("feedback", 0.55f);
        set("colour", 0.72f);
        set("overdrive", 0.24f);
        set("cvLevel", 0.71f);
        set("modFreq", 0.64f);
        set("range", 0.0f);
        set("width", 1.5f);
        set("negative", 1.0f);
        set("cross", 1.0f);
        set("shape", 5.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 21:
        set("effectMode", 0.0f);
        set("delayTime", 0.77f);
        set("feedback", 0.62f);
        set("colour", 0.48f);
        set("overdrive", 0.21f);
        set("cvLevel", 0.44f);
        set("modFreq", 0.28f);
        set("range", 1.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 4.0f);
        set("output", 0.76f);
        break;
      case 22:
        set("effectMode", 0.0f);
        set("delayTime", 0.77f);
        set("feedback", 0.62f);
        set("colour", 0.48f);
        set("overdrive", 0.21f);
        set("cvLevel", 0.44f);
        set("modFreq", 0.28f);
        set("range", 1.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 4.0f);
        set("output", 0.76f);
        break;
      case 23:
        set("effectMode", 2.0f);
        set("delayTime", 0.61f);
        set("feedback", 0.41f);
        set("colour", 0.42f);
        set("overdrive", 0.45f);
        set("cvLevel", 0.44f);
        set("modFreq", 0.11f);
        set("range", 0.0f);
        set("width", 1.0f);
        set("negative", 0.0f);
        set("cross", 0.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      case 24:
        set("effectMode", 2.0f);
        set("delayTime", 0.61f);
        set("feedback", 0.41f);
        set("colour", 0.42f);
        set("overdrive", 0.45f);
        set("cvLevel", 0.44f);
        set("modFreq", 0.11f);
        set("range", 0.0f);
        set("width", 1.5f);
        set("negative", 0.0f);
        set("cross", 1.0f);
        set("shape", 0.0f);
        set("sync", 0.0f);
        set("output", 0.76f);
        break;
      }
    };
    setResizable(true, true);
    setResizeLimits(940, 680, 1800, 1280);
    setSize(1060, 760);
    startTimerHz(25);
  }
  ~GlodAudioProcessorEditor() override {
    for (auto &k : controls)
      k->s.setLookAndFeel(nullptr);
  }
  void paint(juce::Graphics &g) override {
    int w = getWidth();
    g.fillAll(juce::Colour(0xff17191b));
    for (int i = 0; i < 18; i++) {
      g.setColour(juce::Colour(i % 4 == 0 ? 0xff513021 : 0xff78472c));
      g.drawVerticalLine(i, 0, float(getHeight()));
      g.drawVerticalLine(w - i - 1, 0, float(getHeight()));
    }
    g.setColour(juce::Colour(0xfff6dfb9));
    g.setFont(juce::FontOptions(26.f, juce::Font::bold));
    g.drawText("GLOD", 36, 9, 260, 36, juce::Justification::centredLeft);
    g.setFont(juce::FontOptions(14.f));
    float c = synth.uiCorrelation.load();
    g.setColour(juce::Colour(0xffffae50));
    g.fillRect(32, 100,
               int((w - 64) * juce::jlimit(0.f, 1.f, synth.uiEnvLevel.load())),
               4);
    g.drawText(
        "INPUT   →   BBD   →   " +
            juce::String(state.getRawParameterValue("tubePath")->load() == 2
                             ? "DIRECT"
                             : "TUBE") +
            "   →   " +
            juce::String(state.getRawParameterValue("filterPath")->load() == 2
                             ? "DIRECT"
                             : "COLOUR") +
            "   →   MIX   →   OUTPUT      |      CORR " + juce::String(c, 2) +
            "     SIDE " + juce::String(100 * synth.uiSideFraction.load(), 1) +
            " %",
        32, 109, w - 64, 21, juce::Justification::centredLeft);
    g.drawText(
        "RETURN   ↺   " +
            juce::String(state.getRawParameterValue("tubePath")->load() == 1
                             ? "DIRECT"
                             : "TUBE") +
            "   →   " +
            juce::String(state.getRawParameterValue("filterPath")->load() == 1
                             ? "DIRECT"
                             : "COLOUR") +
            "   →   BBD       /       " +
            juce::String(synth.cvActive.load() ? "EXTERNAL CV"
                                               : "INTERNAL MOD") +
            "      •      " + juce::String(synth.ms.load(), 2) + " ms",
        32, 133, w - 64, 21, juce::Justification::centredLeft);
  }
  void resized() override {
    int w = getWidth();
    bank.setBounds(w - 434, 10, 236, 32);
    save.setBounds(w - 192, 10, 78, 32);
    open.setBounds(w - 108, 10, 78, 32);
    int tw = (w - 60) / tabs.size();
    for (int i = 0; i < tabs.size(); i++) {
      tabs[i]->setBounds(30 + i * tw, 54, tw - 4, 34);
      tabs[i]->setColour(juce::TextButton::buttonColourId,
                         juce::Colour(i == page ? 0xff994913 : 0xff34383a));
    }
    int count = 0;
    for (auto &k : controls)
      if (k->page == page || k->page == -1)
        ++count;
    int cols = juce::jmin(8, juce::jmax(5, (count + 3) / 4)),
        cw = (w - 60) / cols,
        ch = juce::jmin(166, (getHeight() - 175) /
                                 juce::jmax(1, (count + cols - 1) / cols)),
        j = 0;
    for (auto &k : controls) {
      bool on = k->page == page || k->page == -1;
      k->label.setVisible(on);
      k->s.setVisible(on);
      if (on) {
        int x = 30 + j % cols * cw, y = 165 + j / cols * ch;
        k->label.setBounds(x, y, cw, 22);
        k->s.setBounds(x, y + 22, cw, ch - 26);
        ++j;
      }
    }
  }
};
