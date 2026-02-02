#pragma once

#include <JuceHeader.h>

class IOInterfaceAudioProcessor
{
public:
    IOInterfaceAudioProcessor();
    ~IOInterfaceAudioProcessor();

    void processAudioBlock(const float** inputChannelData, int numInputChannels,
                         float** outputChannelData, int numOutputChannels, int numSamples);

    float gain = 1.0f;
    bool muted = false;
    int activeInputChannel = 0;
    int activeOutputChannel = 0;
    
private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IOInterfaceAudioProcessor)
};
