#pragma once

#include "tt.h"

#include "fw/UpdatableObj.h"

#include "mm/Queue.h"

MM_NAMESPACE(tt)

class MinigameObj : public fw::UpdatableObj
{
public:
	MM_RTTI_CHILD(MinigameObj, fw::UpdatableObj);

	static uint32 Create(ui::ObjHandle InObjHandle);

	explicit MinigameObj(uint8 InGroupIndex, uint8 InLayerIndex, uint32 InHandle, ui::ObjHandle InObjHandle);
	virtual ~MinigameObj() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void UpdateMinigame(const fw::UpdateInfo& InUpdateInfo, void* InDrawBuffer);
	bool DispResult();

private:
	fw::CommonResource* Resource = nullptr;
	fw::SoundResource* SoundResource = nullptr;
	ui::ObjHandle ScrHandle;
	layer::Obj* LayerMemObj = nullptr;
	tt::Minigame* Minigame = nullptr;
	float PendingFrame = 0.5f;
	GfMenuCallContext* GetItemCallContext = nullptr;
	mm::Queue<tt::ResultItem> ResultItems;
};

MM_NAMESPACE_END()
