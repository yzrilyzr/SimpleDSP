#pragma once
#include "BufferDelayer.h"
#include "DSP.h"
#include "RingBuffer.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(FeedbackCombFilter, public DSP) {
   private:
    RingBufferSample buffer;
    u_sample delayIndex = 0;

   public:
    u_normal_11 gainInput = 1;
    u_normal_11 gainDelay = 1;
    u_time_ms delayTimeMs = 0;
    BufferDelayer::DelayFunction delayFunction = BufferDelayer::linearDelay;
    u_sample procDsp(u_sample input) override {
        u_sample delayed = delayFunction(buffer, delayIndex);
        u_sample output = input * gainInput + delayed * gainDelay;
        buffer.write(output);
        return output;
    }
    FeedbackCombFilter() = default;
    FeedbackCombFilter(u_time_ms delayTimeMs, u_normal_11 gainInput, u_normal_11 gainDelay) : delayTimeMs(delayTimeMs), gainInput(gainInput), gainDelay(gainDelay) {}
    void init(u_sample_rate sampleRate) override {
        delayIndex = RingBufferUtil::ms2DelayIndex(delayTimeMs, sampleRate);
        buffer.ensureCapacity(delayIndex);
    }
    void resetMemory() override { buffer.fill(0); }
    DSPPtr newInstance() override { return mksp<FeedbackCombFilter>(delayTimeMs, gainInput, gainDelay); }
    void cloneParam(DSP * obj1) override {
        if (auto other = U_INSTANCE_OF(FeedbackCombFilter, obj1)) {
            delayTimeMs = other->delayTimeMs;
            gainInput = other->gainInput;
            gainDelay = other->gainDelay;
            delayFunction = other->delayFunction;
        }
    }
    yzrilyzr_lang::String toString() const override;
    U_CLASS_INFO(FeedbackCombFilter)
    void onRegisterParam()override;
};
}  // namespace yzrilyzr_dsp