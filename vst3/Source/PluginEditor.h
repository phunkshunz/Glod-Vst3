#pragma once
#include "Factory.h"
#include "Glass.h"
#include "KuggePanel.h"
#include "PluginProcessor.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include "Licens.h"
constexpr bool kDemo = MH_DEMO != 0;
constexpr int kAntal = kDemo ? 16 : factory::count;   // presets i banken
class GlodPanel final : public juce::Component, private juce::Timer {
  using State = juce::AudioProcessorValueTreeState;
  GlodAudioProcessor &synth;
  State &state;
  ArmLnF dial;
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
    bank.setSelectedId(!id ? (dir > 0 ? 1 : kAntal)
                           : 1 + (id - 1 + dir + kAntal) % kAntal,
                       juce::sendNotificationSync);
  }

  juce::TextButton save{"SAVE"}, open{"LOAD"};
  std::unique_ptr<juce::FileChooser> chooser;
  int page = 0;
  juce::TextButton rangeSwitch{"SHORT"};
  void updateRange() {
    bool longDelay = state.getRawParameterValue("range")->load() > .5f;
    rangeSwitch.setButtonText(longDelay ? "LONG" : "SHORT");
    rangeSwitch.setToggleState(longDelay, juce::dontSendNotification);
  }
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
    configureDial(k.s, k.label);
    k.s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);

    k.s.setRange(a, b, step);
    k.s.setColour(juce::Slider::textBoxOutlineColourId,
                  juce::Colours::transparentBlack);

    k.label.setJustificationType(juce::Justification::centred);
    k.label.setText(name.toUpperCase(), juce::dontSendNotification);
    addChildComponent(k.s);
    addChildComponent(k.label);
    k.link = std::make_unique<State::SliderAttachment>(state, key, k.s);
    juce::String names;
    if (key == "modFreq") {
      k.s.textFromValueFunction = [](double v) {
        return juce::String(.1 * std::pow(300., v), 2) + " Hz";
      };
      k.s.valueFromTextFunction = [](const juce::String &v) {
        return std::log(std::max(.1, v.getDoubleValue()) * 10.) /
               std::log(300.);
      };
      k.s.updateText();
    }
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
        [safe = juce::Component::SafePointer<GlodPanel>(this),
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
    repaint(893, 588, 385, 186);
    int active = int(state.getRawParameterValue("effectMode")->load());
    if (page < 3 && page != active) {
      page = active;
      resized();
      repaint();
    }
    for (int i = 0; i < 3; ++i)
      tabs[i]->setToggleState(i == active, juce::dontSendNotification);
    updateRange();
    repaint(265, 78, 345, 495);
    repaint(20, 530, 220, 30);
    repaint(640, 485, 620, 76);
    repaint(900, 710, 370, 60);
  }

public:
  explicit GlodPanel(GlodAudioProcessor &p) : synth(p), state(p.apvts) {
    addAndMakeVisible(rangeSwitch);
    rangeSwitch.onClick = [this] {
      set("range",
          state.getRawParameterValue("range")->load() > .5f ? 0.f : 1.f);
      updateRange();
    };
    updateRange();
    tab("DELAY");
    knob(0, "delayTime", "Delay time", 0.0f, 1.0f, 0.001f);
    knob(0, "range", "BBD stages", 0.0f, 1.0f, 1.0f);
    knob(0, "feedback", "Feedback", 0.0f, 1.0f, 0.001f);
    knob(0, "overdrive", "Overdrive", 0.0f, 1.0f, 0.001f);
    knob(0, "colour", "Colour", 0.0f, 1.0f, 0.001f);
    knob(0, "modFreq", "Mod freq", 0.0f, 1.0f, 0.001f);
    knob(0, "cvLevel", "CV level", 0.0f, 1.0f, 0.001f);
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
    knob(3, "bias", "Bias", -0.5f, 0.5f, 0.001f);
    knob(3, "warmth", "Warmth", 0.0f, 1.0f, 0.001f);
    knob(3, "tubeMix", "Tube mix", 0.0f, 1.0f, 0.001f);
    knob(3, "trim", "Tube level", 0.0f, 1.5f, 0.001f);
    knob(4, "cvSource", "Source", 0.0f, 3.0f, 1.0f);
    knob(4, "shape", "Waveform", 0.0f, 5.0f, 1.0f);
    knob(4, "sync", "LFO sync", 0.0f, 7.0f, 1.0f);
    knob(4, "phase", "Phase", 0.0f, 1.0f, 0.001f);
    knob(4, "stereo", "Stereo phase", 0.0f, 1.0f, 0.001f);
    knob(5, "target", "Mod target", 0.0f, 5.0f, 1.0f);
    knob(5, "amount", "Amount", -1.0f, 1.0f, 0.001f);
    knob(5, "tubePath", "Tube path", 0.0f, 2.0f, 1.0f);
    knob(5, "filterPath", "Filter path", 0.0f, 2.0f, 1.0f);
    knob(5, "cross", "Cross return", 0.0f, 1.0f, 1.0f);

    knob(-1, "inLevel", "In level", 0.0f, 1.0f, 0.001f);
    knob(-1, "dryWet", "Dry / Wet", 0.0f, 1.0f, 0.001f);
    knob(-1, "output", "Output", 0.0f, 1.0f, 0.001f);
    knob(-1, "effectMode", "Mode", 0.0f, 2.0f, 1.0f);

    addAndMakeVisible(prev);
    addAndMakeVisible(next);
    prev.onClick = [this] { stepPreset(-1); };
    next.onClick = [this] { stepPreset(1); };
    bank.addSectionHeading("Originals");
    for (int i = 0; i < kAntal; ++i) {
      if (i >= factory::classic && (i - factory::classic) % 8 == 0)
        bank.addSectionHeading(
            factory::families[(i - factory::classic) / 8].name);
      bank.addItem(juce::String(i + 1) + "  " + juce::String(factory::title(i)),
                   i + 1);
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
    if (kDemo)
      // DEMO: ENSEMBLE-tapparna, RÖR och PATCHER är låsta (finns i fullversionen)
      for (int i : {14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31, 32, 33})
        controls.at(size_t(i))->s.setEnabled(false);
    setLookAndFeel(&dial);
    setSize(1290, 780);
    startTimerHz(25);
  }
  ~GlodPanel() override {
    stopTimer();
    setLookAndFeel(nullptr);
    for (auto &k : controls)
      k->s.setLookAndFeel(nullptr);
  }

  void racks() {
    // Parameter order follows the original attachments, one instance per ID.
    auto row = [&](int first, int n, int x, int y, int width, int h,
                   int colour) {
      for (int j = 0; j < n; ++j) {
        auto &k = *controls.at(size_t(first + j));
        k.label.setVisible(true);
        k.s.setVisible(true);
        putDial(k.s, k.label, {x + j * width / n, y, width / n, h}, colour);
      }
    };
    row(36, 2, 20, 88, 222, 94, 0);
    row(7, 2, 20, 296, 222, 85, 1);
    row(9, 2, 20, 412, 222, 84, 2);
    // Fusion front panel, top to bottom: modulation, gain, colour, mix.
    constexpr int pairs[][2] = {{5, 0}, {3, 2}, {34, 4}, {6, 35}};
    for (int i = 0; i < 4; ++i)
      for (int j = 0; j < 2; ++j)
        row(pairs[i][j], 1, (i == 3 ? 302 + j * 150 : 266 + j * 222),
            84 + i * 109, 122, 100, i % 3);
    rangeSwitch.setBounds(402, 109, 72, 24);
    row(11, 3, 642, 96, 620, 87, 1);
    row(14, 6, 642, 211, 620, 82, 2);
    row(20, 4, 18, 650, 308, 92, 0);
    row(24, 5, 350, 650, 525, 92, 1);
    row(29, 5, 642, 378, 620, 86, 0);
  }
  void paint(juce::Graphics &g) override {
    heading(g, juce::String::fromUTF8(kDemo ? "GLÖD DEMO" : "GLÖD"),
            juce::String::fromUTF8("ANALOG FUSION  ·  MASKINHALLEN  /  PHUNKSHUNZ AUDIO"));
    // presetlisten överst, som på RELÄ
    tele::metal(g, {505.f, 6.f, 520.f, 40.f}, juce::Colour(0xff171713), 4);
    g.setColour(ArmColours::line);
    g.drawRoundedRectangle(505.5f, 6.5f, 519.f, 39.f, 4.f, 1.f);
    drawPanel(g, {12, 56, 238, 522}, "MASTER");
    drawPanel(g, {260, 56, 356, 522}, "FUSION", "BBD");
    glass::paint(g, synth.valveHeat.load(), synth.sourceMonitor.load(),
                 synth.cvActive.load(), synth.portLevel);
    g.setColour(ArmColours::muted);
    g.setFont(juce::FontOptions(10.f, juce::Font::bold));
    g.drawText(rangeSwitch.getToggleState() ? "4096 STAGES" : "1024 STAGES",
               385, 135, 106, 16, juce::Justification::centred);
    drawPanel(g, {626, 56, 652, 259}, "VINTAGE ENSEMBLE", "STEREO");
    drawPanel(g, {626, 325, 652, 253}, "PATCHER", "SIGNAL PATH");
    drawPanel(g, {12, 588, 320, 186}, "TUBE");
    drawPanel(g, {342, 588, 541, 186}, "MODULATION");
    drawPanel(g, {893, 588, 385, 186}, "SCOPE", "METERS");
    drawTrace(g, synth.scope.audio, 898, "OUT L", ArmColours::sodium, false, 620);
    drawTrace(g, synth.scope.control, 898,
              synth.cvActive.load() ? "CV IN" : "MOD L", ArmColours::cold,
              false, 664);
    g.setColour(ArmColours::muted);
    g.setFont(juce::FontOptions(11.f));
    g.drawText("FLANGER", 24, 387, 185, 18, juce::Justification::centredLeft);
    g.drawText("INPUT LEVEL", 24, 512, 180, 16,
               juce::Justification::centredLeft);
    g.setFont(juce::FontOptions(10.5f));
    float c = synth.uiCorrelation.load();
    g.setColour(ArmColours::cold);
    g.fillRect(24, 538,
               int(210 * juce::jlimit(0.f, 1.f, synth.uiEnvLevel.load())), 4);
    g.setFont(juce::FontOptions(13.f, juce::Font::bold));
    auto path = [&](int bypass) {
      return juce::String(state.getRawParameterValue("tubePath")->load() ==
                                  bypass
                              ? "DIRECT"
                              : "TUBE") +
             "    >    " +
             (state.getRawParameterValue("filterPath")->load() == bypass
                  ? "DIRECT"
                  : "COLOUR");
    };
    g.drawText("INPUT    >    BBD    >    " + path(2) +
                   "    >    MIX    >    OUTPUT",
               650, 492, 600, 22, juce::Justification::centredLeft);
    g.drawText("RETURN    >    " + path(1) + "    >    BBD", 650, 525, 600, 22,
               juce::Justification::centredLeft);
    g.drawText("CORR  " + juce::String(c, 2) + "     SIDE  " +
                   juce::String(100 * synth.uiSideFraction.load(), 1) + " %",
               905, 719, 360, 20, juce::Justification::centredLeft);
    g.drawText(
        juce::String(synth.cvActive.load() ? "EXTERNAL CV" : "INTERNAL MOD") +
            "     /     " + juce::String(synth.ms.load(), 2) + " ms",
        905, 743, 360, 20, juce::Justification::centredLeft);
  }
  void resized() override {
    prev.setBounds(511, 11, 30, 30);
    bank.setBounds(545, 11, 440, 30);
    next.setBounds(989, 11, 30, 30);
    open.setBounds(1040, 11, 110, 34);
    save.setBounds(1158, 11, 110, 34);
    for (int i = 0; i < tabs.size(); ++i) {
      tabs[i]->setBounds(24, 193 + i * 28, 214, 24);
      tabs[i]->setToggleState(
          i == page ||
              (i < 3 &&
               i == int(state.getRawParameterValue("effectMode")->load())),
          juce::dontSendNotification);
    }
    racks();
  }
};

class GlodAudioProcessorEditor final : public juce::AudioProcessorEditor {
  GlodPanel panel;
  licens::Ruta ruta;

public:
  explicit GlodAudioProcessorEditor(GlodAudioProcessor &p)
      : AudioProcessorEditor(p), panel(p) {
    sprak::laddaOm();
    addAndMakeVisible(panel);
    addChildComponent(ruta);
    ruta.texter();
    ruta.setVisible(!licens::upplast().load());
    if (juce::SystemStats::getEnvironmentVariable("GLOD_SKARMDUMP", {}).isNotEmpty())
      ruta.setVisible(false);
    setResizable(true, true);
    setResizeLimits(645, 390, 1935, 1170);
    if (auto *c = getConstrainer())
      c->setFixedAspectRatio(1290.0 / 780.0);
    double zoom=1.;
    if(auto* d=juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
      zoom=std::clamp(std::min(d->userArea.getWidth()/1340.,(d->userArea.getHeight()-94)/780.),.5,1.);
    setSize(juce::roundToInt(1290*zoom),juce::roundToInt(780*zoom));
  }
  void resized() override {
    float scale = juce::jmin(getWidth() / 1290.f, getHeight() / 780.f);
    if (scale > 0)
      panel.setTransform(juce::AffineTransform::scale(scale).translated((getWidth()-1290*scale)*.5f,(getHeight()-780*scale)*.5f));
    ruta.setBounds(getLocalBounds());
  }
};
