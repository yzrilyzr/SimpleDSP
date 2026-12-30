#include "IIR.h"

#include "array/Arrays.h"
#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_array;
using namespace yzrilyzr_dsp;
void IIR::onRegisterParam() {}
String IIR::toString() const { return StringFormat::object2string("IIR", aCoeff, bCoeff); }
void IIR::resetMemory() {
    input.fill(0);
    output.fill(0);
}
DSPPtr IIR::newInstance() { return mksp<IIR>(aCoeff.clone(), bCoeff.clone()); }
void IIR::cloneParam(DSP* obj1) {
    if (auto other = U_INSTANCE_OF(IIR, obj1)) {
        if (aCoeff == nullptr || aCoeff.length != other->aCoeff.length) {
            aCoeff = Arrays::copyOf(other->aCoeff, other->aCoeff.length);
        } else {
            System::arraycopy(other->aCoeff, 0, aCoeff, 0, aCoeff.length);
        }

        if (bCoeff == nullptr || bCoeff.length != other->bCoeff.length) {
            bCoeff = Arrays::copyOf(other->bCoeff, other->bCoeff.length);
        } else {
            System::arraycopy(other->bCoeff, 0, bCoeff, 0, bCoeff.length);
        }
        this->output.ensureCapacity(aCoeff.length);
        this->input.ensureCapacity(bCoeff.length);
    }
}
void IIR::init(u_sample_rate sampleRate) {
    if (aCoeff == nullptr) throw NullPointerException("aCoeff == null");
    if (bCoeff == nullptr) throw NullPointerException("bCoeff == null");
    input.ensureCapacity(bCoeff.length);
    output.ensureCapacity(aCoeff.length);
}
