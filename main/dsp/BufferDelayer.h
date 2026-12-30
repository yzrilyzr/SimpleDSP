#pragma once
#include "InterpolateFunction.h"
#include "RingBuffer.h"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
EBCLASS(BufferDelayer) {
   public:
    typedef u_sample (*DelayFunction)(RingBufferSample& buffer, u_sample index);
    static inline u_sample lagrangeDelay(RingBufferSample & buffer, u_sample index) {
        const u_index n = 4;
        u_index indexI = static_cast<u_index>(index);
        u_sample* buf = buffer.getBuffer();
        u_index mask = buffer.getMask();
        u_index writePos = buffer.getPointer();
        u_index newestIdx = (writePos - 1) & mask;
        u_index base = (newestIdx - indexI) & mask;

        u_index idx[4] = {(base - 2) & mask, (base - 1) & mask, base, (base + 1) & mask};
        u_sample y[4] = {buf[idx[0]], buf[idx[1]], buf[idx[2]], buf[idx[3]]};
        u_sample res = 0.0;
        for (u_index i = 0; i < n; ++i) {
            u_sample term = y[i];
            for (u_index j = 0; j < n; ++j) {
                if (i != j) {
                    term *= (index - (indexI + (j - 2))) / ((i - 2) - (j - 2));  // 简化：原始索引偏移
                }
            }
            res += term;
        }
        return res;
    }
    static inline u_sample cubicSplineDelay(RingBufferSample & buffer, u_sample index) {
        u_index indexI = static_cast<u_index>(index);
        u_sample* buf = buffer.getBuffer();
        u_index mask = buffer.getMask();
        u_index writePos = buffer.getPointer();  // 指向最旧数据
        // 最新数据索引 = writePos - 1
        u_index newestIdx = (writePos - 1) & mask;
        // 目标样本索引 = 最新索引 - indexI
        u_index base = (newestIdx - indexI) & mask;
        // 获取四个连续点：base+1, base, base-1, base-2
        // （注意顺序与原始要求一致）
        u_index idx0 = (base + 1) & mask;
        u_index idx1 = base;
        u_index idx2 = (base - 1) & mask;
        u_index idx3 = (base - 2) & mask;
        u_sample y0 = buf[idx0];
        u_sample y1 = buf[idx1];
        u_sample y2 = buf[idx2];
        u_sample y3 = buf[idx3];
        return InterpolateFunction::cubicSpline(index, indexI, y0, y1, y2, y3);
    }
    static inline u_sample linearDelay(RingBufferSample & buffer, u_sample index) {
        u_index indexI = static_cast<u_index>(index);
        u_sample* buf = buffer.getBuffer();
        u_index mask = buffer.getMask();
        u_index writePos = buffer.getPointer();  // 指向最旧数据

        // 计算最新数据的索引：最新 = writePos - 1
        u_index newestIdx = (writePos - 1) & mask;
        // 向前回溯 indexI 个样本
        u_index idx0 = (newestIdx - indexI) & mask;
        u_index idx1 = (idx0 - 1) & mask;  // 注意：这里减 1 后可能需要处理下溢，但掩码会处理好

        u_sample y0 = buf[idx0];
        u_sample y1 = buf[idx1];
        float frac = index - indexI;
        return y0 + (y1 - y0) * frac;
    }
    static inline u_sample PCHIPDelay(RingBufferSample & buffer, u_sample index) {
        u_index integerPart = static_cast<u_index>(index);
        u_sample frac = index - integerPart;
        u_sample* buf = buffer.getBuffer();
        u_index mask = buffer.getMask();
        u_index writePos = buffer.getPointer();
        u_index newestIdx = (writePos - 1) & mask;
        u_index base = (newestIdx - integerPart) & mask;
        // 获取 y0 (index+2), y1 (index+1), y2 (index), y3 (index-1)
        u_index idx0 = (base + 2) & mask;
        u_index idx1 = (base + 1) & mask;
        u_index idx2 = base;
        u_index idx3 = (base - 1) & mask;
        u_sample y0 = buf[idx0];
        u_sample y1 = buf[idx1];
        u_sample y2 = buf[idx2];
        u_sample y3 = buf[idx3];
        u_sample m1 = InterpolateFunction::PCHIPSlope(y0, y1, y2, y3);
        u_sample m2 = InterpolateFunction::PCHIPSlope(y1, y2, y3, y3);  // 简化
        return InterpolateFunction::PCHIP(frac, 0.0f, 1.0f, y2, y3, m1, m2);
    }
    // 在 RingBuffer 中调用 Akima
    static inline u_sample readAkima(RingBufferSample & buffer, u_sample index) {
        u_index integerPart = static_cast<u_index>(index);
        u_sample frac = index - integerPart;
        u_sample* buf = buffer.getBuffer();
        u_index mask = buffer.getMask();
        u_index writePos = buffer.getPointer();
        u_index newestIdx = (writePos - 1) & mask;
        u_index base = (newestIdx - integerPart) & mask;
        // 获取 y_prev2 (index+3), y_prev1 (index+2), y0 (index+1), y1 (index),
        // y2 (index-1)
        u_index idx_prev2 = (base + 3) & mask;
        u_index idx_prev1 = (base + 2) & mask;
        u_index idx0 = (base + 1) & mask;
        u_index idx1 = base;
        u_index idx2 = (base - 1) & mask;
        u_sample y_prev2 = buf[idx_prev2];
        u_sample y_prev1 = buf[idx_prev1];
        u_sample y0 = buf[idx0];
        u_sample y1 = buf[idx1];
        u_sample y2 = buf[idx2];
        u_sample m = InterpolateFunction::akimaSlope(y_prev2, y_prev1, y0, y1, y2);
        u_sample m0 = InterpolateFunction::akimaSlope(y_prev1, y0, y1, y2, y2);
        u_sample m1 = m;
        return InterpolateFunction::akima(frac, 0.0f, 1.0f, y1, y2, m0, m1);
    }
};
}  // namespace yzrilyzr_dsp