/*
  ==============================================================================

    LfoComponent.cpp
    Created: 29 May 2025 12:34:09am
    Author:  julio

  ==============================================================================
*/

#include "LfoComponent.h"

LfoComponent::LfoComponent(juce::AudioProcessorValueTreeState& apvts) {
    setupSlider(rateSlider, rateLabel, rateAttachment, apvts, "LFORATE");
    setupSlider(depthSlider, depthLabel, depthAttachment, apvts, "LFODEPTH");
}

void LfoComponent::paint(juce::Graphics& g) {
    g.fillAll(juce::Colours::black);
}

void LfoComponent::resized() {
    auto bounds = getLocalBounds().reduced(10);
    auto sliderWidth = bounds.getWidth() / 2;
    rateSlider.setBounds(bounds.removeFromLeft(sliderWidth));
    depthSlider.setBounds(bounds);
    rateLabel.setBounds(rateSlider.getX(), rateSlider.getY() - 20, sliderWidth, 20);
    depthLabel.setBounds(depthSlider.getX(), depthSlider.getY() - 20, sliderWidth, 20);
}

void LfoComponent::setupSlider(juce::Slider& slider, juce::Label& label,
    std::unique_ptr<SliderAttachment>& attachment,
    juce::AudioProcessorValueTreeState& apvts, juce::String paramID) {
    slider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 25);
    addAndMakeVisible(slider);
    attachment = std::make_unique<SliderAttachment>(apvts, paramID, slider);

    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, juce::Colours::white);
    label.attachToComponent(&slider, false);
    addAndMakeVisible(label);
}

