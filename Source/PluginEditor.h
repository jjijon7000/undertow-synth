/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "UI/AdsrComponent.h"
#include "UI/OscComponent.h"
#include "UI/LfoComponent.h"

//==============================================================================
/**
*/
class UndertowSynthAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    UndertowSynthAudioProcessorEditor (UndertowSynthAudioProcessor&);
    ~UndertowSynthAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:

    
    UndertowSynthAudioProcessor& audioProcessor;
    OscComponent osc;
    AdsrComponent adsr;
    LfoComponent lfo;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UndertowSynthAudioProcessorEditor)
};
