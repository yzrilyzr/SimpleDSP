#pragma once
#include <cstdint>
#include "yzrutil.h"
#include "RingBuffer.h"
#include "array/Array.hpp"

namespace yzrilyzr_dsp{
	enum FFTWindow{
		FFTW_RECTANGULAR,
		FFTW_HANN,
		FFTW_HAMMING,
		FFTW_CUSTOM,
	};
	EBCLASS(FFT){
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
	//static void multiple(Complex * *a, Complex * *b, Complex * *output, int32_t complexLength);
	void setComplex(u_index index, u_sample real, u_sample imag);
	void input(yzrilyzr_array::SampleArray & buffer);
	void outputMagnitude(yzrilyzr_array::SampleArray & buffer);
	void outputPhase(yzrilyzr_array::SampleArray & buffer);
	void inputRingBuffer(RingBufferSample * buffer, int32_t length);
	void setWindow(FFTWindow w);
	void setCustomWindow(const yzrilyzr_array::SampleArray & window);
	u_index getLength()const;
	inline u_sample phaseAt(u_index index) const;
	inline u_sample magnitudeAt(u_index index) const;
	inline u_sample realAt(u_index index) const;
	inline u_sample imagAt(u_index index) const;
	};
}