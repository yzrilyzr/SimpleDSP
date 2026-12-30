//#pragma once
//#include "DSP.h"
//#include "FFT.h"
//#include "RingBuffer.h"
//#include "type/Complex.h"
//#include "yzrutil.h"
//
//namespace yzrilyzr_dsp {
//ECLASS(FFTConvolve, public DSP) {
//   private:
//    RingBufferSample *buffer;
//    yzrilyzr_type::Complex **convolver;
//    yzrilyzr_type::Complex **input;
//    yzrilyzr_type::Complex **output;
//    u_sample **scTable;
//    int M;
//    int32_t length;
//
//   public:
//    ~FFTConvolve();
//    FFTConvolve(yzrilyzr_type::Complex * *convolver, int32_t length);
//    u_sample procDsp(u_sample v) override;
//    void init(u_sample_rate sampleRate) override;
//    void resetMemory() override;
//    DSPPtr newInstance() override;
//    // void setConvolve(Complex **convolver);
//};
//}  // namespace yzrilyzr_dsp