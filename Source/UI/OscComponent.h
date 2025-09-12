/*
  ==============================================================================

    OscComponent.h
    Created: 23 May 2025 11:13:07pm
    Author:  julio

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class OscComponent  : public juce::Component
{
public:
    OscComponent(juce::AudioProcessorValueTreeState& apvts, juce::String waveSelectorId, juce::String fmFreqId, juce::String fmDepthId);
    ~OscComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    juce::ComboBox oscWaveSelector;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> oscWaveSelectorAttachment;

    juce::Slider fmFreqSlider;
    juce::Slider fmDepthSlider;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    std::unique_ptr<Attachment> fmFreqAttachmemt;
    std::unique_ptr<Attachment> fmDepthAttachment;

    juce::Label fmFreqLabel{"FM Freq", "FM Frq"};
    juce::Label fmDepthLabel{"FM Depth", "FM Depth"};
    

    void setSliderWidthLabel(juce::Slider& slider, juce::Label& label, std::unique_ptr<Attachment>& attachment, 
        juce::AudioProcessorValueTreeState& apvts, juce::String paramId);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OscComponent)
};
