#pragma once
#include "daisy_pod.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

class SwellPedalInput
{
public:
    SwellPedalInput(AnalogControl *pedalInput):m_pedalInput(pedalInput){}
    ~SwellPedalInput();
    float updatePedalValue() const {
        // Get the current value of the swell pedal input and normalize it to a range of 0.0 to 1.0
        float rawValue = m_pedalInput->Process();
        float m_pedalValue = (rawValue - m_adcMin) / (m_adcMax - m_adcMin);
        return m_pedalValue;
    }
    float getPedalValue() const {
        return m_pedalValue;
    }
    void callibratePedal(){
        // Callibrate the pedal input to get the min and max values
        float minValue = 1.0f;
        float maxValue = 0.0f;
        for (int i = 0; i < 800; i++) {
            float value = m_pedalInput->Process();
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
    
private:
    float m_adcMin = 0.0f;
    float m_adcMax = 1.0f;
    float m_pedalValue = 0.0f;
    DaisyPod *hw;
    AnalogControl *m_pedalInput;
};