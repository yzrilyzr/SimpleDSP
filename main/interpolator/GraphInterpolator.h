#pragma once
#include <initializer_list>

#include "Interpolator.h"
#include "array/Array.hpp"

namespace yzrilyzr_interpolator {
ECLASS(GraphInterpolator, public Interpolator) {
   public:
    yzrilyzr_array::DoubleArray xys;
    ~GraphInterpolator();
    GraphInterpolator() {}
    GraphInterpolator(yzrilyzr_array::DoubleArray xys);
    GraphInterpolator(std::initializer_list<double> xys);
    double y(double x) override;
    yzrilyzr_lang::String toString() const override;
};
}  // namespace yzrilyzr_interpolator