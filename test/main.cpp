#include "dsp/FFT.h"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_array;
using namespace yzrilyzr_dsp;
using namespace std;
int main() {
    const int len  = 16;
    FFT fft(len);
    SampleArray sample(len);
    SampleArray mag(len);
    SampleArray pha(len);
    for (int i = 0; i < len;i++) {
        sample[i] = static_cast<float>(Math::sin<double>(i) * 256.0);
    }
    fft.input(sample);
    fft.fft();
    fft.outputMagnitude(mag);
    fft.outputPhase(pha);
    std::cout << toString(sample) << std::endl;
    std::cout << toString(mag) << std::endl;
    std::cout << toString(pha) << std::endl;

    return 0;
}