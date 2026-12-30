#include "AmpMultiply.h"

#include "lang/StringFormat.hpp"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;

void AmpMultiply::onRegisterParam() { RegisterUtil::registerParamSample(*this, "Value", &value); }

String AmpMultiply::toString() const { return StringFormat::object2string("AmpMultiply", value); }
