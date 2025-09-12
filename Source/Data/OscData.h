/*
  ==============================================================================

    OscData.h
    Created: 23 May 2025 10:42:24pm
    Author:  julio

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

class OscData : public juce::dsp::Oscillator<float> {

    public:
        void prepareToPlay(juce::dsp::ProcessSpec& spec);
        void setWaveType(const int choice);
        void setWaveFrequency(const int midiNoteNumber);
        void getNextAudioBlock(juce::dsp::AudioBlock<float>& block);
        void setFmParams(const float depth, const float freq);
        int getLastMidiNote() const { return lastMidiNote; } // Add this line
        


    private:
        juce::dsp::Oscillator<float> fmOsc{ [](float x) {return std::sin(x); } };
        float fmMod{ 0.0f };
        float fmDepth{ 0.0f };
        int lastMidiNote{ 0 };

};