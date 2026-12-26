#pragma once

#include "gmk.h"

#include "gf/IGfEvent.h"
#include "gf/IGfObjListener.h"

#include "mm/FixedVector.h"

MM_NAMESPACE(gmk)

struct DmgPhantomTargetInfo
{
	GfObjHandle ObjHandle;
	uint32 DmgGimmickId = 0;
	float Elapsed = 0.0f;
};

class DmgPhantomManager : public IGfObjListener, public IGfEvent
{
public:
	DmgPhantomManager();
	virtual ~DmgPhantomManager() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	virtual void IGfEvent_PartyMover(GfObjHandle InObjHandle, bool bInEnable) override;
	void Create();
	void Dispose();
	void Update(float InDeltaTime);
	void AddTargetInfo(GfObjHandle InGameObjHandle);
	void RemoveTargetInfo(GfObjHandle InGameObjHandle);
	bool IsObjInside(GfObjHandle InGameObjHandle) const;

private:
	mm::FixedVector<gmk::DmgPhantomTargetInfo> TargetInfos;
};

MM_NAMESPACE_END()
