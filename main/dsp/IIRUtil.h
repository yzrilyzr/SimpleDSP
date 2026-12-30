#pragma once
#include "FilterPassType.h"
#include "array/Array.hpp"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
class IIR;
class BiquadIIR;
struct ButterworthParams {
    FilterPassType type;
    u_freq fcf1;
    u_freq fcf2;
    u_sample_rate sampleRate;
    int order;
};
struct RBJParams {
    FilterPassType type;
    u_freq f0;
    u_sample_rate sampleRate;
    double Q = 0.707;
    double gain = 0.0;
};
EBCLASS(IIRUtil) {
   public:
    static u_sp<IIR> newC1C3IIRFilter(u_freq freq, double c1, double c3);
    static void C1C3IIRFilter(IIR & iir, u_freq freq, double c1, double c3);
    /**
     * @param n  阶数
     * @param f1 数字角频率，起始
     * @param f2 数字角频率，结束（高通低通填0即可）
     */
    static void design_butterworth(yzrilyzr_array::DoubleArray & aCoeff, yzrilyzr_array::DoubleArray & bCoeff, const ButterworthParams& param);
    //--- A coefficients -----------------------------------------------------------
    static yzrilyzr_array::DoubleArray calculateACoefficients(FilterPassType filterPassType, uint16_t filterOrder, u_freq fcf1, u_freq fcf2);
    //--- B coefficients -----------------------------------------------------------
    // Calculates the B coefficients.
    static yzrilyzr_array::DoubleArray calculateBCoefficients(FilterPassType filterPassType, uint16_t filterOrder, u_freq fcf1, u_freq fcf2);
    //--- Scaling factor -----------------------------------------------------------
    // Calculates the scaling factor.
    // The scaling factor is what the B coefficients must be multiplied by so
    // that the filter response has a maximum value of 1.
    static double calculateScalingFactor(FilterPassType filterPassType, uint16_t filterOrder, u_freq fcf1, u_freq fcf2);
    // Calculates the A coefficients for a lowpass or highpass filter.
    static yzrilyzr_array::DoubleArray calculateACoefficients_lp_hp(uint16_t n, u_freq fcf);
    // Calculates the A coefficients for a bandpass or bandstop filter.
    static yzrilyzr_array::DoubleArray calculateACoefficients_bp_bs(FilterPassType filterPassType, uint16_t n, u_freq f1f, u_freq f2f);
    // Calculates the B coefficients for a lowpass filter.
    static yzrilyzr_array::IntArray calculateBCoefficients_lp(uint16_t n);
    // Calculates the B coefficients for a highpass filter.
    static yzrilyzr_array::IntArray calculateBCoefficients_hp(uint16_t n);
    // Calculates the B coefficients for a bandpass filter.
    static yzrilyzr_array::IntArray calculateBCoefficients_bp(uint16_t n);
    // Calculates the B coefficients for a bandstop filter.
    static yzrilyzr_array::DoubleArray calculateBCoefficients_bs(uint16_t n, u_freq f1f, u_freq f2f);
    // Calculates the scaling factor for a lowpass or highpass filter.
    static double calculateScalingFactor_lp_hp(FilterPassType filterPassType, uint16_t n, u_freq fcf);
    // Calculates the scaling factor for a bandpass or bandstop filter.
    static double calculateScalingFactor_bp_bs(FilterPassType filterPassType, uint16_t n, u_freq f1f, u_freq f2f);
    //------------------------------------------------------------------------------
    static yzrilyzr_array::DoubleArray binomial_mult(uint16_t n, yzrilyzr_array::DoubleArray& p);
    // Multiplies a series of trinomials together and returns the coefficients
    static yzrilyzr_array::DoubleArray trinomial_mult(uint16_t n, yzrilyzr_array::DoubleArray& b, yzrilyzr_array::DoubleArray& c);
    static double groupDelay(IIR & iir, u_freq freq, u_sample_rate sampleRate);
    static double groupDelay(BiquadIIR & iir, u_freq freq, u_sample_rate sampleRate);
    static double groupDelay(yzrilyzr_array::DoubleArray & aCoeff, yzrilyzr_array::DoubleArray & bCoeff, u_freq freq, u_sample_rate sampleRate);
    static yzrilyzr_array::DoubleArray cascade(yzrilyzr_array::DoubleArray & poly1, yzrilyzr_array::DoubleArray & poly2);
    static void RBJ_biquad(IIR & iir, const RBJParams& params);
    static void RBJ_biquad(BiquadIIR & iir, const RBJParams& params);
    static void RBJ_biquad(yzrilyzr_array::DoubleArray & aCoeff, yzrilyzr_array::DoubleArray & bCoeff, const RBJParams& params);
    static void RBJ_biquad_highorder(BiquadIIR & iir, const RBJParams& params, int order = 2);
    static void RBJ_biquad_highorder(yzrilyzr_array::DoubleArray & aCoeff, yzrilyzr_array::DoubleArray & bCoeff, const RBJParams& params, int order = 2);
    static double calculateThiranDelay(double bandwidth, double frequency, int32_t filterOrder);
    static void designThiranFilter(BiquadIIR & filter, double targetDelay);
    static void designThiranFilter(yzrilyzr_array::DoubleArray & aCoeff, yzrilyzr_array::DoubleArray & bCoeff, double targetDelay, int filterStages);
    static u_freq limitFreq(u_sample_rate sampleRate, u_freq f);
};
}  // namespace yzrilyzr_dsp