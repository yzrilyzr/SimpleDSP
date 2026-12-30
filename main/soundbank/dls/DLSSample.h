#pragma once
#include "DLSInfo.h"
#include "array/Array.hpp"
#include "soundbank/ModelByteBuffer.h"
#include "soundbank/SoundbankResource.h"
#include "util/UUID.h"

namespace yzrilyzr_soundbank {
enum DLSSampleFormat { SIGNED, UNSIGNED, FLOAT };
ECLASS(DLSSample, public SoundbankResource) {
   public:
    yzrilyzr_util::UUID guid;
    DLSInfo info;
    u_sp<DLSSampleOptions> sampleoptions;
    u_sp<ModelByteBuffer> data;
    DLSSampleFormat format;
    uint32_t samplerate = 0;
    uint16_t bits = 0;
    uint16_t channels = 0;
    uint16_t framesize = 0;
    uint32_t framerate = 0;

    DLSSample(Soundbank * soundBank) : SoundbankResource(soundBank, "") {}

    DLSSample() : SoundbankResource(nullptr, "") {}

    DLSInfo getInfo() { return info; }

    u_sp<ModelByteBuffer> getDataBuffer() { return data; }

    void setData(u_sp<ModelByteBuffer> data) { this->data = data; }

    void setData(yzrilyzr_array::UByteArray data) { this->data = mksp<ModelByteBuffer>(data); }

    void setData(yzrilyzr_array::UByteArray data, u_index offset, u_index length) { this->data = mksp<ModelByteBuffer>(data, offset, length); }

    yzrilyzr_lang::String getName() const override { return info.name; }

    void setName(const yzrilyzr_lang::String& name) { info.name = name; }

    u_sp<DLSSampleOptions> getSampleoptions() { return sampleoptions; }

    void setSampleoptions(u_sp<DLSSampleOptions> sampleOptions) { this->sampleoptions = sampleOptions; }

    yzrilyzr_lang::String toString() const override { return "SampleData: " + info.name; }

    yzrilyzr_util::UUID& getGuid() { return guid; }

    void setGuid(yzrilyzr_util::UUID & guid) { this->guid = guid; }
    U_CLASS_INFO(DLSSample)
};
}  // namespace yzrilyzr_soundbank