#pragma once
#include "SF2Region.h"
#include "SF2Sample.h"
#include "yzrutil.h"

namespace yzrilyzr_soundbank {
ECLASS(SF2LayerRegion, public SF2Region) {
    SF2Sample *sample = nullptr;

   public:
    SF2Sample *getSample() { return sample; }
    void setSample(SF2Sample * sample) { this->sample = sample; }
};
}  // namespace yzrilyzr_soundbank