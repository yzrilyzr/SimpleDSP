#pragma once
#include "SF2GlobalRegion.h"
#include "SF2LayerRegion.h"
#include "collection/ArrayList.hpp"
#include "soundbank/SoundbankResource.h"
#include "yzrutil.h"

namespace yzrilyzr_soundbank {
ECLASS(SF2Layer, public SoundbankResource) {
   private:
    yzrilyzr_collection::ArrayList<u_sp<SF2LayerRegion>> regions;
    u_sp<SF2GlobalRegion> globalregion;

   public:
    SF2Layer(SF2Soundbank * soundBank);
    SF2Layer();
    yzrilyzr_lang::String getName() const override { return name; }
    void setName(const yzrilyzr_lang::String& name) { this->name = name; }
    yzrilyzr_collection::ArrayList<u_sp<SF2LayerRegion>>& getRegions() { return regions; }
    u_sp<SF2GlobalRegion> getGlobalRegion() { return globalregion; }
    void setGlobalZone(u_sp<SF2GlobalRegion> zone) { globalregion = zone; }
    yzrilyzr_lang::String toString() const override { return yzrilyzr_lang::String("Layer: ") + name; }
    U_CLASS_INFO(SF2Layer)
};
}  // namespace yzrilyzr_soundbank
