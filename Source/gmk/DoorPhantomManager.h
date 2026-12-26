#pragma once

#include "gmk.h"

#include "gf/IGfObjListener.h"

#include "mm/FixedVector.h"

MM_NAMESPACE(gmk)

class DoorPhantomManager : public IGfObjListener
{
public:
	DoorPhantomManager();
	virtual ~DoorPhantomManager() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	void Create();
	void Dispose();
	void Update(float InDeltaTime);
	void AddTargetInfo(GfObjHandle InGameObjHandle);
	void RemoveTargetInfo(GfObjHandle InGameObjHandle);

private:
	mm::FixedVector<GfObjHandle> GameObjHandles;
};

MM_NAMESPACE_END()
