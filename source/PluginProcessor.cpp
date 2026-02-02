#include "PluginProcessor.h"
#include "./PluginEditor.h"

IOInterfaceAudioProcessor::IOInterfaceAudioProcessor()
{
}

//==============================================================================

IOInterfaceAudioProcessor::~IOInterfaceAudioProcessor() {}

void IOInterfaceAudioProcessor::processAudioBlock(const float** inputChannelData, int numInputChannels,
                                                  float** outputChannelData, int numOutputChannels, int numSamples)
{
    if (muted)
    {
        // Clear all output channels
        for (int i = 0; i < numOutputChannels; ++i)
            juce::FloatVectorOperations::clear(outputChannelData[i], numSamples);
        return;
    }

    // Simple audio routing: route active input channel to active output channel
    if (numInputChannels > 0 && numOutputChannels > 0)
    {
        const float* input = inputChannelData[juce::jmin(activeInputChannel, numInputChannels - 1)];
        float* output = outputChannelData[juce::jmin(activeOutputChannel, numOutputChannels - 1)];

        // Copy with gain
        if (gain != 1.0f)
        {
            juce::FloatVectorOperations::multiply(output, input, gain, numSamples);
        }
        else
        {
            juce::FloatVectorOperations::copy(output, input, numSamples);
        }

        // Clear other output channels
        for (int i = 0; i < numOutputChannels; ++i)
        {
            if (i != activeOutputChannel)
                juce::FloatVectorOperations::clear(outputChannelData[i], numSamples);
        }
    }
    else
    {
        // No inputs, clear all outputs
        for (int i = 0; i < numOutputChannels; ++i)
            juce::FloatVectorOperations::clear(outputChannelData[i], numSamples);
    }
}