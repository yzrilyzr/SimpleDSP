#pragma once
#include "DSP3D.h"
#include "FFTConvolve.h"
#include "FIR.h"
#include "RingBuffer.h"
#include "array/Array.hpp"
#include "array/Arrays.h"
#include "yzrutil.h"

namespace yzrilyzr_io {
class InputStream;
}
namespace yzrilyzr_dsp {
ECLASS(HRIR, public DSP3D) {
   private:
    int32_t azLength = 0;
    int32_t elLength = 0;
    int32_t channels = 0;
    int32_t cvLength = 0;
    u_sp<yzrilyzr_array::SampleArray> hrirSrc = nullptr;
    u_sp<yzrilyzr_array::SampleArray> hrir = nullptr;
    FIR lFilter;
    FIR rFilter;
    u_sample_rate hrirSampleRate = 0;

   public:
    HRIR() {}
    HRIR(u_sp<yzrilyzr_array::SampleArray> hrir, int32_t azLength, int32_t elLength, int32_t channels, int32_t cvLength, u_sample_rate hrirSampleRate);
    u_sample procDsp(u_sample v) override;
    void init(u_sample_rate sampleRate) override;
    void resetMemory() override;
    DSPPtr newInstance() override;
    ~HRIR();
    void cloneParam(DSP * obj1) override;
    void posChange() override;
    yzrilyzr_lang::String toString() const override;
    //
    u_index getHRIRIndex(int32_t az, int32_t el);
    int azimuthIndex(u_sample azimuth);
    int elevationIndex(u_sample elevation);
    void findNeighborsAndWeights(u_sample azimuth, u_sample elevation, int aziIndices[2], int eleIndices[2], u_sample aziWeights[2], u_sample eleWeights[2]);
    static u_sample pvaldeg(u_sample angle);  // 映射到[-90,270)
    static u_sp<HRIR> parseHRIR(yzrilyzr_io::InputStream & inp);
    void visitNode(yzrilyzr_util::ClassRegister * parent, const yzrilyzr_util::NodeVisitor<yzrilyzr_util::ClassRegister*>& v) override;
};
}  // namespace yzrilyzr_dsp