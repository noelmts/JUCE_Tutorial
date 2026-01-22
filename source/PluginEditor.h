#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "./PluginProcessor.h"

class IOInterfaceAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    IOInterfaceAudioProcessorEditor(IOInterfaceAudioProcessor&);
    ~IOInterfaceAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    [[maybe_unused]] IOInterfaceAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IOInterfaceAudioProcessorEditor)
};
