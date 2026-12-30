#pragma once
#include "yzrutil.h"

namespace yzrilyzr_soundbank {
class Soundbank;
EBCLASS(SoundbankResource) {
   protected:
    Soundbank* soundBank;
    yzrilyzr_lang::String name;

   public:
    SoundbankResource(Soundbank * soundBank, const yzrilyzr_lang::String& name);

   public:
    virtual ~SoundbankResource() = default;
    Soundbank* getSoundbank() const;
    virtual yzrilyzr_lang::String getName() const { return name; }
};
}  // namespace yzrilyzr_soundbank
