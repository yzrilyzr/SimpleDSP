#include "SoundbankResource.h"

#include "Soundbank.h"

using namespace yzrilyzr_lang;
namespace yzrilyzr_soundbank {
SoundbankResource::SoundbankResource(Soundbank* soundBank, const String& name) {
    this->soundBank = soundBank;
    this->name = name;
}
Soundbank* SoundbankResource::getSoundbank() const { return soundBank; }
}  // namespace yzrilyzr_soundbank