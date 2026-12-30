#pragma once
#include "DSP.h"
#include "lang/Math.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(Capacitor, public DSP) {
   private:
    u_sample V0 = 0;
    u_sample F = 0;

   public:
    Capacitor() {}
    Capacitor(u_sample F) : F(F), V0(0) {}
    Capacitor(u_sample F, u_sample v0) : F(F), V0(v0) {}
    void setCapacity(u_sample f) { F = f; }
    u_sample procDsp(u_sample Vu) override {
        u_sample Vt = V0 + (Vu - V0) * ((u_sample)1.0 - yzrilyzr_lang::Math::exp((u_sample)-1.0 / F));
        V0 = Vt;
        return (u_sample)Vt;
    }
    void init(u_sample_rate sampleRate) override {}
    void resetMemory() override { V0 = 0; }
    DSPPtr newInstance() override { return mksp<Capacitor>(F, V0); }
    void cloneParam(DSP * obj1) override {
        if (auto other = U_INSTANCE_OF(Capacitor, obj1)) {
            F = other->F;
        }
    }
    U_CLASS_INFO(Capacitor)
};
}  // namespace yzrilyzr_dsp