/*
  ==============================================================================

    LfoComponent.h
    Created: 29 May 2025 12:34:09am
    Author:  julio

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

class LfoComponent : public juce::Component {
public:
    LfoComponent(juce::AudioProcessorValueTreeState& apvts);
    ~LfoComponent() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    juce::Slider rateSlider, depthSlider;
    juce::Label rateLabel{ "LFO Rate", "Rate" }, depthLabel{ "LFO Depth", "Depth" };
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> rateAttachment, depthAttachment;

    void setupSlider(juce::Slider& slider, juce::Label& label, std::unique_ptr<SliderAttachment>& attachment,
        juce::AudioProcessorValueTreeState& apvts, juce::String paramID);
};