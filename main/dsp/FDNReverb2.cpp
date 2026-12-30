#include "FDNReverb2.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void FDNReverb2::onRegisterParam() {
    RegisterUtil::registerParamSample(*this, "LP Coeff", &lowpassCoeff);
    RegisterUtil::registerParamSample(*this, "HP Coeff", &highpassCoeff);
    RegisterUtil::registerParamNormal11(*this, "Feedback", &feedbackGain);
    RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
}
String FDNReverb2::toString() const { return StringFormat::object2string("FDNReverb2", lowpassCoeff, highpassCoeff, feedbackGain, wetRatio); }
