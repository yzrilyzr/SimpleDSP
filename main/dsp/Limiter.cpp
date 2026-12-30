#include "Limiter.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
Limiter::Limiter() {
    registerSub("Env", &envd);
    RegisterUtil::registerParamNormal01(*this, "Threshold", &threshold);
}
Limiter::Limiter(u_time_ms attackTime, u_time_ms holdTime, u_time_ms releaseTime, u_sample threshold) : Limiter(attackTime, holdTime, releaseTime, threshold, EnvelopDetector::PEAK, 1) {}
Limiter::Limiter(u_time_ms attackTime, u_time_ms holdTime, u_time_ms releaseTime, u_sample threshold, u_time_ms rmsWindow)
    : Limiter(attackTime, holdTime, releaseTime, threshold, EnvelopDetector::RMS, rmsWindow) {}
Limiter::Limiter(u_time_ms attackTime, u_time_ms holdTime, u_time_ms releaseTime, u_sample threshold, int limitType, u_time_ms rmsWindow) : threshold(threshold) {
    envd.attack = attackTime;
    envd.hold = holdTime;
    envd.release = releaseTime;
    envd.type = limitType;
    envd.rmsWindow = rmsWindow;
}
u_sample Limiter::procDsp(u_sample v) {
    // 检测阈值
    envd.procDsp(v);
    u_sample env = envd.getEnvValue();
    if (env > threshold) {
        gain = threshold / env;
    } else {
        gain = 1;
    }
    return v * gain;
}
void Limiter::resetMemory() { envd.resetMemory(); }
void Limiter::cloneParam(DSP* obj1) {
    if (auto other = U_INSTANCE_OF(Limiter, obj1)) {
        envd.cloneParam(&other->envd);
        threshold = other->threshold;
    }
}
DSPPtr Limiter::newInstance() { return mksp<Limiter>(envd.attack, envd.hold, envd.release, threshold, envd.type, envd.rmsWindow); }
void Limiter::init(u_sample_rate sampleRate) { envd.init(sampleRate); }
String Limiter::toString() const { return StringFormat::object2string("Limiter", envd.attack, envd.hold, envd.release, threshold, envd.type, envd.rmsWindow); }
void Limiter::visitNode(ClassRegister* parent, const NodeVisitor<ClassRegister*>& v) {
    if (v(parent, this)) {
        envd.visitNode(this, v);
    }
}