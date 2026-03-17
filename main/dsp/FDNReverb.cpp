#include "FDNReverb.h"
#include "lang/StringFormat.hpp"
using namespace yzrilyzr_lang;
namespace yzrilyzr_dsp{
	String FDNReverb::toString()const{
		return StringFormat::object2string("FDNReverb");
	}
}