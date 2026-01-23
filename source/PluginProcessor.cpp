#include "PluginProcessor.h"
#include "./PluginEditor.h"

IOInterfaceAudioProcessor::IOInterfaceAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)), 
        apvts(*this, nullptr, "PARAMS", createParameterLayout())
{
    // Get raw pointers to the parameters so we can read them quickly in processBlock
    gainParam = apvts.getRawParameterValue("gain");
    muteParam = apvts.getRawParameterValue("mute");
}

//==============================================================================

IOInterfaceAudioProcessor::~IOInterfaceAudioProcessor() {}

void IOInterfaceAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    
    juce::ignoreUnused(sampleRate, samplesPerBlock);
}
void IOInterfaceAudioProcessor::releaseResources() {}

void IOInterfaceAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{

    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    auto numSamples = buffer.getNumSamples();

    // Clear any extra output channels (very important for mono → stereo plugins, etc.)
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    // Get current parameter values (fast & sample-accurate)
    const bool  isMuted = *muteParam > 0.5f;
    const float gain    = *gainParam;

    if (isMuted)
    {
        buffer.clear();     // mute = output silence
        return;
    }

    // Apply gain to all input channels
    if (gain != 1.0f)
    {
        for (int channel = 0; channel < totalNumInputChannels; ++channel)
        {
            auto* channelData = buffer.getWritePointer (channel);

            // Simple gain multiplication (you can replace this with your real processing)
            juce::FloatVectorOperations::multiply (channelData, gain, numSamples);

            // ────────────────────────────────────────────────────────────────
            // →→→ This is where you add YOUR processing code ←←←
            // Examples:
            //   - Filtering: myFilter.processSamples(channelData, numSamples);
            //   - Waveshaping: for(int i = 0; i < numSamples; ++i) channelData[i] = std::tanh(channelData[i] * 5.0f);
            //   - Delay, reverb, pitch shift, etc.
            // ────────────────────────────────────────────────────────────────
        }
    }
    // else: gain == 1.0 → passthrough (nothing to do)

    // Optional: if you ever want to use MIDI, process midiMessages here
    juce::ignoreUnused (midiMessages);
}

juce::AudioProcessorEditor* IOInterfaceAudioProcessor::createEditor()
{
    return new IOInterfaceAudioProcessorEditor(*this);
}

void IOInterfaceAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void IOInterfaceAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorValueTreeState::ParameterLayout IOInterfaceAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    
    layout.add(std::make_unique<juce::AudioParameterFloat>("gain", "Gain", 0.0f, 2.0f, 1.0f));
    layout.add(std::make_unique<juce::AudioParameterBool>("mute", "Mute", false));
    
    return layout;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new IOInterfaceAudioProcessor();
}