#include "Chorus.h"
#include "lang/StringFormat.hpp"
using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
namespace yzrilyzr_dsp{
	//STATIC_REGISTER_CLASS(Chorus, ParamType::DSP);
	void Chorus::onRegisterParam(){
		//RegisterUtil::registerClass<Chorus>(ParamType::DSP);
		RegisterUtil::registerParamDSP(*this, "Osc", &osc);
		RegisterUtil::registerParamTimeMs(*this, "Depth", &depthMs);
		RegisterUtil::registerParamNormal01(*this, "WetRatio", &wetRatio);
		RegisterUtil::registerParamNormal11(*this, "Feedback", &feedback);
	}
	String Chorus::toString()const{
		return StringFormat::object2string("Chorus", osc, depthMs, wetRatio, feedback);
	}
}