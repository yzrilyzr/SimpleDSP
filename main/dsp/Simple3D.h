#pragma once
#include "BiquadIIR.h"
#include "DSP3D.h"
#include "RingBuffer.h"
#include "yzrutil.h"

namespace yzrilyzr_io {
class InputStream;
}
namespace yzrilyzr_dsp {
ECLASS(Simple3D, public DSP3D) {
   private:
    RingBufferSample lDelayBuf;
    RingBufferSample rDelayBuf;
    u_sample lDelay = 0;
    u_sample rDelay = 0;
    u_sample_rate sampleRate = 0;
    BiquadIIR distanceFilterL;
    BiquadIIR distanceFilterR;
    BiquadIIR lHeadShadowFilter;
    BiquadIIR rHeadShadowFilter;
    BiquadIIR lPinnaFilter;
    BiquadIIR rPinnaFilter;

   public:
    Simple3D() {}
    u_sample procDsp(u_sample v) override;
    void init(u_sample_rate sampleRate) override;
    void resetMemory() override;
    DSPPtr newInstance() override;
    ~Simple3D() {}
    void cloneParam(DSP * obj1) override;
    void posChange() override;
    void visitNode(yzrilyzr_util::ClassRegister * parent, const yzrilyzr_util::NodeVisitor<yzrilyzr_util::ClassRegister*>& v) override;
    yzrilyzr_lang::String toString() const override;
};
}  // namespace yzrilyzr_dsp