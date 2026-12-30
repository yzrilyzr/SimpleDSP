#include "FIR.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_dsp;
String FIR::toString() const { return StringFormat::object2string("FIR", coeff); }
