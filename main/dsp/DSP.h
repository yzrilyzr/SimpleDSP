#pragma once
#include "SimpleDSP.h"
#include "util/ClassRegister.h"
#include "util/NodeVisitor.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
class DSP;
}
namespace yzrilyzr_util {
namespace ParamType {
constexpr int Freq = 1000;
constexpr int Time = 1001;
constexpr int TimeMs = 1002;
constexpr int Sample = 1003;
constexpr int Gain = 1004;
constexpr int DSP = 1005;
}  // namespace ParamType
namespace RegisterUtil {
U_EXPORT_API void registerParamDSP(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_sp<yzrilyzr_dsp::DSP>* value);
U_EXPORT_API void registerParamGain(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_sample* value);
U_EXPORT_API void registerParamSample(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_sample* value);
U_EXPORT_API void registerParamTime(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_time* value);
U_EXPORT_API void registerParamTimeMs(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_time_ms* value);
U_EXPORT_API void registerParamNormal01(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_normal_01* value);
U_EXPORT_API void registerParamNormal11(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_normal_11* value);
U_EXPORT_API void registerParamFreq(yzrilyzr_util::ClassRegister& reg, const yzrilyzr_lang::String& name, u_freq* value);
}  // namespace RegisterUtil
}  // namespace yzrilyzr_util

namespace yzrilyzr_dsp {
class DSP;
typedef u_sp<DSP> DSPPtr;

ECLASS(DSP, public yzrilyzr_util::ClassRegister) {
   public:
    virtual ~DSP() {}
    virtual DSPPtr newInstance() = 0;
    DSPPtr clone() {
        DSPPtr ptr = newInstance();
        cloneParam(ptr.get());
        return ptr;
    }
    virtual void cloneParam(DSP * obj1) = 0;
    // 初始化参数
    virtual void init(u_sample_rate sampleRate) = 0;
    // 重置内部记忆以及过往状态，不必初始化
    virtual void resetMemory() = 0;
    //
    virtual inline u_sample procDsp(u_sample v) = 0;
    virtual inline void procDsp(u_sample * input, u_sample * output) { *output = procDsp(*input); }
    virtual inline void procBlock(u_sample * input, u_sample * output, u_index length) {
        for (u_index i = 0; i < length; i++) {
            procDsp(input + i, output + i);
        }
    }
    inline void procBlock(u_sample * inputAsOutput, u_index length) { procBlock(inputAsOutput, inputAsOutput, length); }
    virtual yzrilyzr_lang::String toString() const override { return "DSP"; }
};

}  // namespace yzrilyzr_dsp