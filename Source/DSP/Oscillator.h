#pragma once
namespace DSP
{
    class Oscillator
    {
    public:
        virtual ~Oscillator() = default;

        // Generate next sample
        virtual float processSample() = 0;
<<<<<<< HEAD

        // Set frequency in Hz
        virtual void setFrequency(float frequencyHz) = 0;

        // Set phase (0.0 to 1.0)
        virtual void setPhase(float phase) = 0;

=======
        
        // Set frequency in Hz
        virtual void setFrequency(float frequencyHz) = 0;
        
        // Set phase (0.0 to 1.0)
        virtual void setPhase(float phase) = 0;
        
>>>>>>> df0e1ea7c509191270f91724b4d7eac10e567f31
        // Reset oscillator state
        virtual void reset() = 0;
    };

}