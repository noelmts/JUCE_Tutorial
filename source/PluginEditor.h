#pragma once

#include <JuceHeader.h>
#include "./PluginProcessor.h"

class IOInterfaceAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    IOInterfaceAudioProcessorEditor(IOInterfaceAudioProcessor&);
    ~IOInterfaceAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    IOInterfaceAudioProcessor& audioProcessor;

    juce::Slider gainSlider;
    juce::ToggleButton muteButton;

    // Attachments keep slider/button in sync with APVTS
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>   muteAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IOInterfaceAudioProcessorEditor)
};
