#pragma once

#include "ml.h"

#include "DrMdoSeamResource.h"

#include "grlib/Texture.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoSeamTexture : public DrMdoSeamResource
{
public:
	explicit DrMdoSeamTexture(uint16 InIndex);
	virtual ~DrMdoSeamTexture();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(ml::DrMdoSeamReadMemManager& InReadMemManager);
	void Finalize();
	void InitializeHighResResource(ml::DrMdoSeamReadBuffer* InReadBuffer);
	void InitializeHighRes(ml::DrMdoSeamReadMemManager& InReadMemManager);
	void SetHighRes(bool bInEnable);
	float IncreaseMidResReleaseElapsed(float InDeltaFrame);
	void ResetMidResReleaseElapsed();
	float IncreaseHighResReleaseElapsed(float InDeltaFrame);
	void ResetHighResReleaseElapsed();
	grlib::Texture* GetTexture();
	bool SupportsHighRes();
	bool HasHighResData();
	bool IsHighRes();
	uint32 GetMidResDataSize();
	uint32 GetHighResDataSize();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamTexture);
	grlib::Texture Texture;
	float MidResReleaseElapsed = 0.0f;
	float HighResReleaseElapsed = 0.0f;
	ml::DrMdoSeamReadBuffer* HighResReadBufferObj = nullptr;
};

MM_NAMESPACE_END()
