#include "Integrator.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void Integrator::onRegisterParam() {
    static u_sample min = -100, max = 100;
    registerParam("InitValue", ParamType::Double, &value, &min, &max);
}
Integrator::Integrator() {}
String Integrator::toString() const { return StringFormat::object2string("Integrator", value); }
