#include "LineInterpolator.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
namespace yzrilyzr_interpolator {
u_normal_01 LineInterpolator::y(u_normal_01 x) { return x; }
String LineInterpolator::toString() const { return StringFormat::object2string("LineInterpolator"); }
}  // namespace yzrilyzr_interpolator