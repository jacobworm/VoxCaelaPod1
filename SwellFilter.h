#pragma once
#include "BiQuadFilter.h"

#define Num_Bands 7


enum BiquadParameter {
    GAIN = 0,
    FREQ = 1,
    Q = 2,
    G_RANGE = 3,
    F_RANGE = 4,
    Q_RANGE = 5
};

#define MAX_FREQ		20000.0
#define MIN_FREQ        10.0
#define MAX_Q			20.0
#define MIN_Q        	0.2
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

struct SwellFilterParams
{
    float gain;
    float freq;
    float Q;
    float g_range;
    float f_range;
    float q_range;

    bool operator==(const SwellFilterParams& other)const{
		return 
        gain == other.gain &&
		freq == other.freq &&
        Q == other.Q &&
        g_range == other.g_range &&
        f_range == other.f_range &&
        q_range == other.q_range
		;
	}
    bool operator!=(const SwellFilterParams& other)const{
        return !(*this==other);
    }
};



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
        void setBandParameters(int band, SwellFilterParams param);
        void setBiquadParameter(int band);
        void validateFilterParameters(SwellFilterParams& params);
        //void updateFilterCoefficients(int band);
        float getBandParameter(int band, BiquadParameter param);
        void setGainRange_dB(float gain_dB);
        float getGainRange_dB();
        SwellFilterParams getBandParameters(int band);

    private:
        float sampleRate_;
        float pedalControl_ = 1.0f; // Default value for pedal control (no effect)
        
        float gain_range_dB = 0.0f;
        float gain_dB_target = 0.0f;
        float gain_lin_target = 1.0f;
        CoeffSmoothing gainSmoother_;
        
        BiQuadFilter m_BiquadFilter[Num_Bands];
        
        SwellFilterParams m_SwellFilterParams[Num_Bands] = {
            { 0.0f, 20.0f, 0.7071f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 200.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 400.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 800.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1600.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 3200.0f, 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 20000.0f, 0.7071f, 0.0f, 0.0f, 0.0f }
        };
};        