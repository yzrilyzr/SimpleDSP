#include "Simple3DDelayer.h"

#include "dsp/BufferDelayer.h"
#include "dsp/IIRUtil.h"
#include "lang/StringFormat.hpp"
#include "util/Util.h"

using namespace yzrilyzr_lang;
using namespace yzrilyzr_util;
using namespace yzrilyzr_dsp;
u_sample Simple3DDelayer::procDsp(u_sample v) {
    if (channel == 0) {
        lDelayBuf.ensureCapacity(lDelay);
        lDelayBuf.write(v);
        return BufferDelayer::cubicSplineDelay(lDelayBuf, lDelay);
    } else if (channel == 1) {
        rDelayBuf.ensureCapacity(rDelay);
        rDelayBuf.write(v);
        return BufferDelayer::cubicSplineDelay(rDelayBuf, rDelay);
    }
    return 0;
}
void Simple3DDelayer::init(u_sample_rate sampleRate) { this->sampleRate = sampleRate; }
void Simple3DDelayer::resetMemory() {
    lDelayBuf.fill(0);
    rDelayBuf.fill(0);
}
DSPPtr Simple3DDelayer::newInstance() { return mksp<Simple3DDelayer>(); }
void Simple3DDelayer::cloneParam(DSP* obj1) {
    if (auto other = U_INSTANCE_OF(Simple3DDelayer, obj1)) {
        x = other->x;
        y = other->y;
        z = other->z;
        yaw = other->yaw;
        pitch = other->pitch;
        distance = other->distance;
    }
}
void Simple3DDelayer::posChange() {
    u_sample speed_sound = 343;
    u_sample halfHeadWidth = 0.1;
    u_sample tmp = y * y + z * z;
    u_sample xx = (x + halfHeadWidth);
    lDelay = Math::sqrt(xx * xx + tmp) / speed_sound * sampleRate;
    xx = (x - halfHeadWidth);
    rDelay = Math::sqrt(xx * xx + tmp) / speed_sound * sampleRate;
}
String Simple3DDelayer::toString() const { return StringFormat::object2string("Simple3DDelayer"); }
