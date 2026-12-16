#pragma once
#include "Factory.h"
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
  juce::TextButton prev{"<"}, next{">"};
  void stepPreset(int dir) {
    int id = bank.getSelectedId();
    bank.setSelectedId(!id ? (dir > 0 ? 1 : factory::count)
                           : 1 + (id - 1 + dir + factory::count) %
                                     factory::count,
                       juce::sendNotificationSync);
  }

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
    juce::String names;
    if (key == "range")
      names = "1024|4096";
    if (key == "effectMode")
      names = "Delay|Flanger|Ensemble";
    if (key == "shape")
      names = "Sine|Triangle|Saw|Square|Random|S & H";
    if (key == "cvSource")
      names = "Dual|Internal|Drift|S & H";
    if (key == "target")
      names = "Off|Feedback|Colour|Drive|Time|Mix";
    if (key == "tubePath")
      names = "Both|Output|Return";
    if (key == "filterPath")
      names = "Both|Output|Return";
    if (key == "sync")
      names = "Free|8 beats|4 beats|2 beats|1 beat|1/2 beat|1/4 beat|1/8 beat";
    if (key == "syncTime")
      names = "Free|1/64 beat|1/32 beat|1/16 beat|1/8 beat|1/4 beat|1/2 beat";

    if (names.isEmpty() && step == 1 && a == 0 && b == 1)
      names = "Off|On";
    if (names.isNotEmpty()) {
      auto options = juce::StringArray::fromTokens(names, "|", "");
      k.s.textFromValueFunction = [options](double value) {
        return options[juce::jlimit(0, options.size() - 1,
                                    juce::roundToInt(value))];
      };
      k.s.setTextBoxIsEditable(false);
      k.s.updateText();
    }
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
              safe->state.state.removeProperty("factoryProgram", nullptr);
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
    addAndMakeVisible(prev);
    addAndMakeVisible(next);
    prev.onClick = [this] { stepPreset(-1); };
    next.onClick = [this] { stepPreset(1); };
    bank.addSectionHeading("Originals");
    for (int i = 0; i < factory::count; ++i) {
      if (i >= factory::classic && (i - factory::classic) % 8 == 0)
        bank.addSectionHeading(
            factory::families[(i - factory::classic) / 8].name);
      bank.addItem(juce::String(factory::title(i)), i + 1);
    }
    bank.setSelectedId(int(state.state.getProperty("factoryProgram", 0)),
                       juce::dontSendNotification);
    for (auto *c : std::array<juce::Component *, 3>{&save, &open, &bank})
      addAndMakeVisible(c);
    save.onClick = [this] { file(true); };
    open.onClick = [this] { file(false); };
    bank.setTextWhenNothingSelected("Factory presets");
    bank.onChange = [this] {
      if (!bank.getSelectedId())
        return;
      const auto values = factory::program(bank.getSelectedId() - 1);
      set("delayTime", values.delayTime);
      set("range", values.range);
      set("feedback", values.feedback);
      set("overdrive", values.overdrive);
      set("colour", values.colour);
      set("modFreq", values.modFreq);
      set("cvLevel", values.cvLevel);
      set("syncTime", values.syncTime);
      set("imperfection", values.imperfection);
      set("negative", values.negative);
      set("resonance", values.resonance);
      set("phaseInvert", values.phaseInvert);
      set("width", values.width);
      set("fast", values.fast);
      set("offset1", values.offset1);
      set("offset2", values.offset2);
      set("offset3", values.offset3);
      set("offset4", values.offset4);
      set("offset5", values.offset5);
      set("offset6", values.offset6);
      set("bias", values.bias);
      set("warmth", values.warmth);
      set("tubeMix", values.tubeMix);
      set("trim", values.trim);
      set("cvSource", values.cvSource);
      set("shape", values.shape);
      set("sync", values.sync);
      set("phase", values.phase);
      set("stereo", values.stereo);
      set("target", values.target);
      set("amount", values.amount);
      set("tubePath", values.tubePath);
      set("filterPath", values.filterPath);
      set("cross", values.cross);
      set("inLevel", values.inLevel);
      set("dryWet", values.dryWet);
      set("output", values.output);
      set("effectMode", values.effectMode);
      state.state.setProperty("factoryProgram", bank.getSelectedId(), nullptr);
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
    prev.setBounds(w - 542, 10, 32, 32);
    bank.setBounds(w - 506, 10, 270, 32);
    next.setBounds(w - 232, 10, 32, 32);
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
