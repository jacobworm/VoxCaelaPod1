#pragma once
#include "daisy_pod.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

class SwellPedalInput
{
public:
    SwellPedalInput(AnalogControl *swellPedal):m_swellPedal(swellPedal){}
    ~SwellPedalInput(){};
    float updatePedalValue() {
        // Get the current value of the swell pedal input and normalize it to a range of 0.0 to 1.0
        // Called once per audio callback to update the pedal value
        float rawValue = m_swellPedal->Process();
        if (rawValue > 0.998){
            rawValue=1.0f;
        }
        float span = m_adcMax - m_adcMin;
        if (span > 0.01f) { // Avoid division by zero and ensure a valid range
            float normalizedValue = (rawValue - m_adcMin) / span;
            m_pedalValue = (normalizedValue < 0.0f) ? 0.0f
                           : (normalizedValue > 1.0f) ? 1.0f
                                                      : normalizedValue;
        } else {
            m_pedalValue = 1.0f;
        }
        return m_pedalValue;
    }
    float getPedalValue() const {
        return m_pedalValue;
    }
    void calibratePedal(){
        // Callibrate the pedal input to get the min and max values
        float minValue = 1.0f;
        float maxValue = 0.0f;
        for (int i = 0; i < 800; i++) {
            float value = m_swellPedal->Value(); // Does not call process as it is called by the audio callback with the correct rate for the internal filtering.
            if (value < minValue) {
                minValue = value;
            }
            if (value > maxValue) {
                maxValue = value;
            }
            System::Delay(10); // Delay for 10 ms between readings
        }
        m_adcMin = minValue;
        m_adcMax = maxValue;
    };
    float getMin(){
        return m_adcMin;
    }
    float getMax(){
        return m_adcMax;
    }
    void setMin(float newMin){
        if(newMin<=1.0f || newMin<=0.0f){
            m_adcMin = newMin;
        }
    }
    void setMax(float newMax){
        if(newMax<=1.0f || newMax<=0.0f){
            m_adcMax = newMax;
        }
    }
private:
    float m_adcMin = 0.0f;
    float m_adcMax = 1.0f;
    float m_pedalValue = 0.0f;
    //DaisyPod *hw;
    AnalogControl *m_swellPedal;
};