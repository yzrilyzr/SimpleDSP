#pragma once
#include "DSP.h"
#include "DSPGroup.h"
#include "IIRUtil.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
EBCLASS(DSPGroupBuilder) {
   private:
    u_sp<DSPGroup> ptr = nullptr;

   public:
    static constexpr int TYPE_CHAIN = 0;     // 链式，头尾相连
    static constexpr int TYPE_PARALLEL = 1;  // 并行，输入并联、输出并联
    DSPGroupBuilder& begin(int type);        // 可随时切换类型
    DSPGroupBuilder& add(DSPPtr d);          // 添加到当前组
    DSPGroupBuilder& biquad(const RBJParams& params);
    u_sp<DSPGroup> build();
};
}  // namespace yzrilyzr_dsp