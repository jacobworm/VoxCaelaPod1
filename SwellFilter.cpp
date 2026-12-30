#include "SwellFilter.h"



SwellFilter::SwellFilter(float sampleRate)
{
    sampleRate_ = sampleRate;
}

SwellFilter::~SwellFilter() {}

void SwellFilter::Init(float sampleRate)
{
    sampleRate_ = sampleRate;
    for (int i = 0; i < Num_Bands; i++)
    {
        if (i==0){
            m_BiquadFilter[i].Init(sampleRate_,HIGHPASS);
        } 
           
        else if (i==1){
            m_BiquadFilter[i].Init(sampleRate_,LOWSHELF);    
        }
        else if (i==(Num_Bands-2)){
            m_BiquadFilter[i].Init(sampleRate_,HIGHSHELF);
        }            
        else if (i==(Num_Bands-1)){
            m_BiquadFilter[i].Init(sampleRate,LOWPASS);
        }            
        else {
            m_BiquadFilter[i].Init(sampleRate,PEAK);
        }
    }
    for (int i = 0; i < Num_Bands; i++){
        setBiquadParameter(i);
    }
    
    // for (int i = 0; i < Num_Bands; i++)
    // {
    //     updateFilterCoefficients(i);
    // }
}
float SwellFilter::Process(float input)
{
    float sample = input;
    float gain_dB = gainSmoother_.Process((1-pedalControl_) * gain_range_dB);
    float gain_lin = pow(10,(gain_dB*0.05));

    for (int i = 0; i < Num_Bands; i++) // Process input trough cascaded biquad filters
    {
        sample = m_BiquadFilter[i].Process(sample);
    }
    float output = sample * gain_lin;
    return output;
} 
void SwellFilter::setBandParameter(int band, BiquadParameter param, float value)
    {   
        bool update = false;         
        if (band >= 0 && band < Num_Bands)
        {
            switch(param)
            {
                case GAIN:
                    if (m_SwellFilterParams[band].gain != value) {
                        m_SwellFilterParams[band].gain = value;
                        if (m_SwellFilterParams[band].gain > MAX_GAIN)
                            m_SwellFilterParams[band].gain = MAX_GAIN;
                        if (m_SwellFilterParams[band].gain < MIN_GAIN)
                            m_SwellFilterParams[band].gain = MIN_GAIN;
                        update = true;
                    }
                    break;
                case FREQ:
                    if (m_SwellFilterParams[band].freq != value) {
                        m_SwellFilterParams[band].freq = value;
                        if (m_SwellFilterParams[band].freq > MAX_FREQ)
                            m_SwellFilterParams[band].freq = MAX_FREQ;
                        if (m_SwellFilterParams[band].freq < MIN_FREQ)
                            m_SwellFilterParams[band].freq = MIN_FREQ;
                        update = true;
                    }
                    break;
                case Q:
                    if (m_SwellFilterParams[band].Q != value) {
                        m_SwellFilterParams[band].Q = value;
                        if (m_SwellFilterParams[band].Q > MAX_Q)
                            m_SwellFilterParams[band].Q = MAX_Q;
                        if (m_SwellFilterParams[band].Q < MIN_Q)
                            m_SwellFilterParams[band].Q = MIN_Q;
                        update = true;
                    }
                    break;
                case G_RANGE:
                    if (m_SwellFilterParams[band].g_range != value) {
                        m_SwellFilterParams[band].g_range = value;
                        if (m_SwellFilterParams[band].g_range > MAX_G_RANGE)
                            m_SwellFilterParams[band].g_range = MAX_G_RANGE;
                        if (m_SwellFilterParams[band].g_range < MIN_G_RANGE)
                            m_SwellFilterParams[band].g_range = MIN_G_RANGE;
                        update = true;
                    }
                    break;
                case F_RANGE:
                    if (m_SwellFilterParams[band].f_range != value) {
                        m_SwellFilterParams[band].f_range = value;
                        if (m_SwellFilterParams[band].f_range > MAX_F_RANGE)
                            m_SwellFilterParams[band].f_range = MAX_F_RANGE;
                        if (m_SwellFilterParams[band].f_range < MIN_F_RANGE)
                            m_SwellFilterParams[band].f_range = MIN_F_RANGE;
                        update = true;
                    }
                    break;
                case Q_RANGE:
                    if (m_SwellFilterParams[band].q_range != value) {
                        m_SwellFilterParams[band].q_range = value;
                        if (m_SwellFilterParams[band].q_range > MAX_Q_RANGE)
                            m_SwellFilterParams[band].q_range = MAX_Q_RANGE;
                        if (m_SwellFilterParams[band].q_range < MIN_Q_RANGE)
                            m_SwellFilterParams[band].q_range = MIN_Q_RANGE;
                        update = true;
                    }
                    break;
            }
            setBiquadParameter(band);
            // if (update) {
            //     updateFilterCoefficients(band);
            //     update = false; // Reset update flag
            // }
        }
    }
void SwellFilter::setBandParameters(int band, SwellFilterParams params){
    validateFilterParameters(params);    
    m_SwellFilterParams[band]=params;
    setBiquadParameter(band);    
}

void SwellFilter::validateFilterParameters(SwellFilterParams& params) {
    if (params.gain > MAX_GAIN)
		params.gain = MAX_GAIN;
	if (params.gain < MIN_GAIN)
		params.gain = MIN_GAIN;
	if (params.freq > MAX_FREQ)
		params.freq = MAX_FREQ;
	if (params.freq < MIN_FREQ)
		params.freq = MIN_FREQ;
	if (params.Q > MAX_Q)
		params.Q = MAX_Q;
	if (params.Q < MIN_Q)
		params.Q = MIN_Q;
}

void SwellFilter::setPedalControl(float value) {
    if (value != pedalControl_) { // Only update if the value has changed
        pedalControl_ = value;
        for (int i = 0; i < Num_Bands; i++) { // Update filter coefficients for all bands affected by pedal control
            if(m_SwellFilterParams[i].f_range != 0.0f || m_SwellFilterParams[i].q_range != 0.0f || m_SwellFilterParams[i].g_range != 0.0f)
            {
                setBiquadParameter(i);
            }
        }
        // for (int i = 0; i < Num_Bands; i++) { // Update filter coefficients for all bands affected by pedal control
        //     if(m_SwellFilterParams[i].f_range != 0.0f || m_SwellFilterParams[i].q_range != 0.0f || m_SwellFilterParams[i].g_range != 0.0f)
        //     {
        //         updateFilterCoefficients(i);
        //     }
        // }
    }
}

float SwellFilter::getPedalControl() {
    return pedalControl_;
}

void SwellFilter::setGainRange_dB(float gain){
    gain_range_dB = gain;
    if (gain_range_dB > MAX_GAIN)
        gain_range_dB = MAX_GAIN;
    if (gain_range_dB < MIN_GAIN)
        gain_range_dB = MIN_GAIN;
}

float SwellFilter::getGainRange_dB(){
    return gain_range_dB;
}

void SwellFilter::setBiquadParameter(int band){ // Sets parameters for Biquads including pedalControl modulation
    SwellFilterParams swellTempParam = m_SwellFilterParams[band];

    swellTempParam.freq = swellTempParam.freq*pow(2.0f, swellTempParam.f_range*(1.0f - pedalControl_)); // range value is in octaves.
    swellTempParam.Q += swellTempParam.q_range*(1.0f - pedalControl_);
    swellTempParam.gain += swellTempParam.g_range*(1.0f - pedalControl_); //swellTempParam modulated with pedalcontrol.

    validateFilterParameters(swellTempParam); // Limits parameters that are pushed out of bounds by pedal control modulation.

    m_BiquadFilter[band].setBiquadParams(swellTempParam.gain,swellTempParam.freq,swellTempParam.Q);
}
float SwellFilter::getBandParameter(int band, BiquadParameter param) {
    if (band >= 0 && band < Num_Bands) {
        switch (param) {
            case FREQ:
                return m_SwellFilterParams[band].freq;
            case Q:
                return m_SwellFilterParams[band].Q;
            case GAIN:
                return m_SwellFilterParams[band].gain;
            case F_RANGE:
                return m_SwellFilterParams[band].f_range;
            case Q_RANGE:
                return m_SwellFilterParams[band].q_range;
            case G_RANGE:
                return m_SwellFilterParams[band].g_range;
            default:
                return 0.0f; // Invalid parameter
        }
    }
    return 0.0f; // Invalid band
}

SwellFilterParams SwellFilter::getBandParameters(int band) {
    if (band >= 0 && band < Num_Bands) {
        return m_SwellFilterParams[band];
    }
    return { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }; // Invalid band
}
