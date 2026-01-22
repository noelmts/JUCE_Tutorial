#include "PluginEditor.h"

IOInterfaceAudioProcessorEditor::IOInterfaceAudioProcessorEditor(IOInterfaceAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(400, 300);
}

IOInterfaceAudioProcessorEditor::~IOInterfaceAudioProcessorEditor()
{
}

void IOInterfaceAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    g.setColour(juce::Colours::white);
    g.setFont(15.0f);
    g.drawFittedText("IOInterface Plugin", getLocalBounds(), juce::Justification::centred, 1);
}

void IOInterfaceAudioProcessorEditor::resized()
{
}
