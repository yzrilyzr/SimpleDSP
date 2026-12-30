#pragma once
#include "DSP.h"
#include "RingBuffer.h"
#include "array/Array.hpp"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
ECLASS(IIR, public DSP) {
   public:
    yzrilyzr_array::DoubleArray aCoeff;
    yzrilyzr_array::DoubleArray bCoeff;
    RingBufferSample input;
    RingBufferSample output;
    IIR() {}
    IIR(yzrilyzr_array::Array<yzrilyzr_array::DoubleArray> coeffs) : IIR(coeffs[0], coeffs[1]) {}
    IIR(u_index aLength, u_index bLength) : IIR(yzrilyzr_array::DoubleArray(aLength), yzrilyzr_array::DoubleArray(bLength)) {}
    IIR(yzrilyzr_array::DoubleArray aCoeff, yzrilyzr_array::DoubleArray bCoeff) : aCoeff(aCoeff), bCoeff(bCoeff), input(bCoeff.length), output(aCoeff.length) {}
    ~IIR() {}

    inline u_sample procDsp(u_sample v) override {
        input.write(v);
        u_sample y = 0;
        const double *a = aCoeff._array;
        const double *b = bCoeff._array;
        u_index aLen = aCoeff.length;
        u_index bLen = bCoeff.length;

        // 预先获取环形缓冲区内部指针和掩码，避免重复调用 getFromNewest
        u_sample *buf = input.getBuffer();
        u_index mask = input.getMask();         // 需要将 _mask 设为 public 或提供 getter
        u_index writePos = input.getPointer();  // 最新数据的索引 = writePos - 1

        // 前馈部分
        for (u_index i = 0; i < bLen; ++i) {
            y += b[i] * buf[(writePos - 1 - i) & mask];
        }

        // 反馈部分类似（使用 output 缓冲区）
        u_sample *outBuf = output.getBuffer();
        u_index outMask = output.getMask();
        u_index outWritePos = output.getPointer();
        for (u_index i = 0; i < aLen; ++i) {
            y -= a[i] * outBuf[(outWritePos - 1 - i) & outMask];
        }

        output.write(y);
        return y;
    }

    void init(u_sample_rate sampleRate) override;
    void resetMemory() override;
    DSPPtr newInstance() override;
    void cloneParam(DSP * obj1) override;
    yzrilyzr_lang::String toString() const override;
    void onRegisterParam()override;
    U_CLASS_INFO(IIR)
};
}  // namespace yzrilyzr_dsp