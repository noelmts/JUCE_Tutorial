#include "PluginProcessor.h"
#include "PluginEditor.h"

IOInterfaceAudioProcessorEditor::IOInterfaceAudioProcessorEditor(IOInterfaceAudioProcessor& p)
    : audioProcessor(p)
{
    // Input channel selector
    inputLabel.setText("Input Channel:", juce::dontSendNotification);
    inputLabel.setFont(juce::FontOptions().withHeight(14.0f));
    addAndMakeVisible(inputLabel);

    inputChannelSelector.addItem("Channel 1", 1);
    inputChannelSelector.addItem("Channel 2", 2);
    inputChannelSelector.addItem("Channel 3", 3);
    inputChannelSelector.addItem("Channel 4", 4);
    inputChannelSelector.onChange = [this] 
    { 
        audioProcessor.activeInputChannel = inputChannelSelector.getSelectedId() - 1;
    };
    inputChannelSelector.setSelectedId(1, juce::sendNotification);
    addAndMakeVisible(inputChannelSelector);

    // Output channel selector
    outputLabel.setText("Output Channel:", juce::dontSendNotification);
    outputLabel.setFont(juce::FontOptions().withHeight(14.0f));
    addAndMakeVisible(outputLabel);

    outputChannelSelector.addItem("Channel 1", 1);
    outputChannelSelector.addItem("Channel 2", 2);
    outputChannelSelector.addItem("Channel 3", 3);
    outputChannelSelector.addItem("Channel 4", 4);
    outputChannelSelector.onChange = [this] 
    { 
        audioProcessor.activeOutputChannel = outputChannelSelector.getSelectedId() - 1;
    };
    outputChannelSelector.setSelectedId(1, juce::sendNotification);
    addAndMakeVisible(outputChannelSelector);

    // Gain slider
    gainLabel.setText("Gain:", juce::dontSendNotification);
    gainLabel.setFont(juce::FontOptions().withHeight(14.0f));
    addAndMakeVisible(gainLabel);

    gainSlider.setSliderStyle(juce::Slider::LinearBarVertical);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    gainSlider.setRange(0.0f, 2.0f, 0.01f);
    gainSlider.setPopupDisplayEnabled(true, false, this);
    gainSlider.setTextValueSuffix(" Gain");
    gainSlider.setValue(1.0f);
    gainSlider.onValueChange = [this] { audioProcessor.gain = (float)gainSlider.getValue(); };
    addAndMakeVisible(gainSlider);

    // Mute button
    muteButton.setButtonText("Mute");
    muteButton.onClick = [this] { audioProcessor.muted = muteButton.getToggleState(); };
    addAndMakeVisible(muteButton);
    
    setSize(500, 300);
}

IOInterfaceAudioProcessorEditor::~IOInterfaceAudioProcessorEditor() {}

void IOInterfaceAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions().withHeight(18.0f));
    g.drawFittedText("Audio I/O Router", 0, 0, getWidth(), 40, juce::Justification::centred, 1);
}

void IOInterfaceAudioProcessorEditor::resized()
{
    int margin = 20;
    int fieldHeight = 30;
    int labelWidth = 120;
    int componentWidth = 150;
    int yPos = 50;

    inputLabel.setBounds(margin, yPos, labelWidth, fieldHeight);
    inputChannelSelector.setBounds(margin + labelWidth, yPos, componentWidth, fieldHeight);
    yPos += 50;

    outputLabel.setBounds(margin, yPos, labelWidth, fieldHeight);
    outputChannelSelector.setBounds(margin + labelWidth, yPos, componentWidth, fieldHeight);
    yPos += 50;

    gainLabel.setBounds(margin, yPos, labelWidth, fieldHeight);
    gainSlider.setBounds(margin + labelWidth, yPos, componentWidth, fieldHeight);
    yPos += 50;

    muteButton.setBounds(margin + labelWidth, yPos, componentWidth, fieldHeight);
}
