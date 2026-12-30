#include "DSP.h"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_dsp;

namespace yzrilyzr_util {
namespace RegisterUtil {
void registerParamDSP(ClassRegister& reg, const String& name, u_sp<DSP>* value) { reg.registerParam(name, ParamType::DSP, value, nullptr, nullptr); }
void registerParamGain(ClassRegister& reg, const String& name, u_sample* value) {
    static u_sample min = 0.0, max = 10.0;
    reg.registerParam(name, ParamType::Gain, value, &min, &max);
}
void registerParamSample(ClassRegister& reg, const String& name, u_sample* value) {
    static u_sample min = 0.0, max = 10.0;
    reg.registerParam(name, ParamType::Sample, value, &min, &max);
}
void registerParamTime(ClassRegister& reg, const String& name, u_time* value) {
    static double min = 0, max = 10;
    reg.registerParam(name, ParamType::Time, value, &min, &max);
}
void registerParamTimeMs(ClassRegister& reg, const String& name, u_time_ms* value) {
    static double min = 0, max = 10000;
    reg.registerParam(name, ParamType::TimeMs, value, &min, &max);
}
void registerParamNormal01(ClassRegister& reg, const String& name, u_normal_01* value) {
    static double min = 0, max = 1;
    reg.registerParam(name, ParamType::Double, value, &min, &max);
}
void registerParamNormal11(ClassRegister& reg, const String& name, u_normal_11* value) {
    static double min = -1, max = 1;
    reg.registerParam(name, ParamType::Double, value, &min, &max);
}
void registerParamFreq(ClassRegister& reg, const String& name, u_freq* value) {
    static double min = 1, max = 20000;
    reg.registerParam(name, ParamType::Freq, value, &min, &max);
}
}  // namespace RegisterUtil
}  // namespace yzrilyzr_util