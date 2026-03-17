#include "IIR.h"
#include "lang/StringFormat.hpp"
using namespace yzrilyzr_lang;
using namespace yzrilyzr_array;
namespace yzrilyzr_dsp{
	void IIR::onRegisterParam(){
		
	}
	String IIR::toString()const{
		return StringFormat::object2string("IIR", aCoeff, bCoeff);
	}
	void IIR::resetMemory(){
		input.fill(0);
		output.fill(0);
	}
	DSPPtr IIR::cloneDSP(){
		return mksp <IIR>(aCoeff.clone(), bCoeff.clone());
	}
	void IIR::cloneParam(DSP * obj1){
		if(auto other=U_INSTANCE_OF(IIR, obj1)){
			if(aCoeff == nullptr || aCoeff.length != other->aCoeff.length){
				aCoeff=DoubleArray(other->aCoeff.length);
				this->output.ensureCapacity(aCoeff.length);
			}
			if(bCoeff == nullptr || bCoeff.length != other->bCoeff.length){
				bCoeff=DoubleArray(other->bCoeff.length);
				this->input.ensureCapacity(bCoeff.length);
			}
			System::arraycopy(other->bCoeff, 0, bCoeff, 0, bCoeff.length);
			System::arraycopy(other->aCoeff, 0, aCoeff, 0, aCoeff.length);			
		}
	}
}