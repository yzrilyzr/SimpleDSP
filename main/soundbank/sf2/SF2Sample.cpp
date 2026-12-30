#include "SF2Sample.h"

#include "soundbank/Soundbank.h"
#include "soundbank/SoundbankResource.h"

namespace yzrilyzr_soundbank {
SF2Sample::SF2Sample(SF2Soundbank *soundBank) : SoundbankResource((Soundbank *)soundBank, "") {}
SF2Sample::SF2Sample() : SoundbankResource(nullptr, "") {}
void SF2Sample::setData(yzrilyzr_array::UByteArray data, u_index offset, u_index length) { this->data = mksp<ModelByteBuffer>(data, offset, length); }
void SF2Sample::setData24(u_sp<ModelByteBuffer> data24) { this->data24 = data24; }
void SF2Sample::setData24(yzrilyzr_array::UByteArray data24) { this->data24 = mksp<ModelByteBuffer>(data24); }
void SF2Sample::setData24(yzrilyzr_array::UByteArray data24, u_index offset, u_index length) { this->data24 = mksp<ModelByteBuffer>(data24, offset, length); }

}  // namespace yzrilyzr_soundbank