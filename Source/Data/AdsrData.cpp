/*
  ==============================================================================

    AdsrData.cpp
    Created: 20 May 2025 8:54:30pm
    Author:  julio

  ==============================================================================
*/

#include "AdsrData.h"

void AdsrData::updateADSR(const float attack, const float decay, const float sustain, const float release) {

    adsrParams.attack = attack;
    adsrParams.decay = decay;
    adsrParams.sustain = sustain;
    adsrParams.release = release;

    setParameters(adsrParams);

} // end method