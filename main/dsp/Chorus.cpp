#include "Chorus.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;

void Chorus::onRegisterParam() {
    // STATIC_REGISTER_CLASS(Chorus, ParamType::DSP);
    // RegisterUtil::registerClass<Chorus>(ParamType::DSP);
    RegisterUtil::registerParamDSP(*this, "Osc", &osc);
    RegisterUtil::registerParamTimeMs(*this, "Depth", &depthMs);
    RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
    RegisterUtil::registerParamNormal11(*this, "Feedback", &feedback);
}
String Chorus::toString() const { return StringFormat::object2string("Chorus", osc, depthMs, wetRatio, feedback); }
void Chorus::visitNode(ClassRegister *parent, const NodeVisitor<ClassRegister *> &v) {
    if (v(parent, this)) {
        if (osc != nullptr) osc->visitNode(this, v);
    }
}
