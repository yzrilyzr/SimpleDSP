#pragma once
#include "DSPGroup.h"
#include "array/Array.hpp"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(DSPParallel, public DSPGroup) {
   public:
    u_sample procDsp(u_sample v) override {
        if (dsps.empty()) return v;
        u_sample sum = 0;
        for (auto& d : dsps) {
            if (d == nullptr) continue;
            sum += d->procDsp(v);
        }
        return sum;
    }
    void procBlock(u_sample * input, u_sample * output, u_index length) override {
        if (dsps.empty()) {
            if (input == output) return;
            memcpy(output, input, sizeof(u_sample) * length);
            return;
        }
        yzrilyzr_array::Array<u_sample> sum(length);
        std::fill(output, output + length, 0);
        for (auto& d : dsps) {
            if (d == nullptr) continue;
            d->procBlock(input, sum._array, length);
            for (u_index i = 0; i < length; i++) {
                output[i] += sum[i];
            }
        }
    }
    DSPParallel() : DSPGroup() {}
    DSPParallel(std::vector<DSPPtr> & dsps1) : DSPGroup(dsps1) {}

    DSPPtr newInstance() override {
        std::vector<DSPPtr> dsps1;
        for (auto& d : dsps) {
            dsps1.push_back(DSPPtr(d->newInstance()));
        }
        return mksp<DSPParallel>(dsps1);
    }
    yzrilyzr_lang::String toString() const override;
    U_CLASS_INFO_B(DSPParallel, DSPGroup)
};
}  // namespace yzrilyzr_dsp