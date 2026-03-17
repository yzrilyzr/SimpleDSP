#include "SF2Sample.h"
#include "soundbank/SoundbankResource.h"
#include "soundbank/Soundbank.h"

namespace yzrilyzr_soundbank{
	SF2Sample::SF2Sample(SF2Soundbank * soundBank) : SoundbankResource((Soundbank *)soundBank, ""){}
	SF2Sample::SF2Sample() : SoundbankResource(nullptr, ""){}
}