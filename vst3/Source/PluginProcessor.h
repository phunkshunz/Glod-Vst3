#pragma once
#include "LiveScope.h"
#include "Fusion.h"

// DEMO: byggs med -DMH_DEMO=ON. 16 presets, ENSEMBLE-tapparna, RÖR och PATCHER låsta.
#ifndef MH_DEMO
 #define MH_DEMO 0
#endif
#include <array>
#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class GlodAudioProcessor : public juce::AudioProcessor {
public:
  GlodAudioProcessor();
  ~GlodAudioProcessor() override = default;

  void prepareToPlay(double sampleRate, int samplesPerBlock) override;
  void releaseResources() override;
  bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
  void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

  juce::AudioProcessorEditor *createEditor() override;
  bool hasEditor() const override { return true; }

  const juce::String getName() const override { return juce::String::fromUTF8(MH_DEMO ? "GLÖD DEMO" : "GLÖD"); }
  bool acceptsMidi() const override { return false; }
  bool producesMidi() const override { return false; }
  bool isMidiEffect() const override { return false; }
  double getTailLengthSeconds() const override { return 2.5; }

  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const juce::String getProgramName(int) override { return {}; }
  void changeProgramName(int, const juce::String &) override {}

  void getStateInformation(juce::MemoryBlock &destData) override;
  void setStateInformation(const void *data, int sizeInBytes) override;

  juce::AudioProcessorValueTreeState apvts;

  // Live UI telemetry (safe lock-free atomics for tube glow & LFO lamp)
  LiveScope scope;
  std::atomic<float> valveHeat{0}, sourceMonitor{0};
  std::array<std::atomic<float>,4> portLevel{{0.f,0.f,0.f,0.f}};
  std::atomic<float> uiEnvLevel{0.0f};
  std::atomic<float> uiCorrelation{0.0f}, uiSideFraction{0.0f};
  std::atomic<float> uiLfoPhase{0.0f};

  static juce::AudioProcessorValueTreeState::ParameterLayout
  createParameterLayout();

  Controls readControls() const;
  std::atomic<bool> cvActive{false};
  std::atomic<float> ms{0};

private:
  std::atomic<float> *ptr_delayTime = nullptr;
  std::atomic<float> *ptr_range = nullptr;
  std::atomic<float> *ptr_feedback = nullptr;
  std::atomic<float> *ptr_overdrive = nullptr;
  std::atomic<float> *ptr_colour = nullptr;
  std::atomic<float> *ptr_modFreq = nullptr;
  std::atomic<float> *ptr_cvLevel = nullptr;
  std::atomic<float> *ptr_syncTime = nullptr;
  std::atomic<float> *ptr_imperfection = nullptr;
  std::atomic<float> *ptr_negative = nullptr;
  std::atomic<float> *ptr_resonance = nullptr;
  std::atomic<float> *ptr_phaseInvert = nullptr;
  std::atomic<float> *ptr_width = nullptr;
  std::atomic<float> *ptr_fast = nullptr;
  std::atomic<float> *ptr_offset1 = nullptr;
  std::atomic<float> *ptr_offset2 = nullptr;
  std::atomic<float> *ptr_offset3 = nullptr;
  std::atomic<float> *ptr_offset4 = nullptr;
  std::atomic<float> *ptr_offset5 = nullptr;
  std::atomic<float> *ptr_offset6 = nullptr;
  std::atomic<float> *ptr_bias = nullptr;
  std::atomic<float> *ptr_warmth = nullptr;
  std::atomic<float> *ptr_tubeMix = nullptr;
  std::atomic<float> *ptr_trim = nullptr;
  std::atomic<float> *ptr_cvSource = nullptr;
  std::atomic<float> *ptr_shape = nullptr;
  std::atomic<float> *ptr_sync = nullptr;
  std::atomic<float> *ptr_phase = nullptr;
  std::atomic<float> *ptr_stereo = nullptr;
  std::atomic<float> *ptr_target = nullptr;
  std::atomic<float> *ptr_amount = nullptr;
  std::atomic<float> *ptr_tubePath = nullptr;
  std::atomic<float> *ptr_filterPath = nullptr;
  std::atomic<float> *ptr_cross = nullptr;
  std::atomic<float> *ptr_inLevel = nullptr;
  std::atomic<float> *ptr_dryWet = nullptr;
  std::atomic<float> *ptr_output = nullptr;
  std::atomic<float> *ptr_effectMode = nullptr;

  fusion::Engine engine;
  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GlodAudioProcessor)
};
