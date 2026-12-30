#pragma once
namespace yzrilyzr_dsp {
// 滤波器类型
enum FilterPassType {
    LOWPASS,    // 低通、高阻
    HIGHPASS,   // 高通、低阻
    BANDPASS,   // 带通
    BANDSTOP,   // 带阻
    NOTCH,      // 陷波
    LOWSHELF,   // 低架
    HIGHSHELF,  // 高架
    BELL,       // 钟形、峰值
    ALLPASS     // 全通
};
}  // namespace yzrilyzr_dsp