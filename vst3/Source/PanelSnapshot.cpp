#include "PluginProcessor.h"
#include <iostream>

int main() {
  juce::ScopedJuceInitialiser_GUI gui;
  auto processor = std::make_unique<GlodAudioProcessor>();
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
