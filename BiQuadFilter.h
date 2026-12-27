#pragma once
#include <cmath>
#include "CoeffSmoothing.h"

enum filterType {
    LOWPASS, 
    LOWSHELF, 
    PEAK, 
    HIGHSHELF,
    HIGHPASS
};

#define num_coeffs 3
constexpr float PI = 3.14159265358979323846f;
/*
Parameter smoothing instead of coefficient smoothing is implemented using the CoeffSmoothing class to avoid abrupt changes in filter coefficients. 
*/

class BiQuadFilter
{
    public:
        BiQuadFilter() : sampleRate_(48000.0f) {
            Init(sampleRate_,LOWPASS);
        };
        BiQuadFilter(float sampleRate) : sampleRate_(sampleRate) {
            Init(sampleRate_,LOWPASS);
        };
        ~BiQuadFilter(){};
        
        void Init(float sampleRate, filterType type){
            currentFilterType_ = type;
            sampleRate_ = sampleRate; // Initialisere til fladt filter
            updateCounter=0;
            updateRate_ = sampleRate_ / samplesPrUpdate_; // Number of samples between coefficient updates
            x1_ = x2_ = y1_ = y2_ = 0.0;
            a[0] = 1.0;
            b[0] = 1.0;
            //a_target[0] = 1.0;
            //b_target[0] = 1.0;
            for (int i = 1; i < num_coeffs; i++) {
                a[i] = 0.0;
                b[i] = 0.0;
                //coeffSmootherA[i].Init(sampleRate_);
                //coeffSmootherB[i].Init(sampleRate_);
            }
            //updateRate_ = sampleRate_ / samplesPrUpdate_;
            // Init af smoothing... Virker fint uden. Blot langsommere smoothing
            gainSmoother_.Init(updateRate_);
            freqSmoother_.Init(updateRate_);
            qSmoother_.Init(updateRate_);
        };

        void setBiquadParams(float gain, float frequency, float q){
            targetGain_=gain;
            targetFreq_=frequency;
            targetQ_=q;
        }

        float Process(float input){
            //updateCounter++;
            if(updateCounter >= samplesPrUpdate_) { //if((updateCounter >= samplesPrUpdate_) && (updateCounter % samplesPrUpdate_ == 0)) {
                // Update coefficients here if needed
                updateFilterCoefficients(); // Call the function to update coefficients
                updateCounter = 0;
            }
            
            float output = b[0] * input + b[1] * x1_ + b[2] * x2_ - a[1] * y1_ - a[2] * y2_;
            x2_ = x1_;
            x1_ = input;
            y2_ = y1_;
            y1_ = output;
            updateCounter++;
            return output;
        };
        void updateFilterCoefficients(){
            float smoothedGain = gainSmoother_.Process(targetGain_);
            float smoothedFreq = freqSmoother_.Process(targetFreq_);
            float smoothedQ = qSmoother_.Process(targetQ_);
            switch (currentFilterType_) {
                case LOWPASS:
                    calcLowPassCoeffs(smoothedFreq, smoothedQ, smoothedGain);
                    break;
                case HIGHPASS:
                    calcHighPassCoeffs(smoothedFreq, smoothedQ, smoothedGain);
                    break;
                case PEAK:
                    calcPeakingCoeffs(smoothedFreq, smoothedQ, smoothedGain);
                    break;
                case LOWSHELF:
                    calcLowShelfCoeffs(smoothedFreq, smoothedQ, smoothedGain);
                    break;
                case HIGHSHELF:
                    calcHighShelfCoeffs(smoothedFreq, smoothedQ, smoothedGain);
                    break;
            }    
        }
        void calcLowPassCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sinf(w0) / (2.0 * Q);
            float cos_w0 = cosf(w0);
            //float A = pow(10.0, gain / 40.0);

            b[0] = (1.0 - cos_w0) / 2.0;
            b[1] = 1.0 - cos_w0;
            b[2] = (1.0 - cos_w0) / 2.0;
            a[0] = 1.0 + alpha;
            a[1] = -2.0 * cos_w0;
            a[2] = 1.0 - alpha;

            float a_0_inv = 1/a[0]; // Store the original a[0] value for normalization
            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b[i] *= a_0_inv;
                a[i] *= a_0_inv;
            }
        };
        void calcHighPassCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sinf(w0) / (2.0 * Q);
            float cos_w0 = cosf(w0);
            //float A = pow(10.0, gain / 40.0);

            b[0] = (1.0 + cos_w0) / 2.0;
            b[1] = -(1.0 + cos_w0);
            b[2] = (1.0 + cos_w0) / 2.0;
            a[0] = 1.0 + alpha;
            a[1] = -2.0 * cos_w0;
            a[2] = 1.0 - alpha;

            float a_0_inv = 1/a[0]; // Store the inverse of a[0] for normalization
            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b[i] *= a_0_inv;
                a[i] *= a_0_inv;
            }
        };
        void calcPeakingCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sinf(w0) / (2.0 * Q);
            float cos_w0 = cosf(w0);
            float A = powf(10.0, gain / 40.0);

            b[0] = 1.0 + alpha * A;
			b[1] = -2.0 * cos_w0;
			b[2] = 1.0 - alpha * A;
			a[0] = 1.0 + alpha / A;
			a[1] = -2.0 * cos_w0;
			a[2] = 1.0 - alpha / A;

            float a_0_inv = 1/a[0]; // Store the inverse of a[0] for normalization
            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b[i] *= a_0_inv;
                a[i] *= a_0_inv;
            }
        };
        void calcLowShelfCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sinf(w0) / (2.0 * Q);
            float cos_w0 = cosf(w0);
            float A = powf(10.0, gain / 40.0);
            float sqrtA = sqrt(A);

            b[0] = A * ((A + 1.0) - (A - 1.0) * cos_w0 + 2.0 * sqrtA * alpha);
            b[1] = 2.0 * A * ((A - 1.0) - (A + 1.0) * cos_w0);
            b[2] = A * ((A + 1.0) - (A - 1.0) * cos_w0 - 2.0 * sqrtA * alpha);
            a[0] = (A + 1.0) + (A - 1.0) * cos_w0 + 2.0 * sqrtA * alpha;
            a[1] = -2.0 * ((A - 1.0) + (A + 1.0) * cos_w0);
            a[2] = (A + 1.0) + (A - 1.0) * cos_w0 - 2.0 * sqrtA * alpha;

            float a_0_inv = 1/a[0]; // Store the inverse of a[0] for normalization
            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b[i] *= a_0_inv;
                a[i] *= a_0_inv;
            }
        };
        void calcHighShelfCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sin(w0) / (2.0 * Q);
            float cos_w0 = cos(w0);
            float A = powf(10.0, gain / 40.0);
            float sqrtA = sqrt(A);

            b[0] = A * ((A + 1.0) + (A - 1.0) * cos_w0 + 2.0 * sqrtA * alpha);
            b[1] = -2.0 * A * ((A - 1.0) + (A + 1.0) * cos_w0);
            b[2] = A * ((A + 1.0) + (A - 1.0) * cos_w0 - 2.0 * sqrtA * alpha);
            a[0] = (A + 1.0) - (A - 1.0) * cos_w0 + 2.0 * sqrtA * alpha;
            a[1] = 2.0 * ((A - 1.0) - (A + 1.0) * cos_w0);
            a[2] = (A + 1.0) - (A - 1.0) * cos_w0 - 2.0 * sqrtA * alpha;

            float a_0_inv = 1/a[0]; // Store the inverse of a[0] for normalization
            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b[i] *= a_0_inv;
                a[i] *= a_0_inv;
            }
        };
        
    private:
        float targetQ_=1.0f;
        float targetFreq_=1000.0f;
        float targetGain_=0.0f;

        float sampleRate_;
        int samplesPrUpdate_ = 16; // Number of samples between coefficient updates
        int updateRate_ = sampleRate_ / 16; // Number of samples between coefficient updates
        int updateCounter=0;
        filterType currentFilterType_ = LOWPASS;

        float x1_;
        float x2_;
        float y1_;
        float y2_;
        CoeffSmoothing gainSmoother_;
        CoeffSmoothing freqSmoother_;
        CoeffSmoothing qSmoother_;
        float a[num_coeffs];
        float b[num_coeffs];
        //float a_target[num_coeffs];
        //float b_target[num_coeffs];
};