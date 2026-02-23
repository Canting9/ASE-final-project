#include "UnisonOscillator.h"
#include <cmath>

namespace DSP
{
    UnisonOscillator::UnisonOscillator(int numVoices)
    {
        mVoices.reserve(numVoices);

        //for (int i = 0; i < numVoices; ++i)
        //{
        // 
        //    mVoices.push_back(std::make_unique<SineOscillator>());
        //}
    }

    void UnisonOscillator::prepare(float sampleRate)
    {
        mSampleRate = sampleRate;

        for (auto& voice : mVoices)
            voice->prepare(sampleRate);

        setFrequency(mBaseFrequency);
    }

    float UnisonOscillator::processSample()
    {
        float sum = 0.0f;

        for (auto& voice : mVoices)
            sum += voice->processSample();

        return sum / mVoices.size();
    }

    void UnisonOscillator::setFrequency(float frequencyHz)
    {
        mBaseFrequency = frequencyHz;

        int n = static_cast<int>(mVoices.size());

        for (int i = 0; i < n; ++i)
        {
            float detune = 0.0f;

            if (n > 1)
            {
                float pos = (float)i / (n - 1);
                float centered = pos * 2.0f - 1.0f;
                detune = centered * mDetuneCents;
            }

            float ratio = std::pow(2.0f, detune / 1200.0f);
            mVoices[i]->setFrequency(mBaseFrequency * ratio);
        }
    }

    void UnisonOscillator::setDetune(float cents)
    {
        mDetuneCents = cents;
        setFrequency(mBaseFrequency);
    }

    void UnisonOscillator::setPhase(float phase)
    {
        for (auto& voice : mVoices)
            voice->setPhase(phase);
    }

    void UnisonOscillator::reset()
    {
        for (auto& voice : mVoices)
            voice->reset();
    }

}
