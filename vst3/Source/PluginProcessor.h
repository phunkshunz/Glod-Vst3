#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>

class GlodAudioProcessor : public juce::AudioProcessor
{
public:
    GlodAudioProcessor();
    ~GlodAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    // Live UI telemetry (safe lock-free atomics for tube glow & LFO lamp)
    std::atomic<float> uiEnvLevel { 0.0f };
    std::atomic<float> uiCorrelation { 0.0f }, uiSideFraction { 0.0f };
    std::atomic<float> uiLfoPhase { 0.0f };

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    static inline float triodeShape (float x, float driveNorm)
    {
        const float gain = 1.0f + std::pow (driveNorm, 1.35f) * 14.0f;
        const float bias = 0.08f + driveNorm * 0.20f;
        const float biased = x * gain + bias;
        float y = 0.0f;
        if (biased >= 0.0f)
            y = std::tanh (biased * 1.12f);
        else
            y = std::tanh (biased * 0.88f) * 1.06f;

        const float dcZero = std::tanh (bias * 1.12f);
        return juce::jlimit (-1.2f, 1.2f, (y - dcZero) * (0.94f - driveNorm * 0.14f));
    }

    std::array<float, 2> bbdState {}, feedbackDC {}, feedbackPrev {}, tubePrev {};
    std::array<float, 2> clockPhase {}, heldSample {};
    std::array<float, 2> antiAlias2 {}, reconstruction {}, feedbackColour {};
    std::array<float, 2> previousInput {}, clockPrevious {};
    std::array<float, 9> smoothed {};
    bool smoothingReady = false;
    double currentSampleRate { 44100.0 };

    // Dual BBD delay lines (supports up to 1 second for smooth pitch-bending)
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> delayLineL { 96000 };
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> delayLineR { 96000 };

    // Lowpass COLOUR filters inside wet/feedback paths
    juce::dsp::StateVariableTPTFilter<float> colourFilterL;
    juce::dsp::StateVariableTPTFilter<float> colourFilterR;

    // DC blocking highpass state after asymmetric tube waveshaper
    std::array<float, 2> dcPrevIn { 0.0f, 0.0f };
    std::array<float, 2> dcPrevOut { 0.0f, 0.0f };

    // Feedback state & modulation oscillators
    std::array<float, 2> feedbackState { 0.0f, 0.0f };
    float lfoPhase { 0.0f };
    double energyL = 0, energyR = 0, crossEnergy = 0, meterAlpha = 0;
    float shPhase { 0.0f };
    float shValue { 0.0f };
    float envFollower { 0.0f };
    float fastChorusPhase { 0.0f };

    std::array<float, 2> smoothDelay { 0.0f, 0.0f };
    juce::Random rng;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GlodAudioProcessor)
};
