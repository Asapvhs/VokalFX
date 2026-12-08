#pragma once
#include "PluginProcessor.h"

//==============================================================================
// Koyu tema, yuvarlak knob'lar ve ac/kapa dugmesi
//==============================================================================
class VokalLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float startAngle, float endAngle,
                           juce::Slider&) override;

    void drawToggleButton (juce::Graphics&, juce::ToggleButton&,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};

//==============================================================================
// Bir efekt kutusu: baslik + ac/kapa + knob'lar
//==============================================================================
struct KnobDef
{
    juce::String label;
    juce::String paramId;
};

class EffectSection : public juce::Component
{
public:
    EffectSection (juce::AudioProcessorValueTreeState& apvts,
                   const juce::String& title,
                   const juce::String& onParamId,   // bos birakilirsa ac/kapa dugmesi olmaz
                   juce::Colour accent,
                   std::vector<KnobDef> knobDefs,
                   int columns = 2);

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<SliderAttachment> attachment;
    };

    juce::String title;
    juce::Colour accent;
    int columns;
    bool hasToggle;

    std::vector<std::unique_ptr<Knob>> knobs;
    juce::ToggleButton onButton;
    std::unique_ptr<ButtonAttachment> onAttachment;
};

//==============================================================================
class VokalFXEditor : public juce::AudioProcessorEditor
{
public:
    explicit VokalFXEditor (VokalFXProcessor&);
    ~VokalFXEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    VokalFXProcessor& proc;
    VokalLookAndFeel laf;

    EffectSection eq, dist, chorus, flanger, delay, reverb, master;
    juce::ComboBox presetBox;
    juce::Label presetLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VokalFXEditor)
};
