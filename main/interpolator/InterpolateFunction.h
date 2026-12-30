#include "lang/Math.h"
#include "yzrutil.h"

namespace yzrilyzr_interpolator {
/**
 * 输入[0,1]，输出[0,1]
 */
EBCLASS(InterpolateFunction){public : static double linear(double x1, double x2, double t){return x1 + (x2 - x1) * t;
}  // namespace yzrilyzr_interpolator
static u_normal_01 pow(u_normal_01 x, double a) { return a == 0 ? x : (a > 0 ? yzrilyzr_lang::Math::pow(x, a) : 1 - yzrilyzr_lang::Math::pow(yzrilyzr_lang::Math::abs(x - 1), -a)); }
static u_normal_01 pow01(u_normal_01 x, double a) { return a == 0 ? x : (a > 0 ? 1 - yzrilyzr_lang::Math::pow(yzrilyzr_lang::Math::abs(x - 1), a + 1) : yzrilyzr_lang::Math::pow(x, -a + 1)); }
static u_normal_01 smooth(u_normal_01 x, double a) {
    float x2 = x * x;
    float x3 = x2 * x;
    a = yzrilyzr_lang::Math::max(0.0, a);
    return (1 - a) * x + 3 * a * x2 - 2 * a * x3;
}
static u_normal_01 doubleCurve(u_normal_01 x, double a) {
    if (a == 0) return x;
    if (a > 0) {
        return yzrilyzr_lang::Math::tanh(a * (x - 0.5) / 0.5) / yzrilyzr_lang::Math::tanh(a) * 0.5 + 0.5;
    } else {
        return 0.5f - yzrilyzr_lang::Math::atanh(yzrilyzr_lang::Math::tanh(a) * (-2.0f * x + 1.0f)) / (2.0f * a);
    }
}
static u_normal_01 halfSine(u_normal_01 x, double a) {
    if (a == 0) return x;
    if (a > 0) {
        return a * yzrilyzr_lang::Math::sin(x * yzrilyzr_lang::Math::PIDIV2) + (1 - a) * x;
    } else {
        return -a * (-yzrilyzr_lang::Math::cos(x * yzrilyzr_lang::Math::PIDIV2) + 1) + (1 + a) * x;
    }
}
static u_normal_01 stage(u_normal_01 x, double a) {
    if (a == 0.0) return x;
    int count = yzrilyzr_lang::Math::round(1.0f / yzrilyzr_lang::Math::pow(yzrilyzr_lang::Math::abs(a), 3.0));
    if (a > 0) {
        return yzrilyzr_lang::Math::round(x * count) / count;
    } else {
        return yzrilyzr_lang::Math::floor(x * count) / count + 0.5 / count;
    }
}
static u_normal_01 pulse(u_normal_01 x, double a) {
    if (a == 0.0) return x;
    int count = yzrilyzr_lang::Math::round(1.0f / yzrilyzr_lang::Math::pow(yzrilyzr_lang::Math::abs(a), 3.0));
    int p = static_cast<int>(yzrilyzr_lang::Math::floor(x * count));
    if (a < 0) p += 1;
    return p % 2;
}
static u_normal_01 tri(u_normal_01 ft) {
    ft = ft - (int)ft;
    return ft > 0.5 ? ((1 - ft) * 2) : (ft * 2);
}
static u_normal_01 wave(u_normal_01 x, double a) {
    if (a == 0.0) return x;
    int count = yzrilyzr_lang::Math::round(1.0f / yzrilyzr_lang::Math::pow(yzrilyzr_lang::Math::abs(a), 3.0));
    if (a > 0) {
        return tri(x / 2.0 * count);
    } else {
        return 1 - tri(x / 2.0 * count);
    }
}
}
;
}