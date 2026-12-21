#pragma once
#include <math.h>

class CoeffSmoothing
{
    public:
        CoeffSmoothing() : sampleRate_(48000.0f), tau_(0.05f) {
            setTau(tau_);
        };
        CoeffSmoothing(float sampleRate): sampleRate_(sampleRate), tau_(0.05f), prevOutput_(0.0f) {
            setTau(tau_);
        };
        ~CoeffSmoothing(){};
        void Init(float sampleRate){
            sampleRate_ = sampleRate;
            tau_ = 0.05f; // Default time constant
            setTau(tau_);
            prevOutput_ = 0.0f; // Initialize previous output
        };
        float Process(float input){
            float output = smoothingFactor_ * input + (1.0f - smoothingFactor_) * prevOutput_;
            prevOutput_ = output;
            return output;
        };
        void setTau(float tau){
            tau_ = tau;
            smoothingFactor_ = 1.0f - exp(-1.0f / (tau_ * sampleRate_));
        };
    private:
        float sampleRate_;
        float tau_;
        float smoothingFactor_;
        float prevOutput_=0.0f;
};