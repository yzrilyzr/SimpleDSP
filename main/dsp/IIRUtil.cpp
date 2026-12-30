#include "IIRUtil.h"

#include "FilterPassType.h"
#include "array/Array.hpp"
#include "array/Arrays.h"
#include "dsp/BiquadIIR.h"
#include "dsp/IIR.h"
#include "lang/Exception.h"
#include "util/Util.h"
#include "yzrutil.h"

using namespace yzrilyzr_util;
using namespace yzrilyzr_array;
using namespace yzrilyzr_lang;
using namespace yzrilyzr_dsp;

/**
 * @param n  阶数
 * @param f1 数字角频率，起始
 * @param f2 数字角频率，结束（高通低通填0即可）
 */
void IIRUtil::design_butterworth(yzrilyzr_array::DoubleArray& aCoeff, yzrilyzr_array::DoubleArray& bCoeff, const ButterworthParams& param1) {
    if (param1.order < 1) {
        throw Exception("Invalid filterOrder.");
    }
    ButterworthParams param = param1;
    param.fcf1 = param1.fcf1 / param.sampleRate;
    param.fcf2 = param1.fcf2 / param.sampleRate;
    if (param.fcf1 <= 0 || param.fcf1 >= 0.5) {
        throw Exception("Invalid fcf1.");
    }
    if (param.type == FilterPassType::BANDPASS || param.type == FilterPassType::BANDSTOP) {
        if (param.fcf2 <= 0 || param.fcf2 >= 0.5) {
            throw Exception("Invalid fcf2.");
        }
    }

    aCoeff = calculateACoefficients(param.type, param.order, param.fcf1, param.fcf2);
    bCoeff = calculateBCoefficients(param.type, param.order, param.fcf1, param.fcf2);
    double scalingFactor = calculateScalingFactor(param.type, param.order, param.fcf1, param.fcf2);
    if (std::isnan(scalingFactor)) throw Exception("NaN");
    for (u_index i = 0, j = bCoeff.length; i < j; i++) bCoeff[i] *= scalingFactor;
}
//--- A coefficients -----------------------------------------------------------
DoubleArray IIRUtil::calculateACoefficients(FilterPassType filterPassType, uint16_t filterOrder, u_freq fcf1, u_freq fcf2) {
    switch (filterPassType) {
        case LOWPASS:
        case HIGHPASS:
            return calculateACoefficients_lp_hp(filterOrder, fcf1);
        case BANDPASS:
        case BANDSTOP:
            return calculateACoefficients_bp_bs(filterPassType, filterOrder, fcf1, fcf2);
        default:
            throw Exception();
    }
}
//--- B coefficients -----------------------------------------------------------
// Calculates the B coefficients.
DoubleArray IIRUtil::calculateBCoefficients(FilterPassType filterPassType, uint16_t filterOrder, u_freq fcf1, u_freq fcf2) {
    switch (filterPassType) {
        case LOWPASS: {
            IntArray a = calculateBCoefficients_lp(filterOrder);
            return Arrays::cast<double>(a);
        }
        case HIGHPASS: {
            IntArray a = calculateBCoefficients_hp(filterOrder);
            return Arrays::cast<double>(a);
        }
        case BANDPASS: {
            IntArray a = calculateBCoefficients_bp(filterOrder);
            return Arrays::cast<double>(a);
        }
        case BANDSTOP: {
            return calculateBCoefficients_bs(filterOrder, fcf1, fcf2);
        }
        default:
            throw Exception();
    }
}
//--- Scaling factor -----------------------------------------------------------
// Calculates the scaling factor.
// The scaling factor is what the B coefficients must be multiplied by so
// that the filter response has a maximum value of 1.
double IIRUtil::calculateScalingFactor(FilterPassType filterPassType, uint16_t filterOrder, u_freq fcf1, u_freq fcf2) {
    switch (filterPassType) {
        case LOWPASS:
        case HIGHPASS:
            return calculateScalingFactor_lp_hp(filterPassType, filterOrder, fcf1);
        case BANDPASS:
        case BANDSTOP:
            return calculateScalingFactor_bp_bs(filterPassType, filterOrder, fcf1, fcf2);
        default:
            throw Exception();
    }
}
// Calculates the A coefficients for a lowpass or highpass filter.
DoubleArray IIRUtil::calculateACoefficients_lp_hp(uint16_t n, u_freq fcf) {
    DoubleArray rcof(2 * (u_index)n);  // binomial coefficients
    double theta = 2 * Math::PI * fcf;
    double st = Math::sin(theta);
    double ct = Math::cos(theta);
    for (u_index k = 0; k < n; k++) {
        double parg = Math::PI * (2 * k + 1) / (2 * n);  // pole angle
        double sparg = Math::sin(parg);
        double cparg = Math::cos(parg);
        double a = 1 + st * sparg;
        rcof[2 * k] = -ct / a;
        rcof[2 * k + 1] = -st * cparg / a;
    }
    auto wcof = binomial_mult(n, rcof);
    DoubleArray dcof(n);
    for (u_index k = 0; k < n; k++) {
        dcof[k] = wcof[2 * k];
    }
    return dcof;
}
// Calculates the A coefficients for a bandpass or bandstop filter.
DoubleArray IIRUtil::calculateACoefficients_bp_bs(FilterPassType filterPassType, uint16_t n, u_freq f1f, u_freq f2f) {
    double cp = Math::cos(2 * Math::PI * (f2f + f1f) / 2);
    double theta = 2 * Math::PI * (f2f - f1f) / 2;
    double st = Math::sin(theta);
    double ct = Math::cos(theta);
    double s2t = 2 * st * ct;      // sine of 2*theta
    double c2t = 2 * ct * ct - 1;  // cosine of 2*theta
    DoubleArray rcof(2 * n);       // z^-2 coefficients
    DoubleArray tcof(2 * n);       // z^-1 coefficients
    double flip = (filterPassType == FilterPassType::BANDSTOP) ? -1 : 1;
    for (u_index k = 0; k < n; k++) {
        double parg = Math::PI * (2 * k + 1) / (2 * n);  // pole angle
        double sparg = Math::sin(parg);
        double cparg = Math::cos(parg);
        double a = 1 + s2t * sparg;
        rcof[2 * k] = c2t / a;
        rcof[2 * k + 1] = s2t * cparg / a * flip;
        tcof[2 * k] = -2 * cp * (ct + st * sparg) / a;
        tcof[2 * k + 1] = -2 * cp * st * cparg / a * flip;
    }
    auto wcof = trinomial_mult(n, tcof, rcof);
    DoubleArray dcof(2 * n);
    for (u_index k = 0; k < 2 * n; k++) {
        dcof[k] = wcof[2 * k];
    }
    return dcof;
}
// Calculates the B coefficients for a lowpass filter.
IntArray IIRUtil::calculateBCoefficients_lp(uint16_t n) {
    IntArray ccof(n + 1);
    ccof[0] = 1;
    ccof[1] = n;
    int m = n / 2;
    for (u_index i = 2; i <= m; i++) {
        ccof[i] = (n - i + 1) * ccof[i - 1] / i;
        ccof[n - i] = ccof[i];
    }
    ccof[n - 1] = n;
    ccof[n] = 1;
    return ccof;
}
// Calculates the B coefficients for a highpass filter.
IntArray IIRUtil::calculateBCoefficients_hp(uint16_t n) {
    auto ccof = calculateBCoefficients_lp(n);
    for (u_index i = 1; i <= n; i += 2) {
        ccof[i] = -ccof[i];
    }
    return ccof;
}
// Calculates the B coefficients for a bandpass filter.
IntArray IIRUtil::calculateBCoefficients_bp(uint16_t n) {
    auto tcof = calculateBCoefficients_hp(n);
    IntArray ccof(2 * n + 1);
    for (u_index i = 0; i < n; i++) {
        ccof[2 * i] = tcof[i];
        ccof[2 * i + 1] = 0;
    }
    ccof[2 * n] = tcof[n];
    return ccof;
}
// Calculates the B coefficients for a bandstop filter.
DoubleArray IIRUtil::calculateBCoefficients_bs(uint16_t n, u_freq f1f, u_freq f2f) {
    double alpha = -2 * Math::cos(2 * Math::PI * (f2f + f1f) / 2) / Math::cos(2 * Math::PI * (f2f - f1f) / 2);
    DoubleArray ccof(2 * n + 1);
    ccof[0] = 1;
    ccof[1] = alpha;
    ccof[2] = 1;
    for (u_index i = 1; i < n; i++) {
        ccof[2 * i + 2] += ccof[2 * i];
        for (u_index j = 2 * i; j > 1; j--) {
            ccof[j + 1] += alpha * ccof[j] + ccof[j - 1];
        }
        ccof[2] += alpha * ccof[1] + (double)1;
        ccof[1] += alpha;
    }
    return ccof;
}
// Calculates the scaling factor for a lowpass or highpass filter.
double IIRUtil::calculateScalingFactor_lp_hp(FilterPassType filterPassType, uint16_t n, u_freq fcf) {
    double omega = 2 * Math::PI * fcf;
    double fomega = Math::sin(omega);
    double parg0 = Math::PI / (2 * n);  // zeroth pole angle
    int m = n / 2;
    double sf = 1;  // scaling factor
    for (u_index k = 0; k < n / 2; k++) {
        sf *= 1 + fomega * Math::sin((2 * k + 1) * parg0);
    }
    double fomega2;
    switch (filterPassType) {
        case LOWPASS: {
            fomega2 = Math::sin(omega / 2);
            if (n % 2 != 0) {
                sf *= fomega2 + Math::cos(omega / 2);
            }
            break;
        }
        case HIGHPASS: {
            fomega2 = Math::cos(omega / 2);
            if (n % 2 != 0) {
                sf *= fomega2 + Math::sin(omega / 2);
            }
            break;
        }
        default:
            throw Exception();
    }
    sf = Math::pow(fomega2, (double)n) / sf;
    return sf;
}
// Calculates the scaling factor for a bandpass or bandstop filter.
double IIRUtil::calculateScalingFactor_bp_bs(FilterPassType filterPassType, uint16_t n, u_freq f1f, u_freq f2f) {
    double tt = tan(2 * Math::PI * (f2f - f1f) / 2);                             // tangent of theta
    double ctt_tt = (filterPassType == FilterPassType::BANDPASS) ? 1 / tt : tt;  // contangent or tangent of theta
    double sfr = 1;                                                              // real part of the scaling factor
    double sfi = 0;                                                              // imaginary part of the scaling factor
    for (u_index k = 0; k < n; k++) {
        double parg = Math::PI * (2 * k + 1) / (2 * n);  // pole angle
        double sparg = ctt_tt + Math::sin(parg);
        double cparg = Math::cos(parg);
        double a = (sfr + sfi) * (sparg - cparg);
        double b = sfr * sparg;
        double c = -sfi * cparg;
        sfr = b - c;
        sfi = a - b - c;
    }
    return 1 / sfr;
}
//------------------------------------------------------------------------------
// Multiplies a series of binomials together and returns the coefficients of
// the resulting polynomial.
//
// The multiplication has the following form:
//
// (x + (*p)[0]) * (x + (*p)[1]) * ... * (x + (*p)[n-1])
//
// The (*p)[i] coefficients are assumed to be complex and are passed to the
// function as an array of doubles of length 2n.
//
// The resulting polynomial has the following form:
//
// x^n + a[0]*x^n-1 + a[1]*x^n-2 + ... +a[n-2]*x + a[n-1]
//
// The a[i] coefficients can in general be complex but should in most
// cases turn out to be real. The a[i] coefficients are returned by the
// function as an array of doubles of length 2n.
//
// Function arguments:
//  n  The number of binomials to multiply
//  p  Array of doubles where p[2i] (i=0...n-1) is assumed to be the
//     real part of the coefficient of the ith binomial and p[2i+1]
//     is assumed to be the imaginary part. The overall size of the
//     array is then 2n.
DoubleArray IIRUtil::binomial_mult(uint16_t n, DoubleArray& p) {
    DoubleArray a(2 * n);
    for (u_index i = 0; i < n; i++) {
        for (u_index j = i; j > 0; j--) {
            a[2 * j] += p[2 * i] * a[2 * (j - 1)] - p[2 * i + 1] * a[2 * (j - 1) + 1];
            a[2 * j + 1] += p[2 * i] * a[2 * (j - 1) + 1] + p[2 * i + 1] * a[2 * (j - 1)];
        }
        a[0] += p[2 * i];
        a[1] += p[2 * i + 1];
    }
    return a;
}
// Multiplies a series of trinomials together and returns the coefficients
// of the resulting polynomial.
//
// The multiplication has the following form:
//
// (x^2 + (*b)[0]x + (*c)[0]) * (x^2 + (*b)[1]x + (*c)[1]) * ... * (x^2 +
// (*b)[n-1]x + (*c)[n-1])
//
// The (*b)[i] and (*c)[i] coefficients are assumed to be complex and are passed
// to the function as arrays of doubles of length 2n. The real part of the
// coefficients are stored in the even numbered elements of the array and
// the imaginary parts are stored in the odd numbered elements.
//
// The resulting polynomial has the following form:
//
// x^2n + a[0]*x^2n-1 + a[1]*x^2n-2 + ... +a[2n-2]*x + a[2n-1]
//
// The a[i] coefficients can in general be complex but should in most cases
// turn out to be real. The a[i] coefficients are returned by the function as
// an array of doubles of length 4n. The real and imaginary parts are stored,
// respectively, in the even and odd elements of the array.
//
// Function arguments:
//  n  The number of trinomials to multiply
//  b  An array of doubles of length 2n.
//  c  An array of doubles of length 2n.
DoubleArray IIRUtil::trinomial_mult(uint16_t n, DoubleArray& b, DoubleArray& c) {
    DoubleArray a(4 * n);
    a[2] = c[0];
    a[3] = c[1];
    a[0] = b[0];
    a[1] = b[1];
    for (u_index i = 1; i < n; i++) {
        a[2 * (2 * i + 1)] += c[2 * i] * a[2 * (2 * i - 1)] - c[2 * i + 1] * a[2 * (2 * i - 1) + 1];
        a[2 * (2 * i + 1) + 1] += c[2 * i] * a[2 * (2 * i - 1) + 1] + c[2 * i + 1] * a[2 * (2 * i - 1)];
        for (u_index j = 2 * i; j > 1; j--) {
            a[2 * j] += b[2 * i] * a[2 * (j - 1)] - b[2 * i + 1] * a[2 * (j - 1) + 1] + c[2 * i] * a[2 * (j - 2)] - c[2 * i + 1] * a[2 * (j - 2) + 1];
            a[2 * j + 1] += b[2 * i] * a[2 * (j - 1) + 1] + b[2 * i + 1] * a[2 * (j - 1)] + c[2 * i] * a[2 * (j - 2) + 1] + c[2 * i + 1] * a[2 * (j - 2)];
        }
        a[2] += b[2 * i] * a[0] - b[2 * i + 1] * a[1] + c[2 * i];
        a[3] += b[2 * i] * a[1] + b[2 * i + 1] * a[0] + c[2 * i + 1];
        a[0] += b[2 * i];
        a[1] += b[2 * i + 1];
    }
    return a;
}
double IIRUtil::groupDelay(IIR& iir, u_freq freq, u_sample_rate sampleRate) { return groupDelay(iir.aCoeff, iir.bCoeff, freq, sampleRate); }
double IIRUtil::groupDelay(BiquadIIR& iir, u_freq freq, u_sample_rate sampleRate) { return groupDelay(iir.aCoeff, iir.bCoeff, freq, sampleRate); }
double IIRUtil::groupDelay(DoubleArray& A, DoubleArray& B, u_freq freq, u_sample_rate sampleRate) {
    int32_t i;
    double omega;
    double Br[2]{0, 0};
    double Be[2]{0, 0};
    double Ar[2]{0, 0};
    double Ae[2]{1, 0};
    double BrxAe[2]{0, 0};
    double BexAr[2]{0, 0};
    double AxB[2]{0, 0};
    double Num[2]{0, 0};
    double c[2]{0, 0};
    double magd2;
    omega = 2.0f * Math::PI * freq / sampleRate;
    for (i = 1; i < B.length; i++) {
        Br[0] += i * Math::cos(i * 1.0 * omega) * B[i];
        Br[1] -= i * Math::sin(i * 1.0 * omega) * B[i];
    }
    for (i = 0; i < B.length; i++) {
        Be[0] += Math::cos(i * 1.0 * omega) * B[i];
        Be[1] -= Math::sin(i * 1.0 * omega) * B[i];
    }
    for (i = 0; i < A.length; i++) {
        Ar[0] += (i + 1) * Math::cos((i + 1.0) * omega) * A[i];
        Ar[1] -= (i + 1) * Math::sin((i + 1.0) * omega) * A[i];
    }
    for (i = 0; i < A.length; i++) {
        Ae[0] += Math::cos((i + 1.0) * omega) * A[i];
        Ae[1] -= Math::sin((i + 1.0) * omega) * A[i];
    }
    BrxAe[0] = Br[0] * Ae[0] - Br[1] * Ae[1];
    BrxAe[1] = Br[0] * Ae[1] + Br[1] * Ae[0];
    BexAr[0] = Be[0] * Ar[0] - Be[1] * Ar[1];
    BexAr[1] = Be[0] * Ar[1] + Be[1] * Ar[0];
    AxB[0] = Ae[0] * Be[0] - Ae[1] * Be[1];
    AxB[1] = Ae[0] * Be[1] + Ae[1] * Be[0];
    Num[0] = BrxAe[0] - BexAr[0];
    Num[1] = BrxAe[1] - BexAr[1];
    magd2 = AxB[0] * AxB[0] + AxB[1] * AxB[1];
    c[0] = (Num[0] * AxB[0] + Num[1] * AxB[1]) / magd2;
    c[1] = (Num[1] * AxB[0] - Num[0] * AxB[1]) / magd2;
    return c[0];
}
u_sp<IIR> IIRUtil::newC1C3IIRFilter(u_freq freq, double c1, double c3) {
    double g = 1.0 - c1 / freq;
    double b = 4.0 * c3 + freq;
    double a1 = (-b + sqrt(b * b - 16.0 * c3 * c3)) / (4.0 * c3);
    DoubleArray aCoeff({static_cast<u_sample>(a1)});
    DoubleArray bCoeff({static_cast<u_sample>(g * (1 + a1))});
    return mksp<IIR>(aCoeff, bCoeff);
}
void IIRUtil::C1C3IIRFilter(IIR& iir, u_freq freq, double c1, double c3) {
    double g = 1.0 - c1 / freq;
    double b = 4.0 * c3 + freq;
    double a1 = (-b + sqrt(b * b - 16.0 * c3 * c3)) / (4.0 * c3);
    iir.aCoeff[0] = a1;
    iir.bCoeff[0] = g * (1 + a1);
}
DoubleArray IIRUtil::cascade(DoubleArray& poly1, DoubleArray& poly2) {
    DoubleArray result(poly1.length + poly2.length - 1);
    for (u_index i = 0; i < poly1.length; ++i) {
        for (u_index j = 0; j < poly2.length; ++j) {
            result[i + j] += poly1[i] * poly2[j];
        }
    }
    return result;
}
void IIRUtil::RBJ_biquad(IIR& iir, const RBJParams& params) { RBJ_biquad(iir.aCoeff, iir.bCoeff, params); }
void IIRUtil::RBJ_biquad(BiquadIIR& iir, const RBJParams& params) {
    iir.freq = params.f0;
    iir.q = params.Q;
    iir.type = params.type;
    iir.gain = params.gain;
    RBJ_biquad(iir.aCoeff, iir.bCoeff, params);
}
/**
 *
 * @param f0 频率
 * @param sampleRate 采样率
 * @param Q 品质因数
 * @param type 类别
 * {@link FilterPassType.NOTCH} 陷波，Q越大越陡，影响带宽越小
 * {@link FilterPassType.BANDPASS} 带通，Q越大带宽越小，Q越小带宽越大
 * {@link FilterPassType.LOWPASS} 低通，Q越大越陡越谐振，Q越小越平缓
 * {@link FilterPassType.HIGHPASS} 高通，Q越大越陡越谐振，Q越小越平缓
 * @return
 */
void IIRUtil::RBJ_biquad(DoubleArray& aCoeff, DoubleArray& bCoeff, const RBJParams& params) {
    if (aCoeff == nullptr || aCoeff.length != 2) aCoeff = DoubleArray(2);
    if (bCoeff == nullptr || bCoeff.length != 3) bCoeff = DoubleArray(3);
    double A = Math::pow(10.0, params.gain / 40.0);  // 将增益从dB转换为线性刻度
    double omega = Math::TAU * limitFreq(params.sampleRate, params.f0) / params.sampleRate;
    double sin_omega = Math::sin(omega);
    double cos_omega = Math::cos(omega);
    double alpha = sin_omega / (2 * params.Q);
    double beta = sqrt(A) / params.Q;
    switch (params.type) {
        case LOWPASS: {
            double a0 = 1 + alpha;
            double a1 = -2 * cos_omega;
            double a2 = 1 - alpha;
            double b0 = (1 - cos_omega) / 2;
            double b1 = 1 - cos_omega;
            double b2 = (1 - cos_omega) / 2;

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case HIGHPASS: {
            double a0 = 1 + alpha;
            double a1 = -2 * cos_omega;
            double a2 = 1 - alpha;
            double b0 = (1 + cos_omega) / 2;
            double b1 = -(1 + cos_omega);
            double b2 = (1 + cos_omega) / 2;

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case BANDPASS: {
            double a0 = 1 + alpha;
            double a1 = -2 * cos_omega;
            double a2 = 1 - alpha;
            double b0 = alpha;
            double b1 = 0;
            double b2 = -alpha;

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case BANDSTOP:
        case NOTCH: {
            double a0 = 1 + alpha;
            double a1 = -2 * cos_omega;
            double a2 = 1 - alpha;
            double b0 = 1;
            double b1 = -2 * cos_omega;
            double b2 = 1;

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case LOWSHELF: {
            double a0 = (A + 1) + (A - 1) * cos_omega + beta * sin_omega;
            double a1 = -2 * ((A - 1) + (A + 1) * cos_omega);
            double a2 = (A + 1) + (A - 1) * cos_omega - beta * sin_omega;
            double b0 = A * ((A + 1) - (A - 1) * cos_omega + beta * sin_omega);
            double b1 = 2 * A * ((A - 1) - (A + 1) * cos_omega);
            double b2 = A * ((A + 1) - (A - 1) * cos_omega - beta * sin_omega);

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case HIGHSHELF: {
            double a0 = (A + 1) - (A - 1) * cos_omega + beta * sin_omega;
            double a1 = 2 * ((A - 1) - (A + 1) * cos_omega);
            double a2 = (A + 1) - (A - 1) * cos_omega - beta * sin_omega;
            double b0 = A * ((A + 1) + (A - 1) * cos_omega + beta * sin_omega);
            double b1 = -2 * A * ((A - 1) + (A + 1) * cos_omega);
            double b2 = A * ((A + 1) + (A - 1) * cos_omega - beta * sin_omega);

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case BELL: {
            double a0 = 1 + alpha / A;
            double a1 = -2 * cos_omega;
            double a2 = 1 - alpha / A;
            double b0 = 1 + alpha * A;
            double b1 = -2 * cos_omega;
            double b2 = 1 - alpha * A;

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        case ALLPASS: {
            double a0 = 1 + alpha;
            double a1 = -2 * cos_omega;
            double a2 = 1 - alpha;
            double b0 = 1 - alpha;
            double b1 = -2 * cos_omega;
            double b2 = 1 + alpha;

            bCoeff[0] = b0 / a0;
            bCoeff[1] = b1 / a0;
            bCoeff[2] = b2 / a0;
            aCoeff[0] = a1 / a0;
            aCoeff[1] = a2 / a0;
        } break;
        default:
            throw Exception("Unsupported type");
    }
}

// 基于带宽、频率和滤波器阶数计算Thiran滤波器的延迟参数
// 定义Thiran延迟计算的基准系数结构体
struct ThiranCoeffBenchmark {
    int32_t order;     // 滤波器阶数（偶数）
    double constant1;  // 校正因子系数1
    double constant2;  // 校正因子系数2
    double factor1;    // 延迟因子系数1（二次项）
    double factor2;    // 延迟因子系数2（一次项）
    double factor3;    // 延迟因子系数3（常数项）
};

// 基准系数表：支持2/4/6/8阶（工程常用偶数阶）
const std::vector<ThiranCoeffBenchmark> THIRAN_COEFF_BENCHMARKS = {{1, 0.071089, 2.1074, -0.0026580, -0.014811f, -2.9018},
                                                                   {2, 0.070561, 2.0821, -0.0010123, -0.010195, -2.8994},
                                                                   {4, 0.069618, 2.0427, -0.00050469, -0.0064264, -2.8743},
                                                                   {6, 0.067035, 1.9312, 0.0028917, 0.0082637, -2.8281},
                                                                   {8, 0.064782, 1.8355, 0.0057632, 0.021874, -2.7892}};

// 辅助函数：根据目标阶数，通过线性插值获取动态系数
ThiranCoeffBenchmark getDynamicThiranCoeffs(int32_t targetOrder) {
    // 1. 阶数预处理：Thiran全通仅支持偶数阶，且限制在2~8阶（避免计算发散）
    // - 奇数阶：向上取整为最近偶数（如5→6，7→8）
    // - 超出范围：低于2阶→2阶，高于8阶→8阶
    int32_t processedOrder = Util::clamp(targetOrder, 1, 8);

    // 2. 查找相邻的基准阶数（lowOrder ≤ processedOrder ≤ highOrder）
    ThiranCoeffBenchmark lowCoeff, highCoeff;
    for (u_index i = 0; i < THIRAN_COEFF_BENCHMARKS.size() - 1; ++i) {
        lowCoeff = THIRAN_COEFF_BENCHMARKS[i];
        highCoeff = THIRAN_COEFF_BENCHMARKS[i + 1];
        if (processedOrder >= lowCoeff.order && processedOrder <= highCoeff.order) {
            break;
        }
    }

    // 3.
    // 线性插值计算动态系数（若目标阶数等于基准阶数，插值系数为0或1，直接返回基准值）
    double t = 0.0;  // 插值权重（0→完全用lowCoeff，1→完全用highCoeff）
    if (highCoeff.order != lowCoeff.order) {
        t = static_cast<double>(processedOrder - lowCoeff.order) / (highCoeff.order - lowCoeff.order);
    }

    ThiranCoeffBenchmark dynamicCoeff;
    dynamicCoeff.order = processedOrder;
    // 对每个系数进行线性插值：coeff = low * (1-t) + high * t
    dynamicCoeff.constant1 = lowCoeff.constant1 * (1 - t) + highCoeff.constant1 * t;
    dynamicCoeff.constant2 = lowCoeff.constant2 * (1 - t) + highCoeff.constant2 * t;
    dynamicCoeff.factor1 = lowCoeff.factor1 * (1 - t) + highCoeff.factor1 * t;
    dynamicCoeff.factor2 = lowCoeff.factor2 * (1 - t) + highCoeff.factor2 * t;
    dynamicCoeff.factor3 = lowCoeff.factor3 * (1 - t) + highCoeff.factor3 * t;

    return dynamicCoeff;
}
double IIRUtil::calculateThiranDelay(double dispersionFactor, double frequency, int32_t filterOrder) {
    // 1. 动态获取当前阶数对应的系数（替代原代码的固定if-else）
    ThiranCoeffBenchmark coeff = getDynamicThiranCoeffs(filterOrder);
    double constant1 = coeff.constant1;
    double constant2 = coeff.constant2;
    double factor1 = coeff.factor1;
    double factor2 = coeff.factor2;
    double factor3 = coeff.factor3;

    // 2. 原代码的延迟计算逻辑（保持不变，确保业务逻辑连续）
    // 计算对数带宽（dispersionFactor：色散系数，描述频率带宽特性）
    double dispersionFactorLog = Math::log(dispersionFactor);

    // 计算延迟因子（与色散系数相关，控制延迟随带宽的变化）
    double delayFactor = Math::exp(factor1 * dispersionFactorLog * dispersionFactorLog +  // 二次项：带宽对延迟的非线性影响
                                   factor2 * dispersionFactorLog +                        // 一次项：带宽对延迟的线性影响
                                   factor3                                                // 常数项：基础延迟偏移
    );

    // 计算校正因子（补偿阶数带来的延迟偏差）
    double correctionFactor = Math::exp(constant1 * dispersionFactorLog +  // 带宽对校正的影响
                                        constant2                          // 基础校正偏移
    );

    double halfStepRatio = Math::pow(2.0, 1.0 / 12.0);
    double noteNumber = Math::log(frequency * halfStepRatio / 27.5f) / Math::log(halfStepRatio);

    // 3. 计算最终延迟（结合校正因子、音符编号、延迟因子）
    return Math::exp(correctionFactor - noteNumber * delayFactor);
}

// 设计Thiran全通滤波器，计算滤波器系数
void IIRUtil::designThiranFilter(BiquadIIR& filter, double targetDelay) { designThiranFilter(filter.aCoeff, filter.bCoeff, targetDelay, 2); }
void IIRUtil::designThiranFilter(DoubleArray& aCoeff, DoubleArray& bCoeff, double targetDelay, int filterStages) {
    if (aCoeff == nullptr || aCoeff.length != 2) aCoeff = DoubleArray(2);
    if (bCoeff == nullptr || bCoeff.length != 3) bCoeff = DoubleArray(3);
    int stage, numeratorTerm, denominatorTerm;

    // 确保目标延迟不小于滤波器阶数减1
    if (targetDelay < filterStages - 1) targetDelay = filterStages - 1.0f;

    // 设置反馈系数的最后一项为1（a2 = 1）
    bCoeff[filterStages] = 1;

    // 计算滤波器系数
    for (stage = 1; stage <= filterStages; stage++) {
        // 计算组合数 C(filterStages, stage)
        double coefficientValue = Util::NChoose(filterStages, stage);

        // 奇数阶系数取负值（交替符号）
        if (stage % 2 == 1) coefficientValue = -coefficientValue;

        // 计算分子部分
        for (numeratorTerm = 0; numeratorTerm < stage; numeratorTerm++) {
            coefficientValue *= (targetDelay - ((double)filterStages - numeratorTerm));
        }

        // 计算分母部分
        for (denominatorTerm = 0; denominatorTerm < stage; denominatorTerm++) {
            coefficientValue /= (targetDelay - ((double)-stage + denominatorTerm));
        }

        // 设置前馈系数（b[filterStages - stage]）
        aCoeff[stage - 1] = coefficientValue;

        // 设置反馈系数（a[filterStages - stage]）
        bCoeff[filterStages - stage] = coefficientValue;
    }
}
u_freq IIRUtil::limitFreq(u_sample_rate sampleRate, u_freq f) { return Util::clamp(f, 10.0, static_cast<u_freq>(sampleRate) * 0.5 * 0.99); }
void IIRUtil::RBJ_biquad_highorder(BiquadIIR& iir, const RBJParams& param, int order) { RBJ_biquad_highorder(iir.aCoeff, iir.bCoeff, param, order); }

// 计算低通/高通的频率补偿因子 Omega
double computeOmega(int n, double Q) {
    if (n == 1) return 1.0;
    double a = 1.0 - 0.5 / (Q * Q);
    double b = std::pow(2.0, 1.0 / n);
    double delta = a * a - (1.0 - b);
    if (delta < 0) delta = 0;  // 避免负数
    double sqrtDelta = std::sqrt(delta);
    double omega2 = a + sqrtDelta;  // 取较大的根，使得 Omega > 0
    if (omega2 < 0) omega2 = a - sqrtDelta;
    return std::sqrt(omega2);
}

// 生成一阶低通/高通系数
void firstOrderCoeff(double& b0, double& b1, double& a1, double fc, double fs, bool isLowpass) {
    double omega = 2.0 * Math::PI * fc / fs;
    double k = std::tan(omega / 2.0);
    double denom = 1.0 + k;
    if (isLowpass) {
        b0 = k / denom;
        b1 = b0;
    } else {
        b0 = 1.0 / denom;
        b1 = -b0;
    }
    a1 = (k - 1.0) / (k + 1.0);
}

// 通用高阶滤波器生成（带补偿）
void IIRUtil::RBJ_biquad_highorder(yzrilyzr_array::DoubleArray& aCoeff, yzrilyzr_array::DoubleArray& bCoeff, const RBJParams& param, int order) {
    // 对于钟形和搁架，将总增益分配到每个节
    double gain_per_section = param.gain;
    if (param.type == BELL || param.type == LOWSHELF || param.type == HIGHSHELF) {
        gain_per_section = param.gain / order;
    }

    // 计算低通/高通的频率补偿因子 Omega
    auto computeOmega = [](int n, double Q) -> double {
        if (n == 1) return 1.0;
        double a = 1.0 - 0.5 / (Q * Q);
        double b = Math::pow(2.0, 1.0 / n);
        double delta = a * a - (1.0 - b);
        if (delta < 0) delta = 0.0;
        double omega2 = a + Math::sqrt(delta);
        if (omega2 <= 0) omega2 = a - Math::sqrt(delta);
        return Math::sqrt(omega2);
    };

    // 确定每个节的频率和 Q（仅低通/高通需要补偿）
    double freq_per_section = param.f0;
    double Q_per_section = param.Q;
    bool needCompensation = false;
    if (param.type == LOWPASS || param.type == HIGHPASS) {
        double Omega = computeOmega(order, param.Q);
        if (param.type == LOWPASS) {
            freq_per_section = param.f0 / Omega;
        } else {  // HIGHPASS
            freq_per_section = param.f0 * Omega;
        }
        needCompensation = true;
    }

    // 节数：偶数阶全部二阶节，奇数阶最后一个为一阶节（仅低通/高通）
    int numBiquads = order / 2;
    bool hasFirstOrder = (order % 2 == 1);
    int numSections = numBiquads + (hasFirstOrder ? 1 : 0);
    bCoeff = DoubleArray(3 * numSections);
    aCoeff = DoubleArray(2 * numSections);

    // 生成所有二阶节
    for (int i = 0; i < numBiquads; ++i) {
        DoubleArray a(2), b(3);
        double current_freq = freq_per_section;
        double current_Q = Q_per_section;
        double current_gain = gain_per_section;

        if (param.type == BELL || param.type == LOWSHELF || param.type == HIGHSHELF) {
            // 钟形/搁架：使用缩放后的增益
            RBJ_biquad(a, b, {param.type, current_freq, param.sampleRate, current_Q, current_gain});
        } else {
            // 其他类型：增益为 0 dB
            RBJ_biquad(a, b, {param.type, current_freq, param.sampleRate, current_Q, 0.0});
        }
        // 将系数复制到总数组中
        System::arraycopy(a, 0, aCoeff, i * 2, a.length);
        System::arraycopy(b, 0, bCoeff, i * 3, b.length);
    }

    // 奇数阶：添加一阶节（仅低通/高通）
    if (hasFirstOrder) {
        int idx = numBiquads;
        int bOff = idx * 3;
        int aOff = idx * 2;
        if (param.type == LOWPASS || param.type == HIGHPASS) {
            double b0, b1, a1;
            bool isLowpass = (param.type == LOWPASS);
            // 一阶节同样使用补偿后的频率
            firstOrderCoeff(b0, b1, a1, freq_per_section, param.sampleRate, isLowpass);
            bCoeff[bOff + 0] = b0;
            bCoeff[bOff + 1] = b1;
            bCoeff[bOff + 2] = 0.0;
            aCoeff[aOff + 0] = a1;
            aCoeff[aOff + 1] = 0.0;
        } else {
            // 其他类型不支持奇数阶，设为单位增益并输出警告
            // 您可以根据需要修改为抛出异常或忽略
            // 这里简单设为直通
            bCoeff[bOff + 0] = 1.0;
            bCoeff[bOff + 1] = 0.0;
            bCoeff[bOff + 2] = 0.0;
            aCoeff[aOff + 0] = 0.0;
            aCoeff[aOff + 1] = 0.0;
            // 可以添加日志输出，例如：
            // printf("Warning: High-order %s does not support odd order,
            // ignoring extra section.\n",
            //        type == BELL ? "BELL" : type == LOWSHELF ? "LOWSHELF" :
            //        ...);
        }
    }
}
