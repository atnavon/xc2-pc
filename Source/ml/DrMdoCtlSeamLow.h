#pragma once

#include "ml.h"

#include "DrMdoCtlSeamMpf.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamLow : public ml::DrMdoCtlSeamMpf
{
public:
	explicit DrMdoCtlSeamLow(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamLow() override;
	void FinalizeLow();
	void UpdateLow();
	void UpdateLowRead();
	void UpdateLowRenderLists();
	void UpdateLowReadRequests();
	bool UpdateLowReadRequests(const mm::Vec3& InReadPos);
	void RenderLowDepthPrepass();
	void RenderLowPass(ml::DrMdoRenderPass InPass);
	ml::DrMdoSeamLowChunk* AllocLowChunk();
	void FreeLowChunk(ml::DrMdoSeamLowChunk* InChunk);
	void InitializeLowChunk(ml::DrMdoSeamLowChunk& InChunk);
};

MM_NAMESPACE_END()
