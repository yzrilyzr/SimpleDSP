#pragma once
#include "util/ClassRegister.h"
#include "yzrutil.h"

namespace yzrilyzr_interpolator {
ECLASS(Interpolator, public yzrilyzr_util::ClassRegister) {
   public:
    virtual ~Interpolator() = default;
    virtual double y(double x) = 0;
};
}  // namespace yzrilyzr_interpolator