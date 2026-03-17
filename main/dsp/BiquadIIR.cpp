#include "BiquadIIR.h"
#include "dsp/FilterPassType.h"
#include "dsp/IIRUtil.h"
#include "lang/StringFormat.hpp"
using namespace yzrilyzr_util;
using namespace yzrilyzr_lang;
namespace yzrilyzr_dsp{
	void BiquadIIR::onRegisterParam(){
		static u_sample q_min=0.01;
		static u_sample q_max=10;
		static u_sample gain_min=-50;
		static u_sample gain_max=50;
		static const char * type_to_name[9]={"LOWPASS", "HIGHPASS", "BANDPASS", "BANDSTOP", "NOTCH", "LOWSHELF", "HIGHSHELF", "BELL", "ALLPASS"};
		RegisterUtil::registerParamFreq(*this,"Freq", &freq);
		registerParam("Q", ParamType::Sample, &q, &q_min, &q_max);
		registerParam("Gain", ParamType::Sample, &gain, &gain_min, &gain_max);
		registerParamEnum("Type", &type, type_to_name, 9);
	}
	void BiquadIIR::init(u_sample_rate sampleRate){
		IIRUtil::biquad(*this, freq, sampleRate, q, (FilterPassType)type, gain);
	}
	String BiquadIIR::toString()const{
		return StringFormat::format("IIRUtil::newBiquadIIRFilter(%f, sampleRate, %f, %f, %d)", freq, q, gain, type);
	}
	void BiquadIIR::cloneParam(DSP * obj1){
		if(auto other=U_INSTANCE_OF(BiquadIIR, obj1)){
			freq=other->freq;
			q=other->q;
			gain=other->gain;
			type=other->type;
			System::arraycopy(other->bCoeff, 0, bCoeff, 0, bCoeff.length);
			System::arraycopy(other->aCoeff, 0, aCoeff, 0, aCoeff.length);
		}
	}
}