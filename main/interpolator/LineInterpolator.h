#pragma once
#include "Interpolator.h"

namespace yzrilyzr_interpolator {
ECLASS(LineInterpolator, public Interpolator) {
   public:
    double y(double x) override;
    yzrilyzr_lang::String toString() const override;
    U_CLASS_INFO(LineInterpolator)
};
}  // namespace yzrilyzr_interpolator