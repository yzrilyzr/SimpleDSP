#pragma once
#include "Interpolator.h"

namespace yzrilyzr_interpolator {
ECLASS(PowInterpolator, public Interpolator) {
   public:
    double x1 = 0;
    //(1,+) (-,-1)指数，(0,1) (-1,0)根号
    PowInterpolator(double x1) : x1(x1) {}
    PowInterpolator() {}
    double y(double x) override;
    yzrilyzr_lang::String toString() const override;
    void onRegisterParam()override;
    U_CLASS_INFO(PowInterpolator);
};
}  // namespace yzrilyzr_interpolator