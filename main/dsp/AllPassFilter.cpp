#include "AllPassFilter.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;

// STATIC_REGISTER_CLASS(AllPassFilter, ParamType::DSP);
void AllPassFilter::onRegisterParam() {
    // RegisterUtil::registerClass<AllPassFilter>(ParamType::DSP);
    RegisterUtil::registerParamTimeMs(*this, "DelayTime", &delayTimeMs);
    RegisterUtil::registerParamNormal11(*this, "Gain", &gain);
}
String AllPassFilter::toString() const { return StringFormat::object2string("AllPassFilter", delayTimeMs, gain); }
