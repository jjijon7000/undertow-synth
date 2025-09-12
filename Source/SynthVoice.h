/*
  ==============================================================================

    SynthVoice.h
    Created: 19 May 2025 6:46:01pm
    Author:  julio

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "SynthSound.h"
#include "Data/AdsrData.h"
#include "Data/OscData.h"

class SynthVoice : public juce::SynthesiserVoice {

    public:
        bool canPlaySound(juce::SynthesiserSound* sound) override;
        void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int currentPitchWheelPosition) override;
        void stopNote(float velocity, bool allowTailOff) override;
        void controllerMoved(int controllerNumber, int newControllerValue) override;
        void pitchWheelMoved(int newPitchWheelValue) override;
        void prepareToPlay(double sampleRate, int samplesPerBlock, int outputChannels);
        void renderNextBlock(juce::AudioBuffer< float > &outputBuffer, int startSample, int numSamples) override;

        void update(const float attack, const float decay, const float sustain, const float release);
        OscData& getOscillator() { return osc; }
        void updateLFO(float rate, float depth);


    private:

        AdsrData adsr;
        juce::AudioBuffer<float> synthBuffer;

        juce::dsp::Oscillator<float> lfo{ [](float x) { return std::sin(x); } };
        float lfoRate = 5.0f;
        float lfoDepth = 50.0f;

        OscData osc;
        /*juce::dsp::Oscillator<float> osc{ [](float x) { return x / juce::MathConstants<float>::pi; } };*/
        juce::dsp::Gain<float> gain;
        bool isPrepared{ false };
        

};