#include "PluginEditor.h"
#include "Parameters.h"

namespace
{
    const juce::Colour bgColour     (0xff14161c);
    const juce::Colour panelColour  (0xff1e212a);
    const juce::Colour knobColour   (0xff2d313d);
    const juce::Colour textDim      (0xffb4b9c8);

    juce::Font makeFont (float size, bool bold = false)
    {
        return juce::Font (juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain));
    }
}

//==============================================================================
void VokalLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float startAngle, float endAngle,
                                         juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (6.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    const auto centre = bounds.getCentre();
    const float angle = startAngle + sliderPos * (endAngle - startAngle);
    const float arcRadius = radius - 2.0f;

    // arka yay
    juce::Path track;
    track.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, startAngle, endAngle, true);
    g.setColour (juce::Colour (0xff2a2e3a));
    g.strokePath (track, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // dolu yay
    juce::Path value;
    value.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, startAngle, angle, true);
    g.setColour (slider.findColour (juce::Slider::rotarySliderFillColourId));
    g.strokePath (value, juce::PathStrokeType (4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // govde
    const float bodyR = radius * 0.68f;
    g.setColour (knobColour);
    g.fillEllipse (centre.x - bodyR, centre.y - bodyR, bodyR * 2.0f, bodyR * 2.0f);
    g.setColour (juce::Colours::white.withAlpha (0.06f));
    g.drawEllipse (centre.x - bodyR, centre.y - bodyR, bodyR * 2.0f, bodyR * 2.0f, 1.0f);

    // gosterge cizgisi
    juce::Path pointer;
    pointer.addRoundedRectangle (-1.5f, -bodyR + 3.0f, 3.0f, bodyR * 0.45f, 1.5f);
    pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (centre.x, centre.y));
    g.setColour (juce::Colours::white);
    g.fillPath (pointer);
}

void VokalLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                         bool highlighted, bool /*down*/)
{
    auto r = button.getLocalBounds().toFloat().reduced (1.0f);
    const bool on = button.getToggleState();
    const auto accent = button.findColour (juce::ToggleButton::tickColourId);

    g.setColour (on ? accent : juce::Colour (0xff2c303b));
    g.fillRoundedRectangle (r, r.getHeight() / 2.0f);

    if (highlighted)
    {
        g.setColour (juce::Colours::white.withAlpha (0.12f));
        g.fillRoundedRectangle (r, r.getHeight() / 2.0f);
    }

    g.setColour (on ? juce::Colour (0xff11131a) : juce::Colour (0xff8b90a0));
    g.setFont (makeFont (12.0f, true));
    g.drawText (on ? "ON" : "OFF", r, juce::Justification::centred);
}

//==============================================================================
EffectSection::EffectSection (juce::AudioProcessorValueTreeState& apvts,
                              const juce::String& sectionTitle,
                              const juce::String& onParamId,
                              juce::Colour accentColour,
                              std::vector<KnobDef> defs,
                              int numColumns)
    : title (sectionTitle), accent (accentColour), columns (numColumns),
      hasToggle (onParamId.isNotEmpty())
{
    for (auto& d : defs)
    {
        auto k = std::make_unique<Knob>();

        k->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        k->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 78, 18);
        k->slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                                       juce::MathConstants<float>::pi * 2.75f, true);
        k->slider.setColour (juce::Slider::rotarySliderFillColourId, accent);
        k->slider.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
        k->slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        k->slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);

        k->label.setText (d.label.toUpperCase(), juce::dontSendNotification);
        k->label.setJustificationType (juce::Justification::centred);
        k->label.setColour (juce::Label::textColourId, textDim);
        k->label.setFont (makeFont (12.0f, true));

        addAndMakeVisible (k->slider);
        addAndMakeVisible (k->label);
        k->attachment = std::make_unique<SliderAttachment> (apvts, d.paramId, k->slider);
        knobs.push_back (std::move (k));
    }

    if (hasToggle)
    {
        onButton.setColour (juce::ToggleButton::tickColourId, accent);
        onButton.onStateChange = [this] { repaint(); };
        addAndMakeVisible (onButton);
        onAttachment = std::make_unique<ButtonAttachment> (apvts, onParamId, onButton);
    }
}

void EffectSection::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    g.setColour (panelColour);
    g.fillRoundedRectangle (r, 10.0f);

    g.setColour (accent);
    g.fillRoundedRectangle (r.getX() + 14.0f, r.getY() + 14.0f, 4.0f, 18.0f, 2.0f);

    g.setColour (juce::Colours::white);
    g.setFont (makeFont (16.0f, true));
    g.drawText (title, juce::Rectangle<float> (r.getX() + 26.0f, r.getY() + 10.0f, r.getWidth() - 90.0f, 26.0f),
                juce::Justification::centredLeft);
}

void EffectSection::paintOverChildren (juce::Graphics& g)
{
    // efekt kapaliyken knob'lari soluk goster
    if (hasToggle && ! onButton.getToggleState())
    {
        g.setColour (panelColour.withAlpha (0.55f));
        g.fillRoundedRectangle (getLocalBounds().withTrimmedTop (44).toFloat(), 8.0f);
    }
}

void EffectSection::resized()
{
    auto b = getLocalBounds().reduced (8);
    auto top = b.removeFromTop (34);
    if (hasToggle)
        onButton.setBounds (top.removeFromRight (52).withSizeKeepingCentre (52, 22));

    b.removeFromTop (4);

    const int n = (int) knobs.size();
    if (n == 0) return;

    const int rows = (n + columns - 1) / columns;
    const int cellW = b.getWidth() / columns;
    const int cellH = b.getHeight() / rows;

    for (int i = 0; i < n; ++i)
    {
        const int row = i / columns;
        const int col = i % columns;
        const int inThisRow = juce::jmin (columns, n - row * columns);
        const int offsetX = (columns - inThisRow) * cellW / 2;

        auto cell = juce::Rectangle<int> (b.getX() + offsetX + col * cellW,
                                          b.getY() + row * cellH, cellW, cellH);
        knobs[(size_t) i]->label.setBounds (cell.removeFromTop (16));
        knobs[(size_t) i]->slider.setBounds (cell);
    }
}

//==============================================================================
VokalFXEditor::VokalFXEditor (VokalFXProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      eq      (p.apvts, "EQ / AIR", ParamID::eqOn, juce::Colour (0xff5ad1c4),
               { { "Low Cut", ParamID::eqLowCut }, { "Low", ParamID::eqLow },
                 { "Presence", ParamID::eqMid },   { "Air", ParamID::eqAir } }),
      dist    (p.apvts, "DISTORTION", ParamID::distOn, juce::Colour (0xffff6b5a),
               { { "Drive", ParamID::distDrive }, { "Tone", ParamID::distTone },
                 { "Mix", ParamID::distMix } }),
      chorus  (p.apvts, "CHORUS", ParamID::choOn, juce::Colour (0xff7aa2ff),
               { { "Rate", ParamID::choRate }, { "Depth", ParamID::choDepth },
                 { "Mix", ParamID::choMix } }),
      flanger (p.apvts, "FLANGER", ParamID::flaOn, juce::Colour (0xffc58bff),
               { { "Rate", ParamID::flaRate }, { "Depth", ParamID::flaDepth },
                 { "Feedback", ParamID::flaFeedback }, { "Mix", ParamID::flaMix } }),
      delay   (p.apvts, "DELAY", ParamID::dlyOn, juce::Colour (0xffffc857),
               { { "Time", ParamID::dlyTime }, { "Feedback", ParamID::dlyFeedback },
                 { "Mix", ParamID::dlyMix } }),
      reverb  (p.apvts, "REVERB", ParamID::revOn, juce::Colour (0xff6ee7a0),
               { { "Size", ParamID::revSize }, { "Damping", ParamID::revDamp },
                 { "Mix", ParamID::revMix } }),
      master  (p.apvts, "MASTER", "", juce::Colour (0xffe6e8ee),
               { { "Input", ParamID::inGain }, { "Output", ParamID::outGain },
                 { "Dry/Wet", ParamID::mix } }, 3)
{
    setLookAndFeel (&laf);

    for (auto* s : { &eq, &dist, &chorus, &flanger, &delay, &reverb, &master })
        addAndMakeVisible (*s);

    presetLabel.setText ("PRESET", juce::dontSendNotification);
    presetLabel.setFont (makeFont (12.0f, true));
    presetLabel.setColour (juce::Label::textColourId, textDim);
    presetLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (presetLabel);

    for (int i = 0; i < proc.getNumPrograms(); ++i)
        presetBox.addItem (proc.getProgramName (i), i + 1);
    presetBox.setSelectedItemIndex (proc.getCurrentProgram(), juce::dontSendNotification);
    presetBox.onChange = [this] { proc.setCurrentProgram (presetBox.getSelectedItemIndex()); };
    addAndMakeVisible (presetBox);

    setSize (1100, 620);
}

VokalFXEditor::~VokalFXEditor()
{
    setLookAndFeel (nullptr);
}

void VokalFXEditor::paint (juce::Graphics& g)
{
    g.fillAll (bgColour);

    g.setColour (juce::Colours::white);
    g.setFont (makeFont (30.0f, true));
    g.drawText ("VOKALFX", 24, 14, 220, 40, juce::Justification::centredLeft);

    g.setColour (textDim);
    g.setFont (makeFont (13.0f));
    g.drawText ("Backing Vocal Multi-FX", 190, 20, 260, 34, juce::Justification::centredLeft);
}

void VokalFXEditor::resized()
{
    auto area = getLocalBounds().reduced (12);

    auto header = area.removeFromTop (56);
    presetBox.setBounds (header.removeFromRight (230).withSizeKeepingCentre (230, 30));
    presetLabel.setBounds (header.removeFromRight (70).withSizeKeepingCentre (70, 30));

    area.removeFromTop (6);

    const int rowH = area.getHeight() / 2;
    auto row1 = area.removeFromTop (rowH);
    auto row2 = area;

    const int w = row1.getWidth() / 4;
    const int pad = 5;

    eq.setBounds      (row1.removeFromLeft (w).reduced (pad));
    dist.setBounds    (row1.removeFromLeft (w).reduced (pad));
    chorus.setBounds  (row1.removeFromLeft (w).reduced (pad));
    flanger.setBounds (row1.reduced (pad));

    delay.setBounds   (row2.removeFromLeft (w).reduced (pad));
    reverb.setBounds  (row2.removeFromLeft (w).reduced (pad));
    master.setBounds  (row2.reduced (pad));
}
