#include "Freeverb.h"
#include "lang/StringFormat.hpp"
using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
namespace yzrilyzr_dsp{
	void Freeverb::onRegisterParam(){
		RegisterUtil::registerParamNormal01(*this,"WetRatio", &wetRatio);
		RegisterUtil::registerParamNormal01(*this,"RoomSize", &roomSize);
		RegisterUtil::registerParamNormal01(*this,"Damper", &damper);
	}
	String Freeverb::toString()const{
		return StringFormat::object2string("Freeverb", wetRatio, roomSize, damper);
	}
}