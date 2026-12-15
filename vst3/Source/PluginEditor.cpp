#include "PluginEditor.h"

GlodLookAndFeel::GlodLookAndFeel()
{
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1c1a17));
    setColour (juce::ComboBox::textColourId, juce::Colour (0xffedeae4));
    setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff5c5346));
    setColour (juce::ToggleButton::textColourId, juce::Colour (0xff1c1a17));
    setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffb45309));
}

void GlodLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                        juce::Slider&)
{
    const float radius = juce::jmin (width, height) * 0.40f;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Outer precision scale dots
    for (int i = 0; i < 11; ++i)
    {
        const float frac = i / 10.0f;
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle);
        const float dotR = radius * 1.24f;
        const float dx = cx + std::sin (a) * dotR;
        const float dy = cy - std::cos (a) * dotR;
        g.setColour (frac <= sliderPos + 0.03f ? juce::Colour (0xff9a4508) : juce::Colour (0x551c1916));
        g.fillEllipse (dx - 1.8f, dy - 1.8f, 3.6f, 3.6f);
    }

    // Shadow
    g.setColour (juce::Colour (0x55000000));
    g.fillEllipse (cx - radius, cy - radius + 4.0f, radius * 2.0f, radius * 2.0f);

    // Machined dark cylindrical body
    juce::ColourGradient grad (juce::Colour (0xff3c3a36), cx - radius * 0.4f, cy - radius * 0.4f,
                               juce::Colour (0xff161513), cx + radius * 0.6f, cy + radius * 0.6f, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    // Chamfered brass trim ring
    g.setColour (juce::Colour (0x99d4a65a));
    g.drawEllipse (cx - radius * 0.78f, cy - radius * 0.78f, radius * 1.56f, radius * 1.56f, 1.1f);

    // Copper pointer groove
    juce::Path p;
    p.addRoundedRectangle (-1.8f, -radius * 0.90f, 3.6f, radius * 0.56f, 1.2f);
    p.applyTransform (juce::AffineTransform::rotation (angle).translated (cx, cy));
    g.setColour (juce::Colour (0xffd97706));
    g.fillPath (p);
}

GlodAudioProcessorEditor::GlodAudioProcessorEditor (GlodAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);

    setupKnob (delayTimeSlider, delayTimeLabel, "TID / TIME");
    setupKnob (feedbackSlider,  feedbackLabel,  "FEEDBACK");
    setupKnob (driveSlider,     driveLabel,     "DRIVE");
    setupKnob (colourSlider,    colourLabel,    "COLOUR");

    setupKnob (inLevelSlider,   inLevelLabel,   "INPUT");
    setupKnob (modFreqSlider,   modFreqLabel,   "LFO RATE");
    setupKnob (cvLevelSlider,   cvLevelLabel,   "MOD DEPTH");
    setupKnob (mixSlider,       mixLabel,       "MIX");
    setupKnob (outputSlider,    outputLabel,    "OUT");

    modeBox.addItem ("BBD DELAY", 1);
    modeBox.addItem ("FLANGER", 2);
    modeBox.addItem ("VINTAGE ENSEMBLE", 3);
    addAndMakeVisible (modeBox);

    rangeBox.addItem ("1024 (20 ms)", 1);
    rangeBox.addItem ("4096 (200 ms)", 2);
    addAndMakeVisible (rangeBox);

    cvSourceBox.addItem ("Ensemble Dual-LFO", 1);
    cvSourceBox.addItem ("Internal LFO", 2);
    cvSourceBox.addItem ("Analog Drift", 3);
    cvSourceBox.addItem ("Sample & Hold", 4);
    addAndMakeVisible (cvSourceBox);

    addAndMakeVisible (phaseInvertButton);

    auto& apvts = audioProcessor.apvts;
    delayTimeAtt   = std::make_unique<SliderAttachment> (apvts, "delayTime", delayTimeSlider);
    feedbackAtt    = std::make_unique<SliderAttachment> (apvts, "feedback", feedbackSlider);
    driveAtt       = std::make_unique<SliderAttachment> (apvts, "overdrive", driveSlider);
    colourAtt      = std::make_unique<SliderAttachment> (apvts, "colour", colourSlider);
    inLevelAtt     = std::make_unique<SliderAttachment> (apvts, "inLevel", inLevelSlider);
    modFreqAtt     = std::make_unique<SliderAttachment> (apvts, "modFreq", modFreqSlider);
    cvLevelAtt     = std::make_unique<SliderAttachment> (apvts, "cvLevel", cvLevelSlider);
    mixAtt         = std::make_unique<SliderAttachment> (apvts, "dryWet", mixSlider);
    outputAtt      = std::make_unique<SliderAttachment> (apvts, "output", outputSlider);
    modeAtt        = std::make_unique<ComboAttachment>  (apvts, "effectMode", modeBox);
    rangeAtt       = std::make_unique<ComboAttachment>  (apvts, "range", rangeBox);
    cvSourceAtt    = std::make_unique<ComboAttachment>  (apvts, "cvSource", cvSourceBox);
    phaseInvertAtt = std::make_unique<ButtonAttachment> (apvts, "phaseInvert", phaseInvertButton);

    const char* names[] = { "DELAY", "FLANGER", "ENSEMBLE", "TUBE", "MODULATION", "SCOPE" };
    for (int i = 0; i < 6; ++i)
    {
        tabs[i].setButtonText (names[i]);
        tabs[i].onClick = [this, i] { page = i; if (i < 3) modeBox.setSelectedId (i + 1, juce::sendNotificationSync); resized(); repaint(); };
        addAndMakeVisible (tabs[i]);
    }
    page = juce::jlimit (0, 2, modeBox.getSelectedId() - 1);
    setSize (900, 520);
    startTimerHz (30);
}

GlodAudioProcessorEditor::~GlodAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void GlodAudioProcessorEditor::setupKnob (juce::Slider& slider, juce::Label& label, const juce::String& name)
{
    slider.setSliderStyle (juce::Slider::RotaryVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
    addAndMakeVisible (slider);

    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    label.setColour (juce::Label::textColourId, juce::Colour (0xff1c1a17));
    addAndMakeVisible (label);
}

void GlodAudioProcessorEditor::timerCallback()
{
    displayedEnv = displayedEnv * 0.72f + audioProcessor.uiEnvLevel.load (std::memory_order_relaxed) * 0.28f;
    displayedLfo = audioProcessor.uiLfoPhase.load (std::memory_order_relaxed);
    repaint();
}

void GlodAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Warm bead-blasted pewter main faceplate
    juce::ColourGradient panelGrad (juce::Colour (0xffdfdacf), 0.0f, 0.0f,
                                    juce::Colour (0xffbfb8aa), 0.0f, static_cast<float> (getHeight()), false);
    g.setGradientFill (panelGrad);
    g.fillAll();

    // Left & right walnut wood side cheeks
    g.setColour (juce::Colour (0xff3c2616));
    g.fillRect (0, 0, 18, getHeight());
    g.fillRect (getWidth() - 18, 0, 18, getHeight());
    g.setColour (juce::Colour (0x33ffffff));
    g.drawVerticalLine (18, 0.0f, static_cast<float> (getHeight()));
    g.drawVerticalLine (getWidth() - 18, 0.0f, static_cast<float> (getHeight()));

    // Header title
    g.setColour (juce::Colour (0xff181614));
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText (juce::String::fromUTF8 ("GLÖD"), 34, 16, 120, 28, juce::Justification::left);

    g.setColour (juce::Colour (0xff5e564a));
    g.setFont (juce::FontOptions (10.5f, juce::Font::plain));
    g.drawText (juce::String::fromUTF8 ("TUBE BBD · FLANGER · STEREO CHORUS · VST3"), 34, 40, 320, 16, juce::Justification::left);

    // Horizontal brass-framed glass vacuum tube chamber
    auto tubeArea = juce::Rectangle<float> (34.0f, 66.0f, static_cast<float> (getWidth() - 68), 72.0f);
    g.setColour (juce::Colour (0xff100e0c));
    g.fillRoundedRectangle (tubeArea, 6.0f);

    const float driveVal = audioProcessor.apvts.getRawParameterValue ("overdrive")->load();
    const float glowAmt = juce::jlimit (0.15f, 1.0f, 0.32f + driveVal * 0.45f + displayedEnv * 0.4f);

    juce::ColourGradient ember (juce::Colour (0xffff9a2e).withAlpha (glowAmt * 0.65f),
                                tubeArea.getCentreX(), tubeArea.getCentreY(),
                                juce::Colours::transparentBlack,
                                tubeArea.getX() + 60.0f, tubeArea.getCentreY(), true);
    g.setGradientFill (ember);
    g.fillRoundedRectangle (tubeArea, 6.0f);

    // Tube glass & filament silhouette
    auto glass = tubeArea.reduced (110.0f, 14.0f);
    g.setColour (juce::Colour (0x33ffffff));
    g.drawRoundedRectangle (glass, 20.0f, 1.2f);
    g.setColour (juce::Colour (0xffffb84d).withAlpha (glowAmt));
    g.drawLine (glass.getX() + 60.0f, glass.getCentreY(), glass.getRight() - 60.0f, glass.getCentreY(), 3.2f);

    // Protective brass frame & grille bars
    g.setColour (juce::Colour (0xaa9c7c48));
    g.drawRoundedRectangle (tubeArea, 6.0f, 1.8f);
    g.setColour (juce::Colour (0x55b8945e));
    g.drawHorizontalLine (static_cast<int> (tubeArea.getY() + 20), tubeArea.getX(), tubeArea.getRight());
    g.drawHorizontalLine (static_cast<int> (tubeArea.getBottom() - 20), tubeArea.getX(), tubeArea.getRight());

    // Pulsing LFO indicator lamp in tube corner
    const float pulse = 0.25f + (std::sin (displayedLfo * juce::MathConstants<float>::twoPi) * 0.5f + 0.5f) * 0.75f;
    g.setColour (juce::Colour (0xfff59e0b).withAlpha (pulse));
    g.fillEllipse (tubeArea.getRight() - 22.0f, tubeArea.getBottom() - 16.0f, 8.0f, 8.0f);

    if (page == 5)
    {
        const auto corr = audioProcessor.uiCorrelation.load (std::memory_order_relaxed);
        const auto side = audioProcessor.uiSideFraction.load (std::memory_order_relaxed);
        const int left = (getWidth() - 560) / 2;
        g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
        auto meter = [&] (int y, const juce::String& label, float value, bool bipolar)
        {
            g.setColour (juce::Colour (0xff29251f));
            g.drawText (label, left, y, 195, 24, juce::Justification::centredLeft);
            const int x = left + 200;
            g.fillRect (x, y, 360, 24);
            const int origin = bipolar ? 180 : 0;
            const int end = origin + juce::roundToInt (value * (360 - origin));
            g.setColour (juce::Colour (value < 0 ? 0xffe45a41 : 0xffed9826));
            g.fillRect (x + std::min (origin, end), y, std::abs (end - origin), 24);
            if (bipolar) { g.setColour (juce::Colours::white); g.fillRect (x + origin, y, 1, 24); }
        };
        meter (220, "OUTPUT PEAK", juce::jlimit (0.0f, 1.0f, displayedEnv), false);
        meter (270, "CORRELATION   " + juce::String (corr, 2), corr, true);
        meter (320, "SIDE ENERGY   " + juce::String (side * 100.0f, 1) + "%", side, false);
    }
    if (page == 4) { g.setColour (juce::Colour (0xff29251f)); g.drawText ("CV IN: enable the sidechain in your host to replace the internal LFO",34,420,getWidth()-68,24,juce::Justification::centred); }
    if (page < 3) {
        const char* descriptions[] = { "BBD CLOCK / SHORT & LONG / REGENERATIVE ECHO", "SHORT MODULATED BBD / COMB FILTER / REGENERATION", "STEREO ENSEMBLE / SIX TAPS / PHASE MATRIX" };
        g.setColour (juce::Colour (0xff5e564a)); g.setFont (juce::FontOptions (12.0f,juce::Font::bold));
        g.drawText (descriptions[page],34,183,getWidth()-68,22,juce::Justification::centredLeft);
    }
    // Subtle divider lines
    g.setColour (juce::Colour (0x241c1a17));
    g.drawHorizontalLine (154, 34.0f, static_cast<float> (getWidth() - 34));
    g.drawHorizontalLine (376, 34.0f, static_cast<float> (getWidth() - 34));
}

void GlodAudioProcessorEditor::resized()
{
    for (int i = 0; i < 6; ++i) {
        tabs[i].setBounds (34 + i * 139, 150, 130, 30);
        tabs[i].setColour (juce::TextButton::buttonColourId, juce::Colour (i == page ? 0xffa45a22 : 0xff29251f));
    }
    std::array<juce::Slider*,9> s { &delayTimeSlider,&feedbackSlider,&driveSlider,&colourSlider,&inLevelSlider,&modFreqSlider,&cvLevelSlider,&mixSlider,&outputSlider };
    std::array<juce::Label*,9> l { &delayTimeLabel,&feedbackLabel,&driveLabel,&colourLabel,&inLevelLabel,&modFreqLabel,&cvLevelLabel,&mixLabel,&outputLabel };
    const int masks[] = { 511, 511, 511, 412, 227, 0 };
    int n = 0;
    for (int i = 0; i < 9; ++i) {
        bool show = (masks[page] & (1 << i)) != 0;
        s[i]->setVisible (show); l[i]->setVisible (show);
        if (show) { int x = 34 + (n % 6) * 138, y = 208 + (n / 6) * 120;
            l[i]->setBounds (x,y,128,20); s[i]->setBounds (x,y+20,128,100); ++n; }
    }
    modeBox.setBounds (getWidth()-220,22,186,26);
    rangeBox.setBounds (34,465,190,28);
    cvSourceBox.setBounds (240,465,220,28);
    phaseInvertButton.setBounds (480,465,220,28);
    rangeBox.setVisible (page == 0 || page == 1 || page == 2);
    cvSourceBox.setVisible (page == 0 || page == 1 || page == 2 || page == 4);
    phaseInvertButton.setVisible (page == 2);
}
