#include "DSPGroup.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;

void DSPGroup::onRegisterParam() { registerParamArray("DSPs", ParamType::DSP, &dsps); }
String DSPGroup::toString() const { return StringFormat::object2string("DSPGroup", dsps); }
void DSPGroup::visitNode(ClassRegister *parent, const NodeVisitor<ClassRegister *> &v) {
    if (v(parent, this)) {
        for (auto &pte : dsps) {
            if (pte != nullptr) pte->visitNode(this, v);
        }
    }
}
