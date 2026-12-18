#include "Licens.h"
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

GlodAudioProcessor::GlodAudioProcessor()
    : AudioProcessor(
          BusesProperties()
              .withInput("Input", juce::AudioChannelSet::stereo(), true)
              .withInput("CV In", juce::AudioChannelSet::mono(), false)
              .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout()) {
  licens::kontrollera();
  ptr_delayTime = apvts.getRawParameterValue("delayTime");
  ptr_range = apvts.getRawParameterValue("range");
  ptr_feedback = apvts.getRawParameterValue("feedback");
  ptr_overdrive = apvts.getRawParameterValue("overdrive");
  ptr_colour = apvts.getRawParameterValue("colour");
  ptr_modFreq = apvts.getRawParameterValue("modFreq");
  ptr_cvLevel = apvts.getRawParameterValue("cvLevel");
  ptr_syncTime = apvts.getRawParameterValue("syncTime");
  ptr_imperfection = apvts.getRawParameterValue("imperfection");
  ptr_negative = apvts.getRawParameterValue("negative");
  ptr_resonance = apvts.getRawParameterValue("resonance");
  ptr_phaseInvert = apvts.getRawParameterValue("phaseInvert");
  ptr_width = apvts.getRawParameterValue("width");
  ptr_fast = apvts.getRawParameterValue("fast");
  ptr_offset1 = apvts.getRawParameterValue("offset1");
  ptr_offset2 = apvts.getRawParameterValue("offset2");
  ptr_offset3 = apvts.getRawParameterValue("offset3");
  ptr_offset4 = apvts.getRawParameterValue("offset4");
  ptr_offset5 = apvts.getRawParameterValue("offset5");
  ptr_offset6 = apvts.getRawParameterValue("offset6");
  ptr_bias = apvts.getRawParameterValue("bias");
  ptr_warmth = apvts.getRawParameterValue("warmth");
  ptr_tubeMix = apvts.getRawParameterValue("tubeMix");
  ptr_trim = apvts.getRawParameterValue("trim");
  ptr_cvSource = apvts.getRawParameterValue("cvSource");
  ptr_shape = apvts.getRawParameterValue("shape");
  ptr_sync = apvts.getRawParameterValue("sync");
  ptr_phase = apvts.getRawParameterValue("phase");
  ptr_stereo = apvts.getRawParameterValue("stereo");
  ptr_target = apvts.getRawParameterValue("target");
  ptr_amount = apvts.getRawParameterValue("amount");
  ptr_tubePath = apvts.getRawParameterValue("tubePath");
  ptr_filterPath = apvts.getRawParameterValue("filterPath");
  ptr_cross = apvts.getRawParameterValue("cross");
  ptr_inLevel = apvts.getRawParameterValue("inLevel");
  ptr_dryWet = apvts.getRawParameterValue("dryWet");
  ptr_output = apvts.getRawParameterValue("output");
  ptr_effectMode = apvts.getRawParameterValue("effectMode");
}

juce::AudioProcessorValueTreeState::ParameterLayout
GlodAudioProcessor::createParameterLayout() {
  std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"delayTime", 1}, "Delay Time", 0.0f, 1.0f, 0.42f));
  params.push_back(std::make_unique<juce::AudioParameterChoice>(
      juce::ParameterID{"effectMode", 1}, "Effect Mode",
      juce::StringArray{"BBD Delay", "Flanger", "Vintage Ensemble"}, 0));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"feedback", 1}, "Feedback", 0.0f, 1.0f, 0.32f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"overdrive", 1}, "Tube Drive", 0.0f, 1.0f, 0.34f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"colour", 1}, "Colour", 0.0f, 1.0f, 0.58f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"inLevel", 1}, "Input Level", 0.0f, 1.0f, 0.68f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"modFreq", 1}, "LFO Rate", 0.0f, 1.0f, 0.28f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"cvLevel", 1}, "Mod Depth", 0.0f, 1.0f, 0.62f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"dryWet", 1}, "Mix", 0.0f, 1.0f, 0.52f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"output", 1}, "Output", 0.0f, 1.0f, 0.78f));

  params.push_back(std::make_unique<juce::AudioParameterChoice>(
      juce::ParameterID{"range", 1}, "BBD Stage",
      juce::StringArray{"1024 (20 ms)", "4096 (200 ms)"}, 0));

  params.push_back(std::make_unique<juce::AudioParameterChoice>(
      juce::ParameterID{"cvSource", 1}, "CV Source",
      juce::StringArray{"Ensemble Dual-LFO", "Internal LFO", "Analog Drift",
                        "Sample & Hold"},
      0));

  params.push_back(std::make_unique<juce::AudioParameterBool>(
      juce::ParameterID{"phaseInvert", 1}, "Out-of-Phase Chorus", true));

  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"syncTime", 1}, "Delay sync",
      juce::NormalisableRange<float>(0.0f, 6.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"imperfection", 1}, "Clock noise",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.06f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"negative", 1}, "Negative FB",
      juce::NormalisableRange<float>(0.0f, 1.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"resonance", 1}, "Resonance",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.15f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"width", 1}, "Width",
      juce::NormalisableRange<float>(0.0f, 2.0f, 0.001f), 1.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"fast", 1}, "Fast Hz",
      juce::NormalisableRange<float>(0.1f, 15.0f, 0.001f), 5.2f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"offset1", 1}, "Tap 1",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
      0.14285714285714285f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"offset2", 1}, "Tap 2",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.2857142857142857f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"offset3", 1}, "Tap 3",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
      0.42857142857142855f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"offset4", 1}, "Tap 4",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.5714285714285714f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"offset5", 1}, "Tap 5",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.7142857142857143f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"offset6", 1}, "Tap 6",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.8571428571428571f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"bias", 1}, "Bias",
      juce::NormalisableRange<float>(-0.5f, 0.5f, 0.001f), 0.12f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"warmth", 1}, "Warmth",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"tubeMix", 1}, "Tube mix",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.68f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"trim", 1}, "Tube level",
      juce::NormalisableRange<float>(0.0f, 1.5f, 0.001f), 0.78f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"shape", 1}, "Waveform",
      juce::NormalisableRange<float>(0.0f, 5.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"sync", 1}, "LFO sync",
      juce::NormalisableRange<float>(0.0f, 7.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"phase", 1}, "Phase",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"stereo", 1}, "Stereo phase",
      juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.25f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"target", 1}, "Mod target",
      juce::NormalisableRange<float>(0.0f, 5.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"amount", 1}, "Amount",
      juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.25f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"tubePath", 1}, "Tube path",
      juce::NormalisableRange<float>(0.0f, 2.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"filterPath", 1}, "Filter path",
      juce::NormalisableRange<float>(0.0f, 2.0f, 1.0f), 0.0f));
  params.push_back(std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"cross", 1}, "Cross return",
      juce::NormalisableRange<float>(0.0f, 1.0f, 1.0f), 0.0f));
  return {params.begin(), params.end()};
}

void GlodAudioProcessor::prepareToPlay(double rate, int) {
  scope.prepare(rate);
  engine.prepare(float(rate));
}
void GlodAudioProcessor::releaseResources() {}

bool GlodAudioProcessor::isBusesLayoutSupported(
    const BusesLayout &layouts) const {
  const auto outSet = layouts.getMainOutputChannelSet();
  if (outSet != juce::AudioChannelSet::mono() &&
      outSet != juce::AudioChannelSet::stereo())
    return false;

  const auto inSet = layouts.getMainInputChannelSet();
  return (inSet == juce::AudioChannelSet::mono() ||
          inSet == juce::AudioChannelSet::stereo()) &&
         (layouts.getChannelSet(true, 1).isDisabled() ||
          layouts.getChannelSet(true, 1) == juce::AudioChannelSet::mono());
}

void GlodAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer,
                                      juce::MidiBuffer &) {
  juce::ScopedNoDenormals noDenormals;
  // Utan nyckel: ljudet går rakt igenom (som de andra effekterna)
  if (!licens::upplast().load(std::memory_order_relaxed))
    return;

  auto p = readControls();
  auto side = getBusBuffer(buffer, true, 1);
  bool external = side.getNumChannels() > 0;
  cvActive = external;
  float bpm = 120;
  if (auto *ph = getPlayHead())
    if (auto pos = ph->getPosition())
      if (auto tempo = pos->getBpm())
        bpm = juce::jlimit(1.f, 999.f, float(*tempo));
  auto main = getBusBuffer(buffer, false, 0);
  float levels[4]{};
  auto input = getBusBuffer(buffer, true, 0);
  for (int i = 0; i < buffer.getNumSamples(); ++i) {
    levels[0]=std::max(levels[0],std::max(std::abs(input.getSample(0,i)),std::abs(input.getSample(input.getNumChannels()-1,i))));
    if(external) levels[1]=std::max(levels[1],std::abs(side.getSample(0,i)));
    auto pair = engine.run(
        input.getSample(0, i), input.getSample(input.getNumChannels() - 1, i),
        p, bpm, external, external ? side.getSample(0, i) : 0.f);
    if (main.getNumChannels() == 1)
      main.setSample(0, i, (pair[0] + pair[1]) * .5f);
    else {
      main.setSample(0, i, pair[0]);
      main.setSample(1, i, pair[1]);
    }
    for(int ch=0;ch<main.getNumChannels();++ch)
      levels[2+ch]=std::max(levels[2+ch],std::abs(main.getSample(ch,i)));
    scope.audio.push(main.getSample(0,i));
    scope.control.push(engine.monitorMod);
  }
  const float fade=std::exp(-12.f*buffer.getNumSamples()/engine.sr);
  for(int j=0;j<4;++j)portLevel[j]=std::max(levels[j],fade*portLevel[j].load());
  float heat=0;
  for(const auto& chip:engine.chips){
    if(p.tubePath!=2)heat+=chip.output.energy;
    if(p.tubePath!=1)heat+=chip.feedback.energy;
  }
  valveHeat=std::tanh(heat*p.tubeMix*(1+4*p.overdrive));
  sourceMonitor=engine.monitorMod;
  engine.meters();
  ms = engine.base;
  uiEnvLevel = engine.peak;
  uiCorrelation = engine.correlation;
  uiSideFraction = engine.side;
  uiLfoPhase = engine.phase;
}
juce::AudioProcessorEditor *GlodAudioProcessor::createEditor() {
  return new GlodAudioProcessorEditor(*this);
}

void GlodAudioProcessor::getStateInformation(juce::MemoryBlock &destData) {
  auto state = apvts.copyState();
  std::unique_ptr<juce::XmlElement> xml(state.createXml());
  copyXmlToBinary(*xml, destData);
}

void GlodAudioProcessor::setStateInformation(const void *data,
                                             int sizeInBytes) {
  std::unique_ptr<juce::XmlElement> xmlState(
      getXmlFromBinary(data, sizeInBytes));
  if (xmlState && xmlState->hasTagName(apvts.state.getType()))
    apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter() {
  return new GlodAudioProcessor();
}

Controls GlodAudioProcessor::readControls() const {
  Controls v;
  v.delayTime = ptr_delayTime->load(std::memory_order_relaxed);
  v.range = ptr_range->load(std::memory_order_relaxed);
  v.feedback = ptr_feedback->load(std::memory_order_relaxed);
  v.overdrive = ptr_overdrive->load(std::memory_order_relaxed);
  v.colour = ptr_colour->load(std::memory_order_relaxed);
  v.modFreq = ptr_modFreq->load(std::memory_order_relaxed);
  v.cvLevel = ptr_cvLevel->load(std::memory_order_relaxed);
  v.syncTime = ptr_syncTime->load(std::memory_order_relaxed);
  v.imperfection = ptr_imperfection->load(std::memory_order_relaxed);
  v.negative = ptr_negative->load(std::memory_order_relaxed);
  v.resonance = ptr_resonance->load(std::memory_order_relaxed);
  v.phaseInvert = ptr_phaseInvert->load(std::memory_order_relaxed);
  v.width = ptr_width->load(std::memory_order_relaxed);
  v.fast = ptr_fast->load(std::memory_order_relaxed);
  v.offset1 = ptr_offset1->load(std::memory_order_relaxed);
  v.offset2 = ptr_offset2->load(std::memory_order_relaxed);
  v.offset3 = ptr_offset3->load(std::memory_order_relaxed);
  v.offset4 = ptr_offset4->load(std::memory_order_relaxed);
  v.offset5 = ptr_offset5->load(std::memory_order_relaxed);
  v.offset6 = ptr_offset6->load(std::memory_order_relaxed);
  v.bias = ptr_bias->load(std::memory_order_relaxed);
  v.warmth = ptr_warmth->load(std::memory_order_relaxed);
  v.tubeMix = ptr_tubeMix->load(std::memory_order_relaxed);
  v.trim = ptr_trim->load(std::memory_order_relaxed);
  v.cvSource = ptr_cvSource->load(std::memory_order_relaxed);
  v.shape = ptr_shape->load(std::memory_order_relaxed);
  v.sync = ptr_sync->load(std::memory_order_relaxed);
  v.phase = ptr_phase->load(std::memory_order_relaxed);
  v.stereo = ptr_stereo->load(std::memory_order_relaxed);
  v.target = ptr_target->load(std::memory_order_relaxed);
  v.amount = ptr_amount->load(std::memory_order_relaxed);
  v.tubePath = ptr_tubePath->load(std::memory_order_relaxed);
  v.filterPath = ptr_filterPath->load(std::memory_order_relaxed);
  v.cross = ptr_cross->load(std::memory_order_relaxed);
  v.inLevel = ptr_inLevel->load(std::memory_order_relaxed);
  v.dryWet = ptr_dryWet->load(std::memory_order_relaxed);
  v.output = ptr_output->load(std::memory_order_relaxed);
  v.effectMode = ptr_effectMode->load(std::memory_order_relaxed);
  return v;
}
