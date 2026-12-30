#include "FeedbackCombFilter.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void FeedbackCombFilter::onRegisterParam() {
    RegisterUtil::registerParamTimeMs(*this, "Delay", &delayTimeMs);
    RegisterUtil::registerParamNormal11(*this, "GainInput", &gainInput);
    RegisterUtil::registerParamNormal11(*this, "GainDelay", &gainDelay);
}
String FeedbackCombFilter::toString() const { return StringFormat::object2string("FeedbackCombFilter", delayTimeMs, gainInput, gainDelay); }
