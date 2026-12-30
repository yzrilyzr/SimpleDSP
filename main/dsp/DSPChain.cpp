#include "DSPChain.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_dsp;
String DSPChain::toString() const { return StringFormat::object2string("DSPChain", dsps); }
