#include "Control.h"
#include <cmath>

const float FREQ_INCREASE_FACTOR = std::pow(2.0f, 0.5f / 12.0f); // factor for half a semitone increase
const float FREQ_DECREASE_FACTOR = std::pow(2.0f, -0.5f / 12.0f); // factor for half a semitone decrease

Control::Control(SwellFilter *filterLeft, SwellFilter *filterRight, DaisyPod *hw)
    : m_filterLeft(filterLeft), m_filterRight(filterRight), m_hw(hw) {}

Control::~Control() {} 

void Control::setBand() {
    m_band++;
    if (m_band >= Num_Bands + 1) { //Num_Bands + 1 used to access overall gain parameter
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
            m_param = G_RANGE;
            break;
        case G_RANGE:
            m_param = F_RANGE;
            break;
        case F_RANGE:
            m_param = Q_RANGE;
            break;        
        default:
            m_param = FREQ; // Default to FREQ if somehow an invalid parameter is selected
            break;
    }
}
void Control::increaseParameterValue(){
    if(m_band<Num_Bands){
        float currentValue = m_filterLeft->getBandParameter(m_band, m_param);
        float newValue = currentValue;

        switch (m_param) {
            case GAIN:
                newValue += 0.1f; // Increase gain by 0.5 dB
                break;
            case FREQ:
                newValue *= FREQ_INCREASE_FACTOR; // Increase frequency by the factor
                break;
            case Q:
                newValue += 0.1f; // Increase Q by 0.1
                break;
            case G_RANGE:
                newValue += 0.1f; // Increase gain range by 0.1 dB
                break;
            case F_RANGE:
                newValue += 0.1f; // Increase frequency range by 0.1 octaves
                break;
            case Q_RANGE:
                newValue += 0.1f; // Increase Q range by 0.1
                break;    
        }

        m_filterLeft->setBandParameter(m_band, m_param, newValue);
        m_filterRight->setBandParameter(m_band, m_param, newValue);
        }
    else if (m_band == Num_Bands){ // Setting overall gain range
        float gainRange = m_filterLeft->getGainRange_dB();
        gainRange += 0.1f;
        m_filterLeft->setGainRange_dB(gainRange);
        m_filterRight->setGainRange_dB(gainRange);
    }
        
}
void Control::decreaseParameterValue(){
    if(m_band<Num_Bands){
        float currentValue = m_filterLeft->getBandParameter(m_band, m_param);
        float newValue = currentValue;

        switch (m_param) {
            case GAIN:
                newValue -= 0.1f; // Decrease gain by 0.5 dB
                break;
            case FREQ:
                newValue *= FREQ_DECREASE_FACTOR; // Decrease frequency by the factor
                break;
            case Q:
                newValue -= 0.1f; // Decrease Q by 0.1
                break;
            case G_RANGE:
                newValue -= 0.1f; // Decrease gain range by 0.5 dB
                break;
            case F_RANGE:
                newValue -= 0.1f; // Decrease frequency range by 0.1 octaves
                break;
            case Q_RANGE:
                newValue -= 0.1f; // Decrease Q range by 0.1
                break;
        }

        m_filterLeft->setBandParameter(m_band, m_param, newValue);
        m_filterRight->setBandParameter(m_band, m_param, newValue);
    }
    else if (m_band == Num_Bands){ // Setting overall gain range
        float gainRange = m_filterLeft->getGainRange_dB();
        gainRange -= 0.1f;
        m_filterLeft->setGainRange_dB(gainRange);
        m_filterRight->setGainRange_dB(gainRange);
    }
}
void Control::printParameters() const {
    for (int band = 0; band < Num_Bands; ++band) {
        SwellFilterParams params = m_filterLeft->getBandParameters(band);
        //m_hw->seed.PrintLine("Band %d:", band);
        m_hw->seed.PrintLine("Gain: %.2f dB, Freq: %.2f Hz, Q: %.2f, Gain Range: %.2f dB, Freq Range: %.2f octaves, Q Range: %.2f", 
            params.gain, params.freq, params.Q, params.g_range, params.f_range, params.q_range);
    }
    float gainRange = m_filterLeft->getGainRange_dB();
    m_hw->seed.PrintLine("Gain range: %.2f dB", gainRange);

    const char* paramName;
    switch (m_param) {
        case GAIN:
            paramName = "Gain";
            break;
        case FREQ:
            paramName = "Frequency";
            break;
        case Q:            
            paramName = "Q";
            break;
        case G_RANGE:
            paramName = "Gain Range";
            break;
        case F_RANGE:
            paramName = "Frequency Range";
            break;
        case Q_RANGE:
            paramName = "Q Range";
            break;
        default:
            paramName = "Unknown";
            break;
    }
    const char* bandType = 
    (m_band == 0) ? "High pass" : 
    (m_band == 1) ? "Low shelving" : 
    (m_band == 2) ? "Peak 1" : 
    (m_band == 3) ? "Peak 2" : 
    (m_band == 4) ? "Peak 3" : 
    (m_band == 5) ? "High shelving" : 
    (m_band == 6) ? "Low pass" :
    (m_band == 7) ? "Overall gain range" : 
    "Unknown";
    if(m_band<Num_Bands){
        m_hw->seed.PrintLine("Current Band: %d %s, Current Parameter: %s", m_band, bandType, paramName);
    }
    else{
        m_hw->seed.PrintLine("Current Parameter: %s", bandType);
    }
    
    float pedalControl = m_filterLeft->getPedalControl();
    //float pedalControl = m_filterLeft->getPedalControl();
    m_hw->seed.PrintLine("Swell control: " FLT_FMT3, FLT_VAR3(pedalControl)); // For printing floats. 

    //m_hw->seed.PrintLine("Swell control: %d", pedalControl);
    //m_hw->seed.PrintLine("Current Band: %d, Current Parameter: %d", m_band, static_cast<int>(m_param));
    m_hw->seed.PrintLine("--------------------------------------------------");
}