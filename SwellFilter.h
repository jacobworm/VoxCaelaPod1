#pragma once

#define Num_Bands 7
#include "BiQuadFilter.h"

enum BiquadParameter {
    FREQ = 0,
    Q = 1,
    GAIN = 2,
    F_RANGE = 3,
    Q_RANGE = 4,
    G_RANGE = 5
};

#define MAX_FREQ		20000.0
#define MIN_FREQ        10.0
#define MAX_Q			20.0
#define MIN_Q        	1.0
#define MAX_GAIN 		18.0
#define MIN_GAIN 		-18.0
#define MAX_F_RANGE		2.0 // allowing for a frequency range of two octaves upwards
#define MIN_F_RANGE		-2.0 // allowing for a frequency range of two octaves downwards
#define MAX_Q_RANGE		4.0 
#define MIN_Q_RANGE		-4.0
#define MAX_G_RANGE		18.0
#define MIN_G_RANGE		-18.0

// enum BiquadType {
//     LOWPASS = 0,
//     HIGHPASS = 1,
//     PEAKING = 2,
//     LOWSHELF = 3,
//     HIGHSHELF = 4
// };

typedef struct _SwellFilterParams
{
    float freq;
    float Q;
    float gain;
    float f_range;
    float q_range;
    float g_range;
} SwellFilterParams;

class SwellFilter
{
    public:
        SwellFilter(float sampleRate);
        ~SwellFilter();

        void Init(float sampleRate);
        float Process(float input);
        void setPedalControl(float value);
        float getPedalControl();
        void setBandParameter(int band, BiquadParameter param, float value);
        void validateFilterParameters(SwellFilterParams& params);
        void updateFilterCoefficients(int band);
        float getBandParameter(int band, BiquadParameter param);
        SwellFilterParams getBandParameters(int band);

    private:
        float sampleRate_;
        float pedalControl_ = 1.0f; // Default value for pedal control (no effect)

        BiQuadFilter m_BiquadFilter[Num_Bands];

        SwellFilterParams m_SwellFilterParams[Num_Bands] = {
            { 20.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            { 200.0f, 1.0f, -2.0f, 0.0f, 0.0f, 0.0f },
            { 400.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            { 800.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            { 1600.0f, 1.0f, 6.0f, 0.0f, 0.0f, 0.0f },
            { 3200.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            { 5000.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f }
        };
};        