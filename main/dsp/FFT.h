#pragma once
#include <cstdint>

#include "RingBuffer.h"
#include "array/Array.hpp"
#include "yzrutil.h"

namespace yzrilyzr_dsp {
enum FFTWindow {
    FFTW_RECTANGULAR,
    FFTW_HANN,
    FFTW_HAMMING,
    FFTW_CUSTOM,
};
EBCLASS(FFT) {
   private:
    int32_t M;
    yzrilyzr_array::SampleArray sinTable;
    yzrilyzr_array::SampleArray cosTable;
    yzrilyzr_array::SampleArray cpRe;
    yzrilyzr_array::SampleArray cpIm;
    yzrilyzr_array::SampleArray windowData;
    u_index fftLength;
    FFTWindow wType;
    u_sample applyWindow(u_sample src, u_index index);
    void computeM();
    void generateSinCosTable();
    void generateComplexArray();
    void deleteComplexArray();
    void generateWindow();

   public:
    FFT();
    FFT(u_index fftLength);
    ~FFT();
    void init(u_index fftLength);
    void fft();
    void ifft();
    // static void multiple(Complex * *a, Complex * *b, Complex * *output,
    // int32_t complexLength);
    void setComplex(u_index index, u_sample real, u_sample imag);
    void input(yzrilyzr_array::SampleArray & buffer);
    void outputMagnitude(yzrilyzr_array::SampleArray & buffer);
    void outputPhase(yzrilyzr_array::SampleArray & buffer);
    void inputRingBuffer(RingBufferSample * buffer, int32_t length);
    void setWindow(FFTWindow w);
    void setCustomWindow(const yzrilyzr_array::SampleArray& window);
    u_index getLength() const;
    inline u_sample phaseAt(u_index index) const;
    inline u_sample magnitudeAt(u_index index) const;
    inline u_sample realAt(u_index index) const;
    inline u_sample imagAt(u_index index) const;
    template <typename T>
    static void FFTCore(int32_t M, u_index fftLength, T* cpRe, T* cpIm, T* sinTable, T* cosTable) {
        u_index hLength = fftLength >> 1;
        u_index j = 0;
        for (u_index i = 0; i < fftLength; ++i) {
            if (i < j) {
                std::swap(cpRe[i], cpRe[j]);
                std::swap(cpIm[i], cpIm[j]);
            }
            u_index mm = hLength;
            while (j >= mm && mm > 0) {
                j -= mm;
                mm >>= 1;
            }
            j += mm;
        }

        int32_t m = 1;
        for (; m + 1 <= M; m += 2) {
            u_index q = 1u << (m - 1);           // 1/4 块长
            u_index la = q << 2;                 // 块长 = 2^(m+1)
            u_index mask = 1u << (M - (m + 1));  // 第 m+1 级 twiddle 步长

            for (u_index k = 0; k < q; ++k) {
                u_index r = k * mask;
                T c1 = cosTable[r], s1 = sinTable[r];  // Wk
                T c2 = c1 * c1 - s1 * s1;              // Wk²
                T s2 = (T)2 * c1 * s1;
                T c3 = c2 * c1 - s2 * s1;  // Wk³
                T s3 = c2 * s1 + s2 * c1;

                for (u_index n = k; n < fftLength; n += la) {
                    T x0r = cpRe[n], x0i = cpIm[n];
                    T x1r = cpRe[n + q], x1i = cpIm[n + q];
                    T x2r = cpRe[n + 2 * q], x2i = cpIm[n + 2 * q];
                    T x3r = cpRe[n + 3 * q], x3i = cpIm[n + 3 * q];

                    // 输入侧乘 twiddle（DIT）
                    T a1r = x1r * c2 - x1i * s2, a1i = x1r * s2 + x1i * c2;  // x1 * Wk²
                    T a2r = x2r * c1 - x2i * s1, a2i = x2r * s1 + x2i * c1;  // x2 * Wk
                    T a3r = x3r * c3 - x3i * s3, a3i = x3r * s3 + x3i * c3;  // x3 * Wk³

                    T u0r = x0r + a1r, u0i = x0i + a1i;
                    T u1r = x0r - a1r, u1i = x0i - a1i;

                    // v[n]
                    cpRe[n] = u0r + a2r + a3r;
                    cpIm[n] = u0i + a2i + a3i;
                    // v[n+2q]
                    cpRe[n + 2 * q] = u0r - a2r - a3r;
                    cpIm[n + 2 * q] = u0i - a2i - a3i;
                    // v[n+q]   = u1 - j·a2 + j·a3
                    cpRe[n + q] = u1r + a2i - a3i;
                    cpIm[n + q] = u1i - a2r + a3r;
                    // v[n+3q]  = u1 + j·a2 - j·a3
                    cpRe[n + 3 * q] = u1r - a2i + a3i;
                    cpIm[n + 3 * q] = u1i + a2r - a3r;
                }
            }
        }

        // M 为奇数时，最后剩一级 radix-2
        if (m == M) {
            u_index lb = 1u << (m - 1);
            u_index mask = 1u << (M - m);
            for (u_index k = 0; k < lb; ++k) {
                T s = sinTable[k * mask], c = cosTable[k * mask];
                for (u_index n = k; n < fftLength; n += (lb << 1)) {
                    T c2r = cpRe[n + lb], c2i = cpIm[n + lb];
                    T c1r = cpRe[n], c1i = cpIm[n];
                    T rr = c2r * c - c2i * s;
                    T ri = c2r * s + c2i * c;
                    cpRe[n + lb] = c1r - rr;
                    cpIm[n + lb] = c1i - ri;
                    cpRe[n] = c1r + rr;
                    cpIm[n] = c1i + ri;
                }
            }
        }
    }
};
}  // namespace yzrilyzr_dsp