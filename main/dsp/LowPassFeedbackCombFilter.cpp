#include "LowPassFeedbackCombFilter.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void LowPassFeedbackCombFilter::onRegisterParam() {
    RegisterUtil::registerParamTimeMs(*this, "Delay", &delayTimeMs);
    RegisterUtil::registerParamNormal01(*this, "RoomSize", &roomSize);
    RegisterUtil::registerParamNormal01(*this, "Damper", &damper);
}
String LowPassFeedbackCombFilter::toString() const { return StringFormat::object2string("LowPassFeedbackCombFilter", delayTimeMs); }
