#include "PowInterpolator.h"

#include "InterpolateFunction.h"
#include "lang/StringFormat.hpp"
#include "yzrutil.h"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;

namespace yzrilyzr_interpolator {
u_normal_01 PowInterpolator::y(u_normal_01 x) { return InterpolateFunction::pow(x, x1); }
String PowInterpolator::toString() const { return StringFormat::object2string("PowInterpolator", x1); }
void PowInterpolator::onRegisterParam() {
    static double min = -50, max = 50;
    registerParam("x", ParamType::Double, &x1, &min, &max);
}

}  // namespace yzrilyzr_interpolator