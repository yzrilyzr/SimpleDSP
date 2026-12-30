#include "Freeverb.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void Freeverb::onRegisterParam() {
    RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
    RegisterUtil::registerParamNormal01(*this, "RoomSize", &roomSize);
    RegisterUtil::registerParamNormal01(*this, "Damper", &damper);
}
String Freeverb::toString() const { return StringFormat::object2string("Freeverb", wetRatio, roomSize, damper); }
void Freeverb::visitNode(ClassRegister* parent, const NodeVisitor<ClassRegister*>& v) {
    if (v(parent, this)) {
        for (u_index i = 0; i < 8; i++) {
            combs[i].visitNode(this, v);
        }
        for (u_index i = 0; i < 4; i++) {
            apfs[i].visitNode(this, v);
        }
    }
}