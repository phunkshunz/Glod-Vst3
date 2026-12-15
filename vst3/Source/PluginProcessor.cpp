#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

GlodAudioProcessor::GlodAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withInput ("CV In", juce::AudioChannelSet::mono(), false)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout GlodAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayTime", 1 }, "Delay Time", 0.0f, 1.0f, 0.42f));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "effectMode", 1 }, "Effect Mode",
        juce::StringArray { "BBD Delay", "Flanger", "Vintage Ensemble" }, 0));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "feedback", 1 }, "Feedback", 0.0f, 1.0f, 0.32f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "overdrive", 1 }, "Tube Drive", 0.0f, 1.0f, 0.34f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "colour", 1 }, "Colour", 0.0f, 1.0f, 0.58f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "inLevel", 1 }, "Input Level", 0.0f, 1.0f, 0.68f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "modFreq", 1 }, "LFO Rate", 0.0f, 1.0f, 0.28f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cvLevel", 1 }, "Mod Depth", 0.0f, 1.0f, 0.62f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "dryWet", 1 }, "Mix", 0.0f, 1.0f, 0.52f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "output", 1 }, "Output", 0.0f, 1.0f, 0.78f));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "range", 1 }, "BBD Stage",
        juce::StringArray { "1024 (20 ms)", "4096 (200 ms)" }, 0));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "cvSource", 1 }, "CV Source",
        juce::StringArray { "Ensemble Dual-LFO", "Internal LFO", "Analog Drift", "Sample & Hold" }, 0));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "phaseInvert", 1 }, "Out-of-Phase Chorus", true));

    return { params.begin(), params.end() };
}

void GlodAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    energyL = energyR = crossEnergy = 0;
    meterAlpha = 1.0 - std::exp (-1.0 / (0.15 * sampleRate));
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 1 };

    const int maxSamples = static_cast<int> (sampleRate * 1.1) + 64;
    delayLineL.setMaximumDelayInSamples (maxSamples);
    delayLineR.setMaximumDelayInSamples (maxSamples);
    delayLineL.prepare (spec);
    delayLineR.prepare (spec);
    delayLineL.reset();
    delayLineR.reset();

    colourFilterL.prepare (spec);
    colourFilterR.prepare (spec);
    colourFilterL.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
    colourFilterR.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
    colourFilterL.reset();
    colourFilterR.reset();

    feedbackState = { 0.0f, 0.0f };
    antiAlias2.fill (0); reconstruction.fill (0); feedbackColour.fill (0); previousInput.fill (0); clockPrevious.fill (0); smoothingReady = false;
    bbdState.fill (0); feedbackDC.fill (0); feedbackPrev.fill (0); tubePrev.fill (0); clockPhase.fill (0); heldSample.fill (0);
    dcPrevIn = { 0.0f, 0.0f };
    dcPrevOut = { 0.0f, 0.0f };
    lfoPhase = 0.0f;
    shPhase = 0.0f;
    shValue = 0.0f;
    envFollower = 0.0f;
    smoothDelay = { 0.0f, 0.0f };
    fastChorusPhase = 0.0f;
    rng.setSeedRandomly();
}

void GlodAudioProcessor::releaseResources()
{
}

bool GlodAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto outSet = layouts.getMainOutputChannelSet();
    if (outSet != juce::AudioChannelSet::mono() && outSet != juce::AudioChannelSet::stereo())
        return false;

    const auto inSet = layouts.getMainInputChannelSet();
    return (inSet == juce::AudioChannelSet::mono() || inSet == juce::AudioChannelSet::stereo())
        && (layouts.getChannelSet (true, 1).isDisabled() || layouts.getChannelSet (true, 1) == juce::AudioChannelSet::mono());
}

void GlodAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numInputCh = getMainBusNumInputChannels();
    const auto cvBus = getBusBuffer (buffer, true, 1);
    const float* externalCV = cvBus.getNumChannels() > 0 ? cvBus.getReadPointer (0) : nullptr;
    const int numOutputCh = getMainBusNumOutputChannels();



    const float pTime     = apvts.getRawParameterValue ("delayTime")->load();
    const int effectMode  = static_cast<int> (apvts.getRawParameterValue ("effectMode")->load());
    const float pFb       = apvts.getRawParameterValue ("feedback")->load();
    const float pDrive    = apvts.getRawParameterValue ("overdrive")->load();
    const float pColour   = apvts.getRawParameterValue ("colour")->load();
    const float pInLevel  = apvts.getRawParameterValue ("inLevel")->load();
    const float pModFreq  = apvts.getRawParameterValue ("modFreq")->load();
    const float pCvLevel  = apvts.getRawParameterValue ("cvLevel")->load();
    const float pDryWet   = apvts.getRawParameterValue ("dryWet")->load();
    const float pOutput   = apvts.getRawParameterValue ("output")->load();
    const bool isLong     = apvts.getRawParameterValue ("range")->load() > 0.5f;
    const int cvMode      = static_cast<int> (apvts.getRawParameterValue ("cvSource")->load());
    const bool phaseInv   = apvts.getRawParameterValue ("phaseInvert")->load() > 0.5f;

    const float inGain = pInLevel < 0.01f ? 0.0f : std::pow (pInLevel, 1.35f) * 3.0f;
    const float modHz = 0.1f * std::pow (300.0f, pModFreq);
    const float colourHz = juce::jlimit (20.0f, static_cast<float> (currentSampleRate * 0.45),
                                         25.0f * std::pow (22000.0f / 25.0f, pColour));
    const float filterQ = 0.707f;

    colourFilterL.setCutoffFrequency (colourHz);
    colourFilterR.setCutoffFrequency (colourHz * 0.96f);
    colourFilterL.setResonance (filterQ);
    colourFilterR.setResonance (filterQ);

    // BBD range switch is meaningful in Delay and Ensemble modes:
    // 1024-stage character tops out around 20 ms, 4096-stage around 200 ms.
    // Flanger remains in the short-delay domain regardless of BBD range.
    const float baseMs = effectMode == 1
        ? (0.20f + std::pow (pTime, 1.45f) * 9.80f)
        : effectMode == 2
            ? (isLong ? (10.0f + std::pow (pTime, 1.45f) * 190.0f)
                      : (1.0f + std::pow (pTime, 1.35f) * 19.0f))
            : (isLong ? (1.0f + std::pow (pTime, 1.45f) * 199.0f)
                      : (0.15f + std::pow (pTime, 1.35f) * 19.85f));
    const float maxModMs = effectMode == 1 ? 2.8f : effectMode == 2 ? 18.0f : (isLong ? 3.2f : 1.15f);
    const float depthMs = pCvLevel * maxModMs;
    const float chipOffsetMs = effectMode == 1 ? 0.15f : effectMode == 2 ? 6.7f : (isLong ? 3.2f : 1.15f);

    const float dryGain = std::cos (pDryWet * juce::MathConstants<float>::halfPi);
    const float wetGain = std::sin (pDryWet * juce::MathConstants<float>::halfPi) * 1.1f;
    // Keep the feedback loop below unity; the asymmetric tube stage supplies
    // the nonlinear regeneration character without relying on runaway gain.
    const float fbGain = pFb * 1.35f;
    const float phaseSignR = (phaseInv && effectMode == 2) ? -1.0f : 1.0f;

    const float phaseInc = modHz / static_cast<float> (currentSampleRate);
    const float fastInc = (5.2f + modHz * 0.45f) / static_cast<float> (currentSampleRate);
    const float maxDelaySamples = static_cast<float> (currentSampleRate * 0.95);
    const float dcR = std::exp (-2.0f * juce::MathConstants<float>::pi * 12.0f / static_cast<float> (currentSampleRate));

    float* outL = buffer.getWritePointer (0);
    float* outR = numOutputCh > 1 ? buffer.getWritePointer (1) : outL;
    const float* inL = buffer.getReadPointer (0);
    const float* inR = numInputCh > 1 ? buffer.getReadPointer (1) : inL;

    float blockPeak = 0.0f;
    const float srHz = static_cast<float> (currentSampleRate);
    const float smoothing = 1.0f - std::exp (-1.0f / (0.008f * srHz));
    const float stages = isLong ? 4096.0f : 1024.0f;
    const float colourA = 1.0f - std::exp (-6.2831853f * colourHz / srHz);
    const float smoothA = 1.0f - std::exp (-1.0f / (0.015f * srHz));
    const std::array<float,9> targets { pTime,pFb,pDrive,pColour,pInLevel,pModFreq,pCvLevel,pDryWet,pOutput };
    if (! smoothingReady) { smoothed = targets; smoothingReady = true; }

    for (int i = 0; i < numSamples; ++i)
    {
        for (size_t k=0;k<smoothed.size();++k) smoothed[k] += smoothA * (targets[k]-smoothed[k]);
        lfoPhase += (0.1f * std::pow (300.0f, smoothed[5])) / srHz;
        if (lfoPhase >= 1.0f) lfoPhase -= 1.0f;
        fastChorusPhase += fastInc;
        if (fastChorusPhase >= 1.0f) fastChorusPhase -= 1.0f;
        shPhase += phaseInc;
        if (shPhase >= 1.0f)
        {
            shPhase -= 1.0f;
            shValue = rng.nextFloat() * 2.0f - 1.0f;
        }

        // Preserve the stereo input image. Mono sources are duplicated naturally
        // by the input-channel fallback above; never fold stereo to mono here.
        const float preL = std::tanh (inL[i] * inGain * 1.35f) / std::tanh (1.35f);
        const float preR = std::tanh (inR[i] * inGain * 1.35f) / std::tanh (1.35f);

        // Envelope follower uses the mean channel energy for stable modulation.
        const float absIn = 0.5f * (std::abs (preL) + std::abs (preR));
        envFollower = envFollower * 0.9992f + absIn * 0.0008f;

        float modL = 0.0f;
        float modR = 0.0f;
        const float angle = lfoPhase * juce::MathConstants<float>::twoPi;

        if (cvMode == 0) // Ensemble Dual-LFO
        {
            const float fast = std::sin (fastChorusPhase * juce::MathConstants<float>::twoPi) * 0.32f;
            modL = std::sin (angle) * 0.72f + fast;
            modR = std::sin (angle + 2.09f) * 0.72f - fast;
        }
        else if (cvMode == 1) // Internal LFO
        {
            modL = std::sin (angle);
            modR = std::sin (angle + 2.67f);
        }
        else if (cvMode == 2) // Analog Drift + Env
        {
            const float slow = std::sin (angle) * 0.5f + std::sin (angle * 2.71f + 1.1f) * 0.3f;
            modL = slow + envFollower * 0.45f;
            modR = -slow * 0.9f + envFollower * 0.2f;
        }
        else // Sample & Hold
        {
            modL = shValue;
            modR = -shValue * 0.85f;
        }

        if (externalCV != nullptr) modL = modR = juce::jlimit (-1.0f, 1.0f, externalCV[i]);
        const float delaySamplesL = juce::jlimit (
            4.0f, maxDelaySamples,
            (baseMs + modL * depthMs) * 0.001f * static_cast<float> (currentSampleRate));
        const float delaySamplesR = juce::jlimit (
            4.0f, maxDelaySamples,
            (baseMs + chipOffsetMs + modR * depthMs) * 0.001f * static_cast<float> (currentSampleRate));

        // Clock-dependent bandwidth and sample/hold approximate a BBD, not a circuit model.
        const auto bbdInput = [&](int ch, float input, float delaySamples)
        {
            const float clock = stages * srHz / juce::jmax (4.0f, delaySamples);
            const float cutoff = juce::jmin (srHz * 0.44f, clock * 0.22f);
            const float a = 1.0f - std::exp (-6.2831853f * cutoff / srHz);
            const float signal = input + std::tanh (feedbackState[ch] * smoothed[1] * 1.35f);
            bbdState[ch] += a * (signal - bbdState[ch]);
            antiAlias2[ch] += a * (bbdState[ch] - antiAlias2[ch]);
            const float increment = juce::jmin (1.0f, clock / srHz);
            clockPhase[ch] += increment;
            if (clockPhase[ch] >= 1.0f)
            {
                clockPhase[ch] -= 1.0f;
                const float fraction = 1.0f - clockPhase[ch] / increment;
                heldSample[ch] = clockPrevious[ch] + fraction * (antiAlias2[ch] - clockPrevious[ch]);
            }
            clockPrevious[ch] = antiAlias2[ch];
            reconstruction[ch] += a * (heldSample[ch] - reconstruction[ch]);
            return reconstruction[ch];
        };
        delayLineL.pushSample (0, bbdInput (0, preL, delaySamplesL));
        delayLineR.pushSample (0, bbdInput (1, preR, delaySamplesR));


        if (smoothDelay[0] == 0.0f) smoothDelay = { delaySamplesL, delaySamplesR };
        smoothDelay[0] += smoothing * (delaySamplesL - smoothDelay[0]);
        smoothDelay[1] += smoothing * (delaySamplesR - smoothDelay[1]);
        float rawL, rawR;
        if (effectMode == 2)
        {
            const float sr = static_cast<float> (currentSampleRate) * 0.001f;
            const auto tap = [maxDelaySamples] (float d) { return juce::jlimit (4.0f, maxDelaySamples, d); };
            rawL = 0.34f * delayLineL.popSample (0, tap (smoothDelay[0] + 7.0f * sr), false)
                 + 0.33f * delayLineL.popSample (0, tap (smoothDelay[0] + (13.0f + 2.0f * std::sin (angle + 2.0944f)) * sr), false)
                 + 0.33f * delayLineL.popSample (0, smoothDelay[0], true);
            rawR = 0.34f * delayLineR.popSample (0, tap (smoothDelay[1] + 9.0f * sr), false)
                 + 0.33f * delayLineR.popSample (0, tap (smoothDelay[1] + (17.0f + 2.0f * std::sin (angle + 4.1888f)) * sr), false)
                 + 0.33f * delayLineR.popSample (0, smoothDelay[1], true);
        }
        else
        {
            rawL = delayLineL.popSample (0, smoothDelay[0]);
            rawR = delayLineR.popSample (0, smoothDelay[1]);
        }

        // Asymmetric triode tube saturation in output + feedback loop
        const auto tube = [&](int ch, float x)
        {
            const float mid = 0.5f * (tubePrev[ch] + x);
            tubePrev[ch] = x;
            return (1.0f - smoothed[2]) * x + smoothed[2] * 0.5f * (triodeShape (mid, smoothed[2]) + triodeShape (x, smoothed[2]));
        };
        const float tubeL = tube (0, rawL);
        const float tubeR = tube (1, rawR);

        // DC blocker after asymmetric clipping
        const float dcL = tubeL - dcPrevIn[0] + dcR * dcPrevOut[0];
        dcPrevIn[0] = tubeL;
        dcPrevOut[0] = dcL;

        const float dcR_sig = tubeR - dcPrevIn[1] + dcR * dcPrevOut[1];
        dcPrevIn[1] = tubeR;
        dcPrevOut[1] = dcR_sig;

        // Lowpass COLOUR filter
        const float lowL = colourFilterL.processSample (0, dcL);
        const float filtL = pColour >= 0.99f ? dcL : lowL;
        const float lowR = colourFilterR.processSample (0, dcR_sig);
        const float filtR = pColour >= 0.99f ? dcR_sig : lowR;

        // Independent, gain-normalised tube stage in feedback. Above unity at
        // the end of the knob travel, bounded by soft saturation.
        const auto regenerate = [&](int ch, float x)
        {
            const float gain = 1.0f + smoothed[2] * 4.0f;
            const float bias = smoothed[2] * 0.15f;
            const float shaped = (std::tanh (gain * x + bias) - std::tanh (bias)) / gain;
            const float hp = shaped - feedbackPrev[ch] + dcR * feedbackDC[ch];
            feedbackPrev[ch] = shaped; feedbackDC[ch] = hp;
            return juce::jlimit (-1.0f, 1.0f, hp);
        };
        feedbackColour[0] += colourA * (rawL-feedbackColour[0]);
        feedbackColour[1] += colourA * (rawR-feedbackColour[1]);
        feedbackState[0] = regenerate (0, pColour >= 0.99f ? rawL : feedbackColour[0]);
        feedbackState[1] = regenerate (1, pColour >= 0.99f ? rawR : feedbackColour[1]);

        // Mix dry + wet (with right channel phase inversion for wide stereo chorus)
        const float dry = std::cos (smoothed[7] * juce::MathConstants<float>::halfPi);
        const float wet = std::sin (smoothed[7] * juce::MathConstants<float>::halfPi);
        const float mixL = (inL[i] * dry + filtL * wet) * smoothed[8];
        const float mixR = (inR[i] * dry + filtR * phaseSignR * wet) * smoothed[8];

        outL[i] = mixL;
        if (numOutputCh > 1)
            outR[i] = mixR;

        // 150 ms exponential averaging is independent of host buffer size.
        energyL += meterAlpha * (mixL * mixL - energyL);
        energyR += meterAlpha * (mixR * mixR - energyR);
        crossEnergy += meterAlpha * (mixL * mixR - crossEnergy);
        blockPeak = std::max (blockPeak, juce::jmax (std::abs (mixL), std::abs (mixR)));
    }

    const double norm = std::sqrt (energyL * energyR);
    const double total = energyL + energyR;
    const double correlation = norm > 1e-12 ? crossEnergy / norm : 0.0;
    const double sideFraction = total > 1e-12 ? 0.5 - crossEnergy / total : 0.0;
    uiCorrelation.store (static_cast<float> (juce::jlimit (-1.0, 1.0, correlation)), std::memory_order_relaxed);
    uiSideFraction.store (static_cast<float> (juce::jlimit (0.0, 1.0, sideFraction)), std::memory_order_relaxed);
    uiEnvLevel.store (blockPeak, std::memory_order_relaxed);
    uiLfoPhase.store (lfoPhase, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* GlodAudioProcessor::createEditor()
{
    return new GlodAudioProcessorEditor (*this);
}

void GlodAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void GlodAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GlodAudioProcessor();
}
