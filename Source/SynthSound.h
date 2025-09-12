/*
  ==============================================================================

    SynthSound.h
    Created: 19 May 2025 6:46:21pm
    Author:  julio

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

class SynthSound : public juce::SynthesiserSound {

    public:

        bool appliesToNote(int midiNoteNumber) override {
            return true;

        } // end method

        bool appliesToChannel(int midiChannel) override {
            return true;
        
        } // end method



};