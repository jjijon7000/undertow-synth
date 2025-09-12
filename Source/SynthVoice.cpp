/*
  ==============================================================================

    SynthVoice.cpp
    Created: 19 May 2025 6:46:01pm
    Author:  julio

  ==============================================================================
*/

#include "SynthVoice.h"

bool SynthVoice::canPlaySound(juce::SynthesiserSound* sound) {

    return dynamic_cast<juce::SynthesiserSound*>(sound) != nullptr;

} // end method

void SynthVoice::startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int currentPitchWheelPosition) {

    osc.setWaveFrequency(midiNoteNumber);
    adsr.noteOn();

} // end method

void SynthVoice::stopNote(float velocity, bool allowTailOff) {

    adsr.noteOff();

    if (!allowTailOff || !adsr.isActive())
        clearCurrentNote();

} // end method

void SynthVoice::controllerMoved(int controllerNumber, int newControllerValue) {



} // end method

void SynthVoice::pitchWheelMoved(int newPitchWheelValue) {


} // end method

void SynthVoice::prepareToPlay(double sampleRate, int samplesPerBlock, int outputChannels) {

    adsr.setSampleRate(sampleRate);
    juce::dsp::ProcessSpec spec;
    spec.maximumBlockSize = samplesPerBlock;
    spec.sampleRate = sampleRate;
    spec.numChannels = outputChannels;

    osc.prepareToPlay(spec);
    gain.prepare(spec);

    gain.setGainLinear(0.7f);

    lfo.prepare(spec);
    lfo.setFrequency(lfoRate);



    isPrepared = true;


} // end method

void SynthVoice::update(const float attack, const float decay, const float sustain, const float release) {

    adsr.updateADSR(attack, decay, sustain, release);

} // end method

void SynthVoice::renderNextBlock(juce::AudioBuffer< float > &outputBuffer, int startSample, int numSamples) {

    jassert(isPrepared);

    if (!isVoiceActive())
        return;

    synthBuffer.setSize(outputBuffer.getNumChannels(), numSamples, false, false, true);
    synthBuffer.clear();

    float mod = lfo.processSample(0.0f) * lfoDepth;
    osc.setFrequency(juce::MidiMessage::getMidiNoteInHertz(osc.getLastMidiNote()) + mod);


    juce::dsp::AudioBlock<float> audioBlock{ synthBuffer };
    gain.process(juce::dsp::ProcessContextReplacing<float>(audioBlock));
    osc.getNextAudioBlock(audioBlock);
    adsr.applyEnvelopeToBuffer(synthBuffer, 0, synthBuffer.getNumSamples());



    for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel) {

        outputBuffer.addFrom(channel, startSample, synthBuffer, channel, 0, numSamples);

        if (!adsr.isActive())
            clearCurrentNote();
    
    } // end loop

    

} // end method

void SynthVoice::updateLFO(float rate, float depth) {
    lfoRate = rate;
    lfoDepth = depth;
    lfo.setFrequency(lfoRate);

} // end method