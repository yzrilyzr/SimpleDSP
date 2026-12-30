#include "BiquadIIR.h"

#include "array/Arrays.h"
#include "dsp/FilterPassType.h"
#include "dsp/IIRUtil.h"
#include "lang/StringFormat.hpp"

using namespace yzrilyzr_util;
using namespace yzrilyzr_lang;
using namespace yzrilyzr_array;
using namespace yzrilyzr_dsp;

BiquadIIR::BiquadIIR() {}
void BiquadIIR::onRegisterParam() {
    static u_sample q_min = 0.01;
    static u_sample q_max = 10;
    static u_sample gain_min = -50;
    static u_sample gain_max = 50;
    static int order_min = 2;
    static int order_max = 16;
    static const char* type_to_name[9] = {"LOWPASS", "HIGHPASS", "BANDPASS", "BANDSTOP", "NOTCH", "LOWSHELF", "HIGHSHELF", "BELL", "ALLPASS"};
    RegisterUtil::registerParamFreq(*this, "Freq", &freq);
    registerParam("Q", ParamType::Sample, &q, &q_min, &q_max);
    registerParam("Gain", ParamType::Sample, &gain, &gain_min, &gain_max);
    registerParamEnum("Type", &type, type_to_name, 9);
    registerParam("Order", ParamType::Int, &order, &order_min, &order_max);
}
BiquadIIR::BiquadIIR(u_freq freq, u_sample q, u_sample gain, FilterPassType type, int order) : freq(freq), q(q), gain(gain), type(type), order(order) {}
void BiquadIIR::init(u_sample_rate sampleRate) {
    int numSections = (order + 1) / 2;  // 节数：二阶节 + 可能的一阶节
    if (order == 2) {
        aCoeff = DoubleArray(2);
        bCoeff = DoubleArray(3);
        IIRUtil::RBJ_biquad(*this, RBJParams{(FilterPassType)type, freq, sampleRate, q, gain});
        input = Array<u_sp<RingBufferSample>>(1);
        output = Array<u_sp<RingBufferSample>>(1);
        input[0] = mksp<RingBufferSample>(3);
        output[0] = mksp<RingBufferSample>(2);
    } else {
        // 系数数组长度：每个节 b 3个，a 2个
        bCoeff = DoubleArray(3 * numSections);
        aCoeff = DoubleArray(2 * numSections);
        IIRUtil::RBJ_biquad_highorder(*this, RBJParams{(FilterPassType)type, freq, sampleRate, q, gain}, order);
        input = Array<u_sp<RingBufferSample>>(numSections);
        output = Array<u_sp<RingBufferSample>>(numSections);
        for (int i = 0; i < numSections; i++) {
            input[i] = mksp<RingBufferSample>(3);
            output[i] = mksp<RingBufferSample>(2);
        }
    }
}
String BiquadIIR::toString() const { return StringFormat::format("BiquadIIR(%f, sampleRate, %f, %f, %d)", freq, q, gain, type); }
DSPPtr BiquadIIR::newInstance() { return mksp<BiquadIIR>(freq, q, gain, (FilterPassType)type, order); }
void BiquadIIR::resetMemory() {
    for (u_index i = 0, j = input.length; i < j; i++) {
        input[i]->fill(0);
        output[i]->fill(0);
    }
}
u_sample BiquadIIR::procDsp(u_sample v) {
    if (order == 2) {
        auto& inp = *input[0];
        auto& oup = *output[0];
        inp.write(v);
        u_sample y = 0;
        y += bCoeff[0] * (inp.getFromNewest(0));
        y += bCoeff[1] * (inp.getFromNewest(1));
        y += bCoeff[2] * (inp.getFromNewest(2));
        y -= aCoeff[0] * (oup.getFromNewest(0));
        y -= aCoeff[1] * (oup.getFromNewest(1));
        oup.write(y);
        return y;
    } else {
        u_sample temp = v;
        for (u_index i = 0, j = input.length; i < j; i++) {
            auto& inp = *input[i];
            auto& oup = *output[i];
            inp.write(temp);
            temp = 0;
            u_index bOfst = i * 3;
            u_index aOfst = i * 2;
            temp += bCoeff[bOfst + 0] * (inp.getFromNewest(0));
            temp += bCoeff[bOfst + 1] * (inp.getFromNewest(1));
            temp += bCoeff[bOfst + 2] * (inp.getFromNewest(2));
            temp -= aCoeff[aOfst + 0] * (oup.getFromNewest(0));
            temp -= aCoeff[aOfst + 1] * (oup.getFromNewest(1));
            oup.write(temp);
        }
        return temp;
    }
}
void BiquadIIR::cloneParam(DSP* obj1) {
    if (auto other = U_INSTANCE_OF(BiquadIIR, obj1)) {
        freq = other->freq;
        q = other->q;
        gain = other->gain;
        type = other->type;
        order = other->order;
        if (aCoeff == nullptr || aCoeff.length != other->aCoeff.length) {
            aCoeff = Arrays::copyOf(other->aCoeff, other->aCoeff.length);
        } else
            System::arraycopy(other->aCoeff, 0, aCoeff, 0, aCoeff.length);
        if (bCoeff == nullptr || bCoeff.length != other->bCoeff.length) {
            bCoeff = Arrays::copyOf(other->bCoeff, other->bCoeff.length);
        } else
            System::arraycopy(other->bCoeff, 0, bCoeff, 0, bCoeff.length);
    }
}
