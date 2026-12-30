#pragma once

#include "SwellFilter.h"
#include "daisy_pod.h"
#include <array>

using namespace daisy;

class Control
{
public:
    Control(SwellFilter *filterLeft, SwellFilter *filterRight, DaisyPod *hw);
    virtual ~Control();
    void setBand();
    void setParameter();
    void increaseParameterValue();
    void decreaseParameterValue();
    int getCurrentBand() const { return m_band; }
    BiquadParameter getCurrentParameter() const { return m_param; }
    void printParameters() const;

private:
    SwellFilter *m_filterLeft;
    SwellFilter *m_filterRight;
    DaisyPod *m_hw;
    int m_band = 0;
    BiquadParameter m_param = GAIN;
    SwellFilterParams m_parameters;
};

