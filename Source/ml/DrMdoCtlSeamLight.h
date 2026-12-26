#pragma once

#include "ml.h"

#include "DrMdoCtlSeamLow.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamLight : public ml::DrMdoCtlSeamLow
{
public:
	explicit DrMdoCtlSeamLight(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamLight() override;
	void FinalizeLight();
	void UpdateLight();
	void UpdateLightRead();
	void UpdateLightReadRequests();
	ml::DrMdoSeamLightChunk* AllocLightChunk();
	void FreeLightChunk(ml::DrMdoSeamLightChunk* InChunk);
	void InitializeLightChunk(ml::DrMdoSeamLightChunk& InChunk);
};

MM_NAMESPACE_END()
