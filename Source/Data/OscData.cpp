/*
  ==============================================================================

    OscData.cpp
    Created: 23 May 2025 10:42:24pm
    Author:  julio

  ==============================================================================
*/

#include "OscData.h"

void OscData::prepareToPlay(juce::dsp::ProcessSpec& spec) {

    fmOsc.prepare(spec);
    prepare(spec);


} // end method

void OscData::setWaveType(const int choice) {

    switch (choice) {
    
        case 0:
            //sine wave
            initialise([](float x) { return std::sin(x); });
            break;

        case 1:
            // saw wave
            initialise([](float x) {return x / juce::MathConstants<float>::pi; });
            break;

        case 2:
            // square wave
            initialise([](float x) {return x < 0.0f ? -1.0f : 1.0f; });
            break;

        default:
            jassertfalse;
            break;
    
    
    } // end switch

} // end method

void OscData::setWaveFrequency(const int midiNoteNumber) {
    setFrequency(juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber) + fmMod);
    lastMidiNote = midiNoteNumber;

} // end method

void OscData::getNextAudioBlock(juce::dsp::AudioBlock<float>& block) {

    for (int i = 0; i < block.getNumChannels(); ++i) {
        
        for (int j = 0; j < block.getNumSamples(); ++j) {

            fmMod = fmOsc.processSample(block.getSample(i, j)) * fmDepth;
        
        } // end loop
    
    } // end loop


    process(juce::dsp::ProcessContextReplacing<float>(block));

} // end method

void OscData::setFmParams(const float depth, const float freq) {

    fmOsc.setFrequency(freq);
    fmDepth = depth;
    auto currentFreq = juce::MidiMessage::getMidiNoteInHertz(lastMidiNote) + fmMod;
    setFrequency(currentFreq >= 0 ? currentFreq : currentFreq * -1.0f);

} // end method