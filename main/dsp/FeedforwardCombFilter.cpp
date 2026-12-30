#include "FeedforwardCombFilter.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void FeedforwardCombFilter::onRegisterParam() {
    RegisterUtil::registerParamTimeMs(*this, "Delay", &delayTimeMs);
    RegisterUtil::registerParamGain(*this, "GainInput", &gainInput);
    RegisterUtil::registerParamGain(*this, "GainDelay", &gainDelay);
}
String FeedforwardCombFilter::toString() const { return StringFormat::object2string("FeedforwardCombFilter", delayTimeMs, gainInput, gainDelay); }
