#include "Oscillator.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
void Oscillator::onRegisterParam() { RegisterUtil::registerParamFreq(*this, "Freq", &freq); }
String Oscillator::toString() const { return StringFormat::object2string("Oscillator", freq, osc); }
