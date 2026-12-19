#include "Control.h"
#include <cmath>

const float FREQ_INCREASE_FACTOR = std::pow(2.0f, 0.5f / 12.0f); // factor for half a semitone increase
const float FREQ_DECREASE_FACTOR = std::pow(2.0f, -0.5f / 12.0f); // factor for half a semitone decrease

Control::Control(SwellFilter *filterLeft, SwellFilter *filterRight, DaisyPod *hw)
    : m_filterLeft(filterLeft), m_filterRight(filterRight), m_hw(hw) {}

Control::~Control() {} 

void Control::setBand() {
    m_band++;
    if (m_band >= Num_Bands) {
        m_band = 0;
    }
}
void Control::setParameter() {
    switch (m_param) {
        case Q_RANGE:
            m_param = GAIN;
            break;
        case GAIN:
            m_param = FREQ;
            break;
        case FREQ:
            m_param = Q;
            break;        
        case Q:
            m_param = F_RANGE;
            break;
        case F_RANGE:
            m_param = G_RANGE;
            break;
        case G_RANGE:
            m_param = Q_RANGE;
            break;
        
        default:
            m_param = FREQ; // Default to FREQ if somehow an invalid parameter is selected
            break;
    }
}
void Control::increaseParameterValue(){
    float currentValue = m_filterLeft->getBandParameter(m_band, m_param);
    float newValue = currentValue;

    switch (m_param) {
        case FREQ:
            newValue *= FREQ_INCREASE_FACTOR; // Increase frequency by the factor
            break;
        case Q:
            newValue += 0.1f; // Increase Q by 0.1
            break;
        case GAIN:
            newValue += 0.1f; // Increase gain by 0.5 dB
            break;
        case F_RANGE:
            newValue += 0.1f; // Increase frequency range by 0.1 octaves
            break;
        case Q_RANGE:
            newValue += 0.1f; // Increase Q range by 0.1
            break;
        case G_RANGE:
            newValue += 0.f; // Increase gain range by 0.5 dB
            break;
    }

    m_filterLeft->setBandParameter(m_band, m_param, newValue);
    m_filterRight->setBandParameter(m_band, m_param, newValue);
}
void Control::decreaseParameterValue(){
    float currentValue = m_filterLeft->getBandParameter(m_band, m_param);
    float newValue = currentValue;

    switch (m_param) {
        case FREQ:
            newValue *= FREQ_DECREASE_FACTOR; // Decrease frequency by the factor
            break;
        case Q:
            newValue -= 0.1f; // Decrease Q by 0.1
            break;
        case GAIN:
            newValue -= 0.1f; // Decrease gain by 0.5 dB
            break;
        case F_RANGE:
            newValue -= 0.1f; // Decrease frequency range by 0.1 octaves
            break;
        case Q_RANGE:
            newValue -= 0.1f; // Decrease Q range by 0.1
            break;
        case G_RANGE:
            newValue -= 0.f; // Decrease gain range by 0.5 dB
            break;
    }

    m_filterLeft->setBandParameter(m_band, m_param, newValue);
    m_filterRight->setBandParameter(m_band, m_param, newValue);
}
void Control::printParameters() const {
    for (int band = 0; band < Num_Bands; ++band) {
        SwellFilterParams params = m_filterLeft->getBandParameters(band);
        //m_hw->seed.PrintLine("Band %d:", band);
        m_hw->seed.PrintLine("Gain: %.2f dB, Freq: %.2f Hz, Q: %.2f, Gain Range: %.2f dB, Freq Range: %.2f octaves, Q Range: %.2f", 
            params.gain, params.freq, params.Q, params.g_range, params.f_range, params.q_range);
    }
}