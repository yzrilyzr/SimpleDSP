#pragma once
#include "DSP.h"

namespace yzrilyzr_dsp {
EBCLASS(PWM) {
   public:
    static u_sample pwm(u_sample x, u_sample width, u_sample rise, u_sample fall, u_sample delay);
};
}  // namespace yzrilyzr_dsp