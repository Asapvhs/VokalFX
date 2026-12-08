#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <vector>
#include <cmath>

// Chorus ve Flanger icin ortak: LFO ile modüle edilen kisa gecikme hatti.
class ModulatedDelay
{
public:
    explicit ModulatedDelay (float stereoPhaseOffset = 0.25f) : phaseOffset (stereoPhaseOffset) {}

    void prepare (double sr)
    {
        sampleRate = sr;
        size = (int) (sr * 0.1) + 8;
        for (auto& b : buffer) b.assign ((size_t) size, 0.0f);
        writePos = 0;
        phase = 0.0f;
    }

    void reset()
    {
        for (auto& b : buffer) std::fill (b.begin(), b.end(), 0.0f);
        writePos = 0;
        phase = 0.0f;
    }

    void process (juce::AudioBuffer<float>& buf, float rateHz, float baseMs, float depthMs,
                  float feedback, float mix)
    {
        const int n = buf.getNumSamples();
        const int chans = juce::jmin (2, buf.getNumChannels());
        const float inc = rateHz / (float) sampleRate;
        const float sr = (float) sampleRate;

        for (int i = 0; i < n; ++i)
        {
            for (int ch = 0; ch < chans; ++ch)
            {
                float p = phase + (ch == 1 ? phaseOffset : 0.0f);
                if (p >= 1.0f) p -= 1.0f;

                const float lfo = 0.5f + 0.5f * std::sin (juce::MathConstants<float>::twoPi * p);
                const float delaySamples = (baseMs + depthMs * lfo) * 0.001f * sr;

                float readPos = (float) writePos - delaySamples;
                while (readPos < 0.0f) readPos += (float) size;

                int i0 = (int) readPos;
                const float frac = readPos - (float) i0;
                if (i0 >= size) i0 -= size;
                int i1 = i0 + 1;
                if (i1 >= size) i1 = 0;

                auto& b = buffer[(size_t) ch];
                const float delayed = b[(size_t) i0] * (1.0f - frac) + b[(size_t) i1] * frac;

                float* data = buf.getWritePointer (ch);
                const float in = data[i];

                b[(size_t) writePos] = in + feedback * delayed;
                data[i] = in * (1.0f - mix) + delayed * mix;
            }

            if (++writePos >= size) writePos = 0;
            phase += inc;
            if (phase >= 1.0f) phase -= 1.0f;
        }
    }

private:
    std::array<std::vector<float>, 2> buffer;
    double sampleRate = 44100.0;
    int size = 1, writePos = 0;
    float phase = 0.0f;
    float phaseOffset;
};

// Geri beslemeli stereo delay (tekrarlar hafifce karartilir, daha dogal duyulur)
class StereoDelay
{
public:
    void prepare (double sr)
    {
        sampleRate = sr;
        size = (int) (sr * 1.1) + 8;
        for (auto& b : buffer) b.assign ((size_t) size, 0.0f);
        lp = { 0.0f, 0.0f };
        writePos = 0;
        smoothed = -1.0f;
    }

    void reset()
    {
        for (auto& b : buffer) std::fill (b.begin(), b.end(), 0.0f);
        lp = { 0.0f, 0.0f };
        writePos = 0;
        smoothed = -1.0f;
    }

    void process (juce::AudioBuffer<float>& buf, float timeMs, float feedback, float mix)
    {
        const int n = buf.getNumSamples();
        const int chans = juce::jmin (2, buf.getNumChannels());
        const float target = timeMs * 0.001f * (float) sampleRate;
        if (smoothed < 0.0f) smoothed = target;

        for (int i = 0; i < n; ++i)
        {
            smoothed += (target - smoothed) * 0.0005f;

            for (int ch = 0; ch < chans; ++ch)
            {
                float readPos = (float) writePos - smoothed;
                while (readPos < 0.0f) readPos += (float) size;

                int i0 = (int) readPos;
                const float frac = readPos - (float) i0;
                if (i0 >= size) i0 -= size;
                int i1 = i0 + 1;
                if (i1 >= size) i1 = 0;

                auto& b = buffer[(size_t) ch];
                const float delayed = b[(size_t) i0] * (1.0f - frac) + b[(size_t) i1] * frac;

                lp[(size_t) ch] += 0.4f * (delayed - lp[(size_t) ch]);

                float* data = buf.getWritePointer (ch);
                const float in = data[i];

                b[(size_t) writePos] = in + lp[(size_t) ch] * feedback;
                data[i] = in + lp[(size_t) ch] * mix;
            }

            if (++writePos >= size) writePos = 0;
        }
    }

private:
    std::array<std::vector<float>, 2> buffer;
    std::array<float, 2> lp { 0.0f, 0.0f };
    double sampleRate = 44100.0;
    int size = 1, writePos = 0;
    float smoothed = -1.0f;
};
