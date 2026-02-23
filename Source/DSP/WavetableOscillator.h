class WavetableBank;

class WavetableOscillator : public Oscillator
{
public:
    WavetableOscillator(WavetableBank* bank)
        : wavetableBank(bank) {
    }

    float processSample() override
    {
        const float* table = wavetableBank->getTable(wavetableIndex);
        int index = static_cast<int>(phase);

        float sample = table[index];

        phase += phaseIncrement;
        if (phase >= tableSize)
            phase -= tableSize;

        return sample;
    }

    void setFrequency(float freq) override
    {
        frequency = freq;
        phaseIncrement = freq * tableSize / sampleRate;
    }

    void setPhase(float newPhase) override
    {
        phase = newPhase * tableSize;
    }

    void reset() override
    {
        phase = 0.0f;
    }

    void setWavetable(int index)
    {
        wavetableIndex = index;
    }

    void prepare(float sr)
    {
        sampleRate = sr;
    }

private:
    WavetableBank* wavetableBank = nullptr;

    int wavetableIndex = 0;
    float phase = 0.0f;
    float phaseIncrement = 0.0f;
    float frequency = 440.0f;
    float sampleRate = 44100.0f;

    static constexpr int tableSize = 2048;
};
