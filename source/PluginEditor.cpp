#include "PluginProcessor.h"
#include "PluginEditor.h"

IOInterfaceAudioProcessorEditor::IOInterfaceAudioProcessorEditor(IOInterfaceAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Gain slider
    gainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible (gainSlider);

    gainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "gain", gainSlider);

    // Mute button
    muteButton.setButtonText ("Mute");
    addAndMakeVisible (muteButton);

    muteAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.apvts, "mute", muteButton);
    
    setSize(200, 200);
}

IOInterfaceAudioProcessorEditor::~IOInterfaceAudioProcessorEditor() {}

void IOInterfaceAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.setColour(juce::Colours::white);
    g.setFont(15.0f);
    g.drawFittedText("IOInterface Plugin", getLocalBounds(), juce::Justification::centredBottom, 1);
}

void IOInterfaceAudioProcessorEditor::resized()
{
    // Buttons or subcomponents
    auto bounds = getLocalBounds().reduced (30);

    gainSlider.setBounds (bounds.removeFromTop (180));
    muteButton.setBounds (bounds);
}
