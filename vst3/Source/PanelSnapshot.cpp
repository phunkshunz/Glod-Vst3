#include "PluginProcessor.h"
#include "Licens.h"
#include <iostream>
#include <cstdlib>

int main() {
  setenv("GLOD_SKARMDUMP", "1", 1);
  juce::ScopedJuceInitialiser_GUI gui;
  auto processor = std::make_unique<GlodAudioProcessor>();
  licens::upplast().store(true);   // bara för bilden
  processor->setRateAndBufferSizeDetails(48000, 512);
  processor->prepareToPlay(48000, 512);
  std::unique_ptr<juce::AudioProcessorEditor> editor(processor->createEditor());
  if (!editor)
    return 1;
  auto *panel = editor->getChildComponent(0);
  for (auto *c : editor->getChildren())
    if (c->getNumChildComponents() > 10)
      panel = c;
  if (!panel || panel->getWidth() != 1290 || panel->getHeight() != 780)
    return 2;
  for (auto page : {"DELAY", "FLANGER", "ENSEMBLE"}) {
    bool found = false;
    for (auto *c : panel->getChildren())
      if (auto *b = dynamic_cast<juce::TextButton *>(c))
        if (b->getButtonText() == page && b->onClick) {
          b->onClick();
          found = true;
          break;
        }
    if (!found)
      return 3;
    // Only the test executable supplies input. Curves use the production DSP.
    juce::AudioBuffer<float> audio(
        std::max(processor->getTotalNumInputChannels(),
                 processor->getTotalNumOutputChannels()),
        512);
    juce::MidiBuffer midi;
    for (int block = 0; block < 192; ++block) {
      audio.clear();
      midi.clear();
      for (int i = 0; i < 512; ++i) {
        double t = (block * 512 + i) / 48000.;
        float v =
            float(.35 * std::sin(691.15 * t) + .18 * std::sin(1382.3 * t));
        audio.setSample(0, i, v);
        audio.setSample(1, i, v);
      }
      processor->processBlock(audio, midi);
    }
    auto &history = processor->scope;
    if (!history.audio.head.load() || !history.control.head.load())
      return 7;
    int knobs = 0;
    for (auto *c : panel->getChildren())
      if (c->isVisible()) {
        if (c->getBounds().isEmpty() ||
            !panel->getLocalBounds().contains(c->getBounds())) {
          std::cerr << page << " invalid bounds " << c->getBounds().toString()
                    << "\n";
          return 4;
        }
        if (dynamic_cast<juce::Slider *>(c))
          ++knobs;
      }
    std::cout << page << " " << knobs << " knobs\n";
    auto file = juce::File::getCurrentWorkingDirectory().getChildFile(
        juce::String("Glod-") + page + ".png");
    juce::FileOutputStream stream(file);
    auto image = panel->createComponentSnapshot(panel->getLocalBounds());
    if (!stream.openedOk() ||
        !juce::PNGImageFormat().writeImageToStream(image, stream))
      return 5;
    for (int width : {645, 1935, 1290}) {
      editor->setSize(width, width * 780 / 1290);
      if (panel->getBoundsInParent().getWidth() != width)
        return 6;
    }
  }
  editor.reset();
  processor->releaseResources();
}
