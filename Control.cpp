#include "Control.h"

Control::Control(SwellFilter *filterLeft, SwellFilter *filterRight, DaisyPod *hw)
    : m_filterLeft(filterLeft), m_filterRight(filterRight), m_hw(hw) {}