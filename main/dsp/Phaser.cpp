#include "Phaser.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
Phaser::Phaser() {
    RegisterUtil::registerParamDSP(*this, "Osc", &osc);
    RegisterUtil::registerParamTimeMs(*this, "Depth", &depthMs);
    RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
    RegisterUtil::registerParamNormal11(*this, "Feedback", &feedback);
    static uint32_t min = 1, max = 12;
    registerParam("Stages", ParamType::UInt, &stages, &min, &max);
}
String Phaser::toString() const { return StringFormat::object2string("Phaser", osc, depthMs, wetRatio, feedback, stages); }
void Phaser::visitNode(ClassRegister* parent, const NodeVisitor<ClassRegister*>& v) {
    if (v(parent, this)) {
        if (osc != nullptr) osc->visitNode(this, v);
        for (auto& d : allPassFilters) {
            if (d != nullptr) d->visitNode(this, v);
        }
    }
}