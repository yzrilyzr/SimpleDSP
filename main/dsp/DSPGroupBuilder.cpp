#include "DSPGroupBuilder.h"

#include "BiquadIIR.h"
#include "DSPChain.h"
#include "DSPGroup.h"
#include "DSPParallel.h"
#include "IIR.h"
#include "IIRUtil.h"

namespace yzrilyzr_dsp {
// 开始一个组，并添加旧组（如果有）
DSPGroupBuilder &DSPGroupBuilder::begin(int type) {
    auto old = ptr;
    if (type == TYPE_CHAIN) {
        ptr = mksp<DSPChain>();
    } else if (type == TYPE_PARALLEL) {
        ptr = mksp<DSPParallel>();
    }
    if (old != nullptr) {
        ptr->add(old);
    }
    return *this;
}
DSPGroupBuilder &DSPGroupBuilder::add(DSPPtr d) {
    ptr->add(d);
    return *this;
}
DSPGroupBuilder &DSPGroupBuilder::biquad(const RBJParams &params) {
    auto iir = mksp<IIR>();
    IIRUtil::RBJ_biquad(*iir, params);
    add(iir);
    return *this;
}
u_sp<DSPGroup> DSPGroupBuilder::build() { return ptr; }
}  // namespace yzrilyzr_dsp