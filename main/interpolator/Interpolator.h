#pragma once
#include "yzrutil.h"
#include "util/ClassRegister.h"

namespace yzrilyzr_interpolator{
	ECLASS(Interpolator,public yzrilyzr_util::ClassRegister){
	public:
		virtual ~Interpolator() = default;
		virtual double y(double x) = 0;
	};
}