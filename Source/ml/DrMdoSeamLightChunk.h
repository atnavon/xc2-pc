#pragma once

#include "ml.h"

#include "DrMdoSeamResource.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoSeamLightChunkFlag : uint8
{
	DrMdoSeamLightChunkFlag_Release,
	DrMdoSeamLightChunkFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamLightChunkFlag, DrMdoSeamLightChunkFlags);

class DrMdoSeamLightChunk : public ml::DrMdoSeamResource
{
public:
	explicit DrMdoSeamLightChunk(uint16 InIndex);
	virtual ~DrMdoSeamLightChunk();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize();
	void Finalize();
	bool Update(ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance);
	ml::DrEnvLightPack* GetLightPack();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamLightChunk);
	ml::DrMdoSeamLightChunkFlags Flags;
	float ReleaseElapsed = 0.0f;
	ml::DrEnvLightPack* LightPack = nullptr;
};

MM_NAMESPACE_END()
