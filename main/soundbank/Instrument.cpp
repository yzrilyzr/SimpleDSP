#include "Instrument.h"

#include "Soundbank.h"
#include "SoundbankResource.h"

using namespace yzrilyzr_lang;
namespace yzrilyzr_soundbank {
Instrument::Instrument(Soundbank* soundbank, const String& name) : SoundbankResource(soundbank, name) {}
}  // namespace yzrilyzr_soundbank