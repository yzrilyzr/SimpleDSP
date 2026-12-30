#include "DSPParallel.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_dsp;

String DSPParallel::toString() const { return StringFormat::object2string("DSPParallel", dsps); }
