#pragma once
#include "collection/ArrayList.hpp"
namespace yzrilyzr_soundbank {
class DLSModulator;
class DLSSample;
class DLSSampleOptions;
EBCLASS(DLSRegion) {
   public:
    static constexpr int const OPTION_SELFNONEXCLUSIVE = 0x0001;
    yzrilyzr_collection::ArrayList<u_sp<DLSModulator>> modulators;
    uint16_t keyfrom = 0;
    uint16_t keyto = 0;
    uint16_t velfrom = 0;
    uint16_t velto = 0;
    uint16_t options = 0;
    uint16_t exclusiveClass = 0;
    uint16_t fusoptions = 0;
    uint16_t phasegroup = 0;
    uint32_t channel = 0;
    u_sp<DLSSample> sample = nullptr;
    u_sp<DLSSampleOptions> sampleoptions;

    yzrilyzr_collection::ArrayList<u_sp<DLSModulator>>& getModulators() { return modulators; }

    long getChannel() { return channel; }

    void setChannel(long channel) { this->channel = channel; }

    int getExclusiveClass() { return exclusiveClass; }

    void setExclusiveClass(int exclusiveClass) { this->exclusiveClass = exclusiveClass; }

    int getFusoptions() { return fusoptions; }

    void setFusoptions(int fusoptions) { this->fusoptions = fusoptions; }

    int getKeyfrom() { return keyfrom; }

    void setKeyfrom(int keyfrom) { this->keyfrom = keyfrom; }

    int getKeyto() { return keyto; }

    void setKeyto(int keyto) { this->keyto = keyto; }

    int getOptions() { return options; }

    void setOptions(int options) { this->options = options; }

    int getPhasegroup() { return phasegroup; }

    void setPhasegroup(int phasegroup) { this->phasegroup = phasegroup; }

    u_sp<DLSSample> getSample() { return sample; }

    void setSample(u_sp<DLSSample> sample) { this->sample = sample; }

    int getVelfrom() { return velfrom; }

    void setVelfrom(int velfrom) { this->velfrom = velfrom; }

    int getVelto() { return velto; }

    void setVelto(int velto) { this->velto = velto; }

    u_sp<DLSSampleOptions> getSampleoptions() { return sampleoptions; }

    void setSampleoptions(u_sp<DLSSampleOptions> sampleOptions) { this->sampleoptions = sampleOptions; }
};
}  // namespace yzrilyzr_soundbank