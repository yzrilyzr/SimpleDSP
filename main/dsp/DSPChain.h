#pragma once
#include "yzrutil.h"
#include "DSPGroup.h"

namespace yzrilyzr_dsp{
	ECLASS(DSPChain, public DSPGroup){
	public:
	u_sample procDsp(u_sample v) override{
		for(auto & d : dsps){
			if(d == nullptr) continue;
			v=d->procDsp(v);
		}
		return v;
	}
	void procBlock(u_sample * input, u_sample * output, u_index length)override{
		for(auto & d : dsps){
			if(d == nullptr) continue;
			d->procBlock(input, output, length);
		}
	}
	DSPChain() :DSPGroup(){}
	DSPChain(std::vector<DSPPtr> &dsps1) :DSPGroup(dsps1){}
	DSPPtr cloneDSP()override{
		std::vector<DSPPtr> dsps1;
		for(auto & d : dsps){
			if(d)dsps1.push_back(DSPPtr(d->cloneDSP()));
		}
		return mksp < DSPChain>(dsps1);
	}
	yzrilyzr_lang::String toString()const override;
	U_CLASS_INFO_B(DSPChain, DSPGroup)
	};
}