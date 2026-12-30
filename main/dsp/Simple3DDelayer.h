#pragma once
#include "BiquadIIR.h"
#include "DSP3D.h"
#include "RingBuffer.h"
#include "yzrutil.h"

namespace yzrilyzr_io {
class InputStream;
}
namespace yzrilyzr_dsp {
ECLASS(Simple3DDelayer, public DSP3D) {
   private:
    RingBufferSample lDelayBuf;
    RingBufferSample rDelayBuf;
    u_sample lDelay = 0;
    u_sample rDelay = 0;
    u_sample_rate sampleRate = 0;

   public:
    Simple3DDelayer() {}
    u_sample procDsp(u_sample v) override;
    void init(u_sample_rate sampleRate) override;
    void resetMemory() override;
    DSPPtr newInstance() override;
    ~Simple3DDelayer() {}
    void cloneParam(DSP * obj1) override;
    void posChange() override;
    yzrilyzr_lang::String toString() const override;
};
}  // namespace yzrilyzr_dsp