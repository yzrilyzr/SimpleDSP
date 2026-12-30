#include "Delayer.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
// STATIC_REGISTER_CLASS(Delayer, ParamType::DSP);
void Delayer::onRegisterParam() {
    // RegisterUtil::registerClass<Delayer>(ParamType::DSP);
    RegisterUtil::registerParamTimeMs(*this, "Delay", &delayTimeMs);
    RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
    RegisterUtil::registerParamNormal11(*this, "Feedback", &feedback);
}
String Delayer::toString() const { return StringFormat::object2string("Delayer", delayTimeMs, feedback, wetRatio); }
