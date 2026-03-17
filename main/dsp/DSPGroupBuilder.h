#pragma once
#include "yzrutil.h"
#include "DSP.h"
#include "DSPGroup.h"
#include "FilterPassType.h"

namespace yzrilyzr_dsp{
	EBCLASS(DSPGroupBuilder){
	private:
		u_sp<DSPGroup> ptr=nullptr;
	public:
		static constexpr int TYPE_CHAIN=0;//链式，头尾相连
		static constexpr int TYPE_PARALLEL=1;//并行，输入并联、输出并联
		DSPGroupBuilder & begin(int type);//可随时切换类型
		DSPGroupBuilder & add(DSPPtr d);//添加到当前组
		DSPGroupBuilder & biquad(u_sample_rate sampleRate, FilterPassType type, u_freq f1,u_sample q, u_sample gain);
		u_sp<DSPGroup> build();
	};
}