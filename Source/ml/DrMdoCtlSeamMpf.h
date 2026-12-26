#pragma once

#include "ml.h"

#include "DrMdoCtlSeamInst.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamMpf : public ml::DrMdoCtlSeamInst
{
public:
	explicit DrMdoCtlSeamMpf(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamMpf() override;
	void FinalizeMpf();
	void UpdateMpf();
	void UpdateMpfRead();
	void UpdateMpfRenderLists();
	void UpdateMpfReadRequests();
	bool UpdateMpfReadRequests(const mm::Vec3& InReadPos);
	void RenderMpfDepthPrepass();
	void RenderMpf();
	ml::DrMdoSeamMpfChunk* AllocMpfChunk();
	void FreeMpfChunk(ml::DrMdoSeamMpfChunk* InChunk);
	void InitializeMpfChunk(ml::DrMdoSeamMpfChunk& InChunk);
};

MM_NAMESPACE_END()
