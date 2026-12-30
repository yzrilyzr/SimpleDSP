#include "SF2Layer.h"

#include "soundbank/Soundbank.h"

namespace yzrilyzr_soundbank {
SF2Layer::SF2Layer(SF2Soundbank *soundBank) : SoundbankResource((Soundbank *)soundBank, "") {}
SF2Layer::SF2Layer() : SoundbankResource(nullptr, "") {}
}  // namespace yzrilyzr_soundbank