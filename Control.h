#pragma once

#include "SwellFilter.h"
#include "daisy_pod.h"

using namespace daisy;

class Control
{
public:
    Control(SwellFilter *filterLeft, SwellFilter *filterRight, DaisyPod *hw);
    virtual ~Control();

private:
    SwellFilter *m_filterLeft;
    SwellFilter *m_filterRight;
    DaisyPod *m_hw;
};