#include "FDNReverb.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_dsp;
using namespace yzrilyzr_util;

String FDNReverb::toString() const { return StringFormat::object2string("FDNReverb"); }
void FDNReverb::visitNode(ClassRegister *parent, const NodeVisitor<ClassRegister *> &v) {
    if (v(parent, this)) {
        for (auto &dl : mDelayLines) {
            if (dl.decayFilter != nullptr) dl.decayFilter->visitNode(this, v);
        }
    }
}