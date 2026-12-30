#include "SchroederReverb.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void SchroederReverb::onRegisterParam() {
    RegisterUtil::registerParamTime(*this, "Delay1", &delayTime1);
    RegisterUtil::registerParamTime(*this, "Delay2", &delayTime2);
    RegisterUtil::registerParamTime(*this, "Delay3", &delayTime3);
    RegisterUtil::registerParamTime(*this, "Delay4", &delayTime4);
    RegisterUtil::registerParamNormal01(*this, "Feedback", &feedback);
    RegisterUtil::registerParamNormal01(*this, "RT60", &rt60);
    RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
    registerSub("APF1", &apf1);
    registerSub("APF2", &apf2);
}

String SchroederReverb::toString() const {
    return StringFormat::object2string("SchroederReverb", delayTime1, delayTime2, delayTime3, delayTime4, feedback, rt60, apf1.delayTimeMs, apf2.delayTimeMs, apf1.gain, apf2.gain, wetRatio);
}
void SchroederReverb::visitNode(ClassRegister* parent, const NodeVisitor<ClassRegister*>& v) {
    if (v(parent, this)) {
        apf1.visitNode(this, v);
        apf2.visitNode(this, v);
    }
}