#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoPosNodeAnim : public mm::NoCopy
{
public:
	void Initialize(const ml::bin::DrMdoPosNodeAnimData* InBinData);
	void Eval(uint32 InAnimationIndex, float InTime, void* InBuffer);
	mm::Quat EvalRotation(const ml::bin::DrMdoPosNodeAnimNode* InBinNode, float InTime) const;
	float EvalHermite(const ml::bin::DrMdoPosNodeAnimChannel* InBinChannel, float InTime) const;
	void SetEtcBufferIndex(uint32 InIndex);
	uint32 GetMatrixCount(uint32 InAnimationIndex) const;
	uint32 GetEtcBufferIndex() const;

private:
	const ml::bin::DrMdoPosNodeAnimData* BinData = nullptr;
	const ml::bin::DrMdoPosNodeAnim* BinAnimations = nullptr;
	uint32 AnimationCount = 0;
	uint32 EtcBufferIndex = 0;
};

MM_NAMESPACE_END()
