/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
UndertowSynthAudioProcessorEditor::UndertowSynthAudioProcessorEditor (UndertowSynthAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), osc(audioProcessor.apvts, "OSC1WAVETYPE", "FMFREQ", "FMDEPTH"), adsr(audioProcessor.apvts), lfo(audioProcessor.apvts)
{
    
    setSize (400, 360);
    addAndMakeVisible(osc);
    addAndMakeVisible(adsr);
    addAndMakeVisible(lfo);

    lfo.setBounds(10, 220, getWidth() - 20, 80); // adjust for your layout


}

UndertowSynthAudioProcessorEditor::~UndertowSynthAudioProcessorEditor()
{
}

//==============================================================================
void UndertowSynthAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
}

void UndertowSynthAudioProcessorEditor::resized()
{
    const int padding = 10;
    const int rowHeight = 140;

    osc.setBounds(padding, padding, getWidth() / 2 - padding * 2, rowHeight);
    adsr.setBounds(getWidth() / 2 + padding, padding, getWidth() / 2 - padding * 2, rowHeight);
    lfo.setBounds(padding, rowHeight + padding * 2, getWidth() - padding * 2, 100);
}