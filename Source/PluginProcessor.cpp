#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Parameters.h"

using Coeffs = juce::dsp::IIR::Coefficients<float>;

//==============================================================================
// Hazir ayarlar (FL Studio'da plugin penceresindeki preset menusunde gorunur)
//==============================================================================
namespace
{
    struct Preset
    {
        const char* name;
        std::vector<std::pair<const char*, float>> values;
    };

    const std::vector<Preset>& getPresets()
    {
        using namespace ParamID;
        static const std::vector<Preset> presets =
        {
            { "Init", {} },

            { "Genis Backing",
              { { eqOn, 1 }, { eqLowCut, 120 }, { eqAir, 4 },
                { choOn, 1 }, { choRate, 0.6f }, { choDepth, 55 }, { choMix, 60 },
                { dlyOn, 1 }, { dlyTime, 320 }, { dlyFeedback, 30 }, { dlyMix, 18 },
                { revOn, 1 }, { revSize, 70 }, { revMix, 30 } } },

            { "Lo-fi Vokal",
              { { eqOn, 1 }, { eqLowCut, 250 }, { eqAir, -4 },
                { distOn, 1 }, { distDrive, 14 }, { distTone, 3500 }, { distMix, 70 },
                { choOn, 1 }, { choRate, 0.3f }, { choDepth, 25 }, { choMix, 35 },
                { revOn, 0 } } },

            { "Robotik",
              { { eqOn, 1 }, { eqLowCut, 150 },
                { distOn, 1 }, { distDrive, 8 }, { distTone, 9000 }, { distMix, 40 },
                { choOn, 0 },
                { flaOn, 1 }, { flaRate, 0.15f }, { flaDepth, 80 }, { flaFeedback, 80 }, { flaMix, 60 },
                { dlyOn, 1 }, { dlyTime, 90 }, { dlyFeedback, 55 }, { dlyMix, 30 },
                { revOn, 0 } } },

            { "Parlak Hava",
              { { eqOn, 1 }, { eqLowCut, 100 }, { eqAir, 8 }, { eqMid, 2 },
                { choOn, 1 }, { choDepth, 35 }, { choMix, 40 },
                { revOn, 1 }, { revSize, 55 }, { revMix, 25 } } },

            { "Psychedelic Flanger",
              { { eqOn, 1 }, { eqLowCut, 100 },
                { choOn, 0 },
                { flaOn, 1 }, { flaRate, 0.4f }, { flaDepth, 90 }, { flaFeedback, 60 }, { flaMix, 50 },
                { dlyOn, 1 }, { dlyTime, 450 }, { dlyFeedback, 45 }, { dlyMix, 25 },
                { revOn, 1 }, { revSize, 80 }, { revMix, 30 } } }
        };
        return presets;
    }
}

//==============================================================================
VokalFXProcessor::VokalFXProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout VokalFXProcessor::createLayout()
{
    using namespace juce;
    using namespace ParamID;
    using NR = NormalisableRange<float>;

    AudioProcessorValueTreeState::ParameterLayout layout;

    auto addFloat = [&] (const char* id, const String& name, NR range, float def, const String& unit)
    {
        layout.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, range, def,
                                                           AudioParameterFloatAttributes().withLabel (unit)));
    };
    auto addBool = [&] (const char* id, const String& name, bool def)
    {
        layout.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def));
    };

    // Genel
    addFloat (inGain,  "Input",  NR (-24.0f, 24.0f, 0.1f), 0.0f, " dB");
    addFloat (outGain, "Output", NR (-24.0f, 24.0f, 0.1f), 0.0f, " dB");
    addFloat (mix,     "Dry/Wet", NR (0.0f, 100.0f, 1.0f), 100.0f, " %");

    // EQ / Air
    addBool  (eqOn, "EQ On", true);
    addFloat (eqLowCut, "Low Cut", NR (20.0f, 500.0f, 1.0f, 0.4f), 80.0f, " Hz");
    addFloat (eqLow,    "Low",     NR (-12.0f, 12.0f, 0.1f), 0.0f, " dB");
    addFloat (eqMid,    "Presence", NR (-12.0f, 12.0f, 0.1f), 0.0f, " dB");
    addFloat (eqAir,    "Air",     NR (-12.0f, 12.0f, 0.1f), 3.0f, " dB");

    // Distortion
    addBool  (distOn, "Dist On", false);
    addFloat (distDrive, "Drive", NR (0.0f, 40.0f, 0.1f), 12.0f, " dB");
    addFloat (distTone,  "Tone",  NR (500.0f, 16000.0f, 1.0f, 0.3f), 6000.0f, " Hz");
    addFloat (distMix,   "Dist Mix", NR (0.0f, 100.0f, 1.0f), 100.0f, " %");

    // Chorus
    addBool  (choOn, "Chorus On", true);
    addFloat (choRate,  "Chorus Rate",  NR (0.1f, 8.0f, 0.01f, 0.5f), 0.8f, " Hz");
    addFloat (choDepth, "Chorus Depth", NR (0.0f, 100.0f, 1.0f), 40.0f, " %");
    addFloat (choMix,   "Chorus Mix",   NR (0.0f, 100.0f, 1.0f), 50.0f, " %");

    // Flanger
    addBool  (flaOn, "Flanger On", false);
    addFloat (flaRate,     "Flanger Rate",     NR (0.05f, 5.0f, 0.01f, 0.5f), 0.3f, " Hz");
    addFloat (flaDepth,    "Flanger Depth",    NR (0.0f, 100.0f, 1.0f), 60.0f, " %");
    addFloat (flaFeedback, "Flanger Feedback", NR (-95.0f, 95.0f, 1.0f), 50.0f, " %");
    addFloat (flaMix,      "Flanger Mix",      NR (0.0f, 100.0f, 1.0f), 50.0f, " %");

    // Delay
    addBool  (dlyOn, "Delay On", false);
    addFloat (dlyTime,     "Delay Time",     NR (20.0f, 1000.0f, 1.0f, 0.6f), 250.0f, " ms");
    addFloat (dlyFeedback, "Delay Feedback", NR (0.0f, 90.0f, 1.0f), 35.0f, " %");
    addFloat (dlyMix,      "Delay Mix",      NR (0.0f, 100.0f, 1.0f), 25.0f, " %");

    // Reverb
    addBool  (revOn, "Reverb On", true);
    addFloat (revSize, "Reverb Size",    NR (0.0f, 100.0f, 1.0f), 50.0f, " %");
    addFloat (revDamp, "Reverb Damping", NR (0.0f, 100.0f, 1.0f), 50.0f, " %");
    addFloat (revMix,  "Reverb Mix",     NR (0.0f, 100.0f, 1.0f), 20.0f, " %");

    return layout;
}

//==============================================================================
void VokalFXProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, 2 };

    for (auto* f : { &lowCut, &lowShelf, &midPeak, &airShelf, &toneFilter })
    {
        f->prepare (spec);
        f->reset();
    }

    chorus.prepare (sampleRate);
    flanger.prepare (sampleRate);
    delay.prepare (sampleRate);
    reverb.prepare (spec);
    reverb.reset();

    dryBuffer.setSize (2, samplesPerBlock);
    scratchBuffer.setSize (2, samplesPerBlock);

    lastInGain = juce::Decibels::decibelsToGain (apvts.getRawParameterValue (ParamID::inGain)->load());
    lastOutGain = juce::Decibels::decibelsToGain (apvts.getRawParameterValue (ParamID::outGain)->load());
}

bool VokalFXProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

//==============================================================================
void VokalFXProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    using namespace ParamID;

    const int n = buffer.getNumSamples();
    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, n);

    if (buffer.getNumChannels() < 2 || n == 0)
        return;

    auto val = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };
    const double sr = getSampleRate();
    const float nyquistLimit = (float) (sr * 0.45);

    // --- Giris seviyesi ---
    const float inG = juce::Decibels::decibelsToGain (val (inGain));
    buffer.applyGainRamp (0, n, lastInGain, inG);
    lastInGain = inG;

    dryBuffer.makeCopyOf (buffer, true);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (block);

    const bool eqActive = val (eqOn) > 0.5f;

    // --- 1) EQ (temizlik kismi: low cut, low, presence) ---
    if (eqActive)
    {
        *lowCut.state   = *Coeffs::makeHighPass (sr, juce::jmin (val (eqLowCut), nyquistLimit), 0.707f);
        *lowShelf.state = *Coeffs::makeLowShelf (sr, 200.0f, 0.707f, juce::Decibels::decibelsToGain (val (eqLow)));
        *midPeak.state  = *Coeffs::makePeakFilter (sr, 2500.0f, 0.8f, juce::Decibels::decibelsToGain (val (eqMid)));

        lowCut.process (ctx);
        lowShelf.process (ctx);
        midPeak.process (ctx);
    }

    // --- 2) Distortion ---
    if (val (distOn) > 0.5f)
    {
        const float drive = juce::Decibels::decibelsToGain (val (distDrive));
        const float comp = 1.0f / std::sqrt (drive);
        const float m = val (distMix) * 0.01f;

        scratchBuffer.makeCopyOf (buffer, true);

        for (int ch = 0; ch < 2; ++ch)
        {
            float* d = buffer.getWritePointer (ch);
            for (int i = 0; i < n; ++i)
                d[i] = std::tanh (d[i] * drive) * comp;
        }

        *toneFilter.state = *Coeffs::makeLowPass (sr, juce::jmin (val (distTone), nyquistLimit), 0.707f);
        toneFilter.process (ctx);

        for (int ch = 0; ch < 2; ++ch)
        {
            float* d = buffer.getWritePointer (ch);
            const float* s = scratchBuffer.getReadPointer (ch);
            for (int i = 0; i < n; ++i)
                d[i] = s[i] * (1.0f - m) + d[i] * m;
        }
    }

    // --- 3) Chorus ---
    if (val (choOn) > 0.5f)
        chorus.process (buffer, val (choRate), 12.0f, val (choDepth) * 0.01f * 8.0f,
                        0.0f, val (choMix) * 0.01f);

    // --- 4) Flanger ---
    if (val (flaOn) > 0.5f)
        flanger.process (buffer, val (flaRate), 0.8f, val (flaDepth) * 0.01f * 4.0f,
                         val (flaFeedback) * 0.01f, val (flaMix) * 0.01f);

    // --- 5) Delay ---
    if (val (dlyOn) > 0.5f)
        delay.process (buffer, val (dlyTime), val (dlyFeedback) * 0.01f, val (dlyMix) * 0.01f);

    // --- 6) Reverb ---
    if (val (revOn) > 0.5f)
    {
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = val (revSize) * 0.01f;
        rp.damping = val (revDamp) * 0.01f;
        rp.wetLevel = val (revMix) * 0.01f * 0.5f;
        rp.dryLevel = 1.0f;
        rp.width = 1.0f;
        rp.freezeMode = 0.0f;
        reverb.setParameters (rp);
        reverb.process (ctx);
    }

    // --- 7) Air (en sonda: yuksek raf) ---
    if (eqActive)
    {
        *airShelf.state = *Coeffs::makeHighShelf (sr, juce::jmin (10000.0f, nyquistLimit), 0.707f,
                                                  juce::Decibels::decibelsToGain (val (eqAir)));
        airShelf.process (ctx);
    }

    // --- Genel Dry/Wet ---
    const float m = val (mix) * 0.01f;
    if (m < 0.999f)
    {
        for (int ch = 0; ch < 2; ++ch)
        {
            buffer.applyGain (ch, 0, n, m);
            buffer.addFrom (ch, 0, dryBuffer, ch, 0, n, 1.0f - m);
        }
    }

    // --- Cikis seviyesi ---
    const float outG = juce::Decibels::decibelsToGain (val (outGain));
    buffer.applyGainRamp (0, n, lastOutGain, outG);
    lastOutGain = outG;
}

//==============================================================================
int VokalFXProcessor::getNumPrograms() { return (int) getPresets().size(); }

const juce::String VokalFXProcessor::getProgramName (int index)
{
    if (juce::isPositiveAndBelow (index, getNumPrograms()))
        return getPresets()[(size_t) index].name;
    return {};
}

void VokalFXProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumPrograms()))
        return;

    currentProgram = index;

    // once her seyi varsayilana dondur, sonra preset degerlerini uygula
    for (auto* p : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            rp->setValueNotifyingHost (rp->getDefaultValue());

    for (auto& kv : getPresets()[(size_t) index].values)
        if (auto* p = apvts.getParameter (kv.first))
            p->setValueNotifyingHost (p->convertTo0to1 (kv.second));
}

//==============================================================================
void VokalFXProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void VokalFXProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* VokalFXProcessor::createEditor()
{
    return new VokalFXEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VokalFXProcessor();
}
