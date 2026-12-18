#include <cmath>
#include "CoeffSmoothing.h"

#define num_coeffs 3
constexpr float PI = 3.14159265358979323846f;

class BiQuadFilter
{
    public:
        BiQuadFilter();
        ~BiQuadFilter();
        void Init(float sampleRate){
            sampleRate_ = sampleRate; // Initialisere til fladt filter
            x1_ = x2_ = y1_ = y2_ = 0.0;
            a[0] = 1.0;
            b[0] = 1.0;
            for (int i = 1; i < num_coeffs; i++) {
                a[i] = 0.0;
                b[i] = 0.0;
                coeffSmootherA[i].Init(sampleRate_);
                coeffSmootherB[i].Init(sampleRate_);
            }
        };
        float Process(float input){
            for(int i = 0; i < num_coeffs; i++) { // Smooth the coefficients using CoeffSmoothing
                a[i] = coeffSmootherA[i].Process(a_target[i]);
                b[i] = coeffSmootherB[i].Process(b_target[i]);
            }

            float output = b[0] * input + b[1] * x1_ + b[2] * x2_ - a[1] * y1_ - a[2] * y2_;
            x2_ = x1_;
            x1_ = input;
            y2_ = y1_;
            y1_ = output;
            return output;
        };
        void calcLowPassCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sin(w0) / (2.0 * Q);
            float cos_w0 = cos(w0);
            //float A = pow(10.0, gain / 40.0);

            b_target[0] = (1.0 - cos_w0) / 2.0;
            b_target[1] = 1.0 - cos_w0;
            b_target[2] = (1.0 - cos_w0) / 2.0;
            a_target[0] = 1.0 + alpha;
            a_target[1] = -2.0 * cos_w0;
            a_target[2] = 1.0 - alpha;

            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b_target[i] /= a_target[0];
                a_target[i] /= a_target[0];
            }
        };
        void calcHighPassCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sin(w0) / (2.0 * Q);
            float cos_w0 = cos(w0);
            //float A = pow(10.0, gain / 40.0);

            b_target[0] = (1.0 + cos_w0) / 2.0;
            b_target[1] = -(1.0 + cos_w0);
            b_target[2] = (1.0 + cos_w0) / 2.0;
            a_target[0] = 1.0 + alpha;
            a_target[1] = -2.0 * cos_w0;
            a_target[2] = 1.0 - alpha;

            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b_target[i] /= a_target[0];
                a_target[i] /= a_target[0];
            }
        };
        void calcPeakingCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sin(w0) / (2.0 * Q);
            float cos_w0 = cos(w0);
            float A = pow(10.0, gain / 40.0);

            b_target[0] = 1.0 + alpha * A;
			b_target[1] = -2.0 * cos_w0;
			b_target[2] = 1.0 - alpha * A;
			a_target[0] = 1.0 + alpha / A;
			a_target[1] = -2.0 * cos_w0;
			a_target[2] = 1.0 - alpha / A;

            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b_target[i] /= a_target[0];
                a_target[i] /= a_target[0];
            }
        };
        void calcLowShelfCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sin(w0) / (2.0 * Q);
            float cos_w0 = cos(w0);
            float A = pow(10.0, gain / 40.0);

            b_target[0] = A * ((A + 1.0) - (A - 1.0) * cos_w0 + 2.0 * sqrt(A) * alpha);
            b_target[1] = 2.0 * A * ((A - 1.0) - (A + 1.0) * cos_w0);
            b_target[2] = A * ((A + 1.0) - (A - 1.0) * cos_w0 - 2.0 * sqrt(A) * alpha);
            a_target[0] = (A + 1.0) + (A - 1.0) * cos_w0 + 2.0 * sqrt(A) * alpha;
            a_target[1] = -2.0 * ((A - 1.0) + (A + 1.0) * cos_w0);
            a_target[2] = (A + 1.0) + (A - 1.0) * cos_w0 - 2.0 * sqrt(A) * alpha;

            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b_target[i] /= a_target[0];
                a_target[i] /= a_target[0];
            }
        };
        void calcHighShelfCoeffs(float freq, float Q, float gain){
            float w0 = 2.0 * PI * freq / sampleRate_;
            float alpha = sin(w0) / (2.0 * Q);
            float cos_w0 = cos(w0);
            float A = pow(10.0, gain / 40.0);

            b_target[0] = A * ((A + 1.0) + (A - 1.0) * cos_w0 + 2.0 * sqrt(A) * alpha);
            b_target[1] = -2.0 * A * ((A - 1.0) + (A + 1.0) * cos_w0);
            b_target[2] = A * ((A + 1.0) + (A - 1.0) * cos_w0 - 2.0 * sqrt(A) * alpha);
            a_target[0] = (A + 1.0) + (A - 1.0) * cos_w0 + 2.0 * sqrt(A) * alpha;
            a_target[1] = -2.0 * ((A - 1.0) + (A + 1.0) * cos_w0);
            a_target[2] = (A + 1.0) + (A - 1.0) * cos_w0 - 2.0 * sqrt(A) * alpha;

            // Normalize coefficients
            for (int i = 0; i < 3; i++) {
                b_target[i] /= a_target[0];
                a_target[i] /= a_target[0];
            }
        };
private:
        float sampleRate_;
        float x1_;
        float x2_;
        float y1_;
        float y2_;
        CoeffSmoothing coeffSmootherA[num_coeffs];
        CoeffSmoothing coeffSmootherB[num_coeffs];
        float a[num_coeffs];
        float b[num_coeffs];
        float a_target[num_coeffs];
        float b_target[num_coeffs];
};