#pragma once
#include "DSP.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(AmpMultiply, public DSP) {
   public:
    u_sample value = 1;
    AmpMultiply() = default;
    AmpMultiply(u_sample v) : value(v) {}
    u_sample procDsp(u_sample input) override { return input * value; }
    void init(u_sample_rate sampleRate) override {}
    void resetMemory() override {}
    DSPPtr newInstance() override { return mksp<AmpMultiply>(value); }
    void setValue(u_sample v) { value = v; }
    void cloneParam(DSP * obj1) override {
        if (auto other = U_INSTANCE_OF(AmpMultiply, obj1)) {
            value = other->value;
        }
    }
    U_CLASS_INFO(AmpMultiply)
    yzrilyzr_lang::String toString() const override;
    void onRegisterParam()override;
};
}  // namespace yzrilyzr_dsp