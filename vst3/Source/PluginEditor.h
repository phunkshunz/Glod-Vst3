#pragma once

#include "PluginProcessor.h"

class GlodLookAndFeel : public juce::LookAndFeel_V4
{
public:
    GlodLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override;
};

class GlodAudioProcessorEditor : public juce::AudioProcessorEditor,
                                 private juce::Timer
{
public:
    explicit GlodAudioProcessorEditor (GlodAudioProcessor&);
    ~GlodAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void setupKnob (juce::Slider& slider, juce::Label& label, const juce::String& name);

    GlodAudioProcessor& audioProcessor;
    GlodLookAndFeel lnf;

    juce::Slider delayTimeSlider, feedbackSlider, driveSlider, colourSlider;
    juce::Slider inLevelSlider, modFreqSlider, cvLevelSlider, mixSlider, outputSlider;

    juce::Label delayTimeLabel, feedbackLabel, driveLabel, colourLabel;
    juce::Label inLevelLabel, modFreqLabel, cvLevelLabel, mixLabel, outputLabel;

    juce::ComboBox modeBox, rangeBox, cvSourceBox;
    std::array<juce::TextButton, 6> tabs;
    int page = 0;
    juce::ToggleButton phaseInvertButton { "Motfas / Phase Inv." };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> delayTimeAtt, feedbackAtt, driveAtt, colourAtt;
    std::unique_ptr<SliderAttachment> inLevelAtt, modFreqAtt, cvLevelAtt, mixAtt, outputAtt;
    std::unique_ptr<ComboAttachment>  modeAtt, rangeAtt, cvSourceAtt;
    std::unique_ptr<ButtonAttachment> phaseInvertAtt;

    float displayedEnv { 0.0f };
    float displayedLfo { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GlodAudioProcessorEditor)
};
