#pragma once

#include "ml.h"

#include "DrMdoCtlSeam.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamEnv : public ml::DrMdoCtlSeam
{
public:
	explicit DrMdoCtlSeamEnv(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamEnv() override;
	void FinalizeEnv();
	void UpdateEnv();
	void UpdateEnvRead();
	void UpdateEnvRenderLists();
	void UpdateEnvReadRequests();
	void RenderEnvPass(ml::DrMdoRenderPass InPass);
	ml::DrMdoSeamEnvChunk* AllocEnvChunk();
	void FreeEnvChunk(ml::DrMdoSeamEnvChunk* InChunk);
	void InitializeEnvChunk(ml::DrMdoSeamEnvChunk& InChunk);
};

MM_NAMESPACE_END()
