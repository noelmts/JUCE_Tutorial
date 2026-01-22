#include "PluginProcessor.h"
#include "./PluginEditor.h"

IOInterfaceAudioProcessor::IOInterfaceAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

IOInterfaceAudioProcessor::~IOInterfaceAudioProcessor()
{
}

const juce::String IOInterfaceAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool IOInterfaceAudioProcessor::acceptsMidi() const
{
    return false;
}

bool IOInterfaceAudioProcessor::producesMidi() const
{
    return false;
}

bool IOInterfaceAudioProcessor::isMidiEffect() const
{
    return false;
}

double IOInterfaceAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int IOInterfaceAudioProcessor::getNumPrograms()
{
    return 1;
}

int IOInterfaceAudioProcessor::getCurrentProgram()
{
    return 0;
}

void IOInterfaceAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String IOInterfaceAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void IOInterfaceAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void IOInterfaceAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
}

void IOInterfaceAudioProcessor::releaseResources()
{
}

bool IOInterfaceAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void IOInterfaceAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // This is a simple passthrough for now
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer(channel);
        juce::ignoreUnused(channelData);
    }
}

bool IOInterfaceAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* IOInterfaceAudioProcessor::createEditor()
{
    return new IOInterfaceAudioProcessorEditor(*this);
}

void IOInterfaceAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::ignoreUnused(destData);
}

void IOInterfaceAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::ignoreUnused(data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new IOInterfaceAudioProcessor();
}
