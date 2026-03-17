#include "Instrument.h"
#include "SoundbankResource.h"
#include "Soundbank.h"
using namespace yzrilyzr_lang;
namespace yzrilyzr_soundbank{
	Instrument::Instrument(Soundbank * soundbank, const String & name) :SoundbankResource(soundbank, name){}
}