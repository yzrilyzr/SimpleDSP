#include "DSPGroup.h"
#include "lang/StringFormat.hpp"
using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
namespace yzrilyzr_dsp{
	void DSPGroup::onRegisterParam(){
		registerParamArray("DSPs",ParamType::DSP, &dsps);
	}
	String DSPGroup::toString()const{
		return StringFormat::object2string("DSPGroup", dsps);
	}
}