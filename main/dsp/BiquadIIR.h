#pragma once
#include "DSP.h"
#include "FilterPassType.h"
#include "RingBuffer.h"
#include "array/Array.hpp"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(BiquadIIR, public DSP) {
   public:
    yzrilyzr_array::DoubleArray aCoeff;
    yzrilyzr_array::DoubleArray bCoeff;
    yzrilyzr_array::Array<u_sp<RingBufferSample>> input;
    yzrilyzr_array::Array<u_sp<RingBufferSample>> output;
    u_sample q = 1;
    u_freq freq = 1000;
    u_sample gain = 0;
    int type = 0;
    int order = 2;
    BiquadIIR();
    BiquadIIR(u_freq freq, u_sample q, u_sample gain, yzrilyzr_dsp::FilterPassType type, int order);
    u_sample procDsp(u_sample v) override;
    void init(u_sample_rate sampleRate) override;
    void resetMemory() override;
    DSPPtr newInstance() override;
    void cloneParam(DSP * obj1) override;
    yzrilyzr_lang::String toString() const override;
    void onRegisterParam() override;
    U_CLASS_INFO(BiquadIIR)
};
}  // namespace yzrilyzr_dsp