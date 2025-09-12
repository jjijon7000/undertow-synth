/*
  ==============================================================================

    AdsrData.h
    Created: 20 May 2025 8:54:30pm
    Author:  julio

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

class AdsrData : public juce::ADSR {

    public:
        void updateADSR(const float attack, const float decay, const float sustain, const float release);


    private:
        juce::ADSR::Parameters adsrParams;
};