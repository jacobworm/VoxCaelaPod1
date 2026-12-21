#pragma once
#include <math.h>

// Smoothing class. For smoothing of data every sample, calcRate == sampleRate. Othewise, caldRate is the rate at which the smoothing is applied. For example, if smoothing every 16 samples, set calcRate = fs/16.
class CoeffSmoothing
{
    public:
        CoeffSmoothing() : calcRate_(48000.0f), tau_(0.02f) {
            setTau(tau_);
        };
        CoeffSmoothing(float calcRate): calcRate_(calcRate), tau_(0.02f), prevOutput_(0.0f) {
            setTau(tau_);
        };
        ~CoeffSmoothing(){};
        void Init(float calcRate){
            calcRate_ = calcRate;
            tau_ = 0.02f; // Default time constant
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
            smoothingFactor_ = 1.0f - expf(-1.0f / (tau_ * calcRate_));
        };
    private:
        float calcRate_;
        float tau_;
        float smoothingFactor_;
        float prevOutput_=0.0f;
};