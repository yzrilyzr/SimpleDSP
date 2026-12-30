#pragma once
#include "DSP.h"
#include "collection/ArrayList.hpp"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(DSPGroup, public DSP) {
   public:
    yzrilyzr_collection::ArrayList<DSPPtr> dsps;
    DSPGroup() {}
    DSPGroup(std::vector<DSPPtr> & dsps1) {
        for (auto &d : dsps1) {
            if (d == nullptr) continue;
            this->dsps.push_back(d);
        }
    }
    void init(u_sample_rate sampleRate) override {
        for (auto &d : dsps) {
            if (d == nullptr) continue;
            d->init(sampleRate);
        }
    }
    void resetMemory() override {
        for (auto &d : dsps) {
            if (d == nullptr) continue;
            d->resetMemory();
        }
    }
    void add(DSPPtr dsp) { dsps.push_back(dsp); }
    DSP &get(u_index i) { return *dsps[i]; }
    void remove(u_index i) { dsps.remove(i); }
    void clear() { dsps.clear(); }
    u_index size() const { return dsps.size(); }
    yzrilyzr_collection::ArrayList<DSPPtr> &getDsps() { return dsps; }
    void cloneParam(DSP * obj1) override {
        if (auto other = U_INSTANCE_OF(DSPGroup, obj1)) {
            for (uint32_t i = 0; i < dsps.size(); i++) {
                dsps[i]->cloneParam(other->dsps[i].get());
            }
        }
    }
    void onRegisterParam()override;
    void visitNode(yzrilyzr_util::ClassRegister * parent, const yzrilyzr_util::NodeVisitor<yzrilyzr_util::ClassRegister *> &v) override;
    virtual yzrilyzr_lang::String toString() const override;
    U_CLASS_INFO(DSPGroup)
};
}  // namespace yzrilyzr_dsp