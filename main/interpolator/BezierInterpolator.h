#pragma once
#include "Interpolator.h"
#include "array/Array.hpp"

namespace yzrilyzr_interpolator {
ECLASS(BezierInterpolator, public Interpolator) {
   private:
    u_sp<yzrilyzr_array::DoubleArray> points;
    u_sp<yzrilyzr_array::DoubleArray> coe;
    u_sp<yzrilyzr_array::DoubleArray> pts;

   public:
    double y(double x) override;
    BezierInterpolator(u_sp<yzrilyzr_array::DoubleArray> pts);
    ~BezierInterpolator();
    yzrilyzr_lang::String toString() const override;
};
}  // namespace yzrilyzr_interpolator