#pragma once

#include <JuceHeader.h>
#include "./PluginProcessor.h"

class IOInterfaceAudioProcessorEditor : public juce::Component
{
public:
    IOInterfaceAudioProcessorEditor(IOInterfaceAudioProcessor&);
    ~IOInterfaceAudioProcessorEditor() override;

//===================================================================
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    IOInterfaceAudioProcessor& audioProcessor;

    juce::Slider gainSlider;
    juce::ToggleButton muteButton;
    juce::ComboBox inputChannelSelector;
    juce::ComboBox outputChannelSelector;
    juce::Label inputLabel;
    juce::Label outputLabel;
    juce::Label gainLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IOInterfaceAudioProcessorEditor)
};
