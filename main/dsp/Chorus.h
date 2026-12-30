#pragma once
#include "BufferDelayer.h"
#include "DSP.h"
#include "Oscillator.h"
#include "RingBuffer.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(Chorus, public DSP) {
   private:
    RingBufferSample buffer;
    u_sample depthMul = 0;

   public:
    DSPPtr osc = nullptr;
    u_time_ms depthMs = 0;     // ms
    u_normal_01 wetRatio = 0;  //%
    u_normal_11 feedback = 0;  //%
    BufferDelayer::DelayFunction delayFunction = BufferDelayer::linearDelay;
    Chorus() = default;
    Chorus(u_freq rate, u_time_ms depthInMs, u_normal_01 wetRatio, u_normal_11 feedback) : Chorus(mksp<SineOscillator>(rate), depthInMs, wetRatio, feedback) {}
    Chorus(DSPPtr osc, u_time_ms depthInMs, u_normal_01 wetRatio, u_normal_11 feedback) : osc(osc), depthMs(depthInMs), wetRatio(wetRatio), feedback(feedback) {}
    u_sample procDsp(u_sample in) override {
        if (wetRatio == 0 || depthMs == 0) return in;
        u_sample delayIndex = depthMul * (1 + osc->procDsp(in));
        if (delayIndex <= 0) return in;
        u_sample delayed = delayFunction(buffer, delayIndex);
        buffer.write(in + delayed * feedback);
        return delayed * wetRatio + in * (1 - wetRatio);
    }
    void init(u_sample_rate sampleRate) override {
        if (osc == nullptr) osc = mksp<SineOscillator>(0.1);
        osc->init(sampleRate);
        depthMul = depthMs / 1000.0 * sampleRate * 0.5;
        buffer.ensureCapacity(depthMul * static_cast<u_sample>(2.0));
    }
    void resetMemory() override {
        osc->resetMemory();
        buffer.fill(0);
    }
    DSPPtr newInstance() override { return mksp<Chorus>(osc->newInstance(), depthMs, wetRatio, feedback); }
    void cloneParam(DSP * obj1) override {
        if (auto other = U_INSTANCE_OF(Chorus, obj1)) {
            wetRatio = other->wetRatio;
            osc->cloneParam(other->osc.get());
            depthMs = other->depthMs;
            feedback = other->feedback;
            delayFunction = other->delayFunction;
        }
    }
    yzrilyzr_lang::String toString() const override;
    void onRegisterParam()override;
    void visitNode(yzrilyzr_util::ClassRegister * parent, const yzrilyzr_util::NodeVisitor<yzrilyzr_util::ClassRegister *> &v) override;
    U_CLASS_INFO(Chorus)
};
}  // namespace yzrilyzr_dsp
