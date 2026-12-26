#pragma once

#include "gf.h"

#include "GfFieldObjCollectEffect.h"
#include "GfFieldObjSe.h"
#include "GfSingleton.h"
#include "IGfEvent.h"
#include "IGfObjListener.h"

#include "mm/InlineList.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfDropItemParam
{
	float Height;
	float HeightRand;
	float Distance;
	float DistanceRand;
	float Time;
	float SpeedAtten;
	float YawRand;
	float LifeTime;
	float FlashTime;
	float FlashInterval1;
	float FlashInterval2;
	float VanishTime1;
	float VanishTime2;
	float Radius;
	float InitHeight;
	float StartScale;
	float EndScale;
	float ScaleTime;
	bool bSpin;
	float SpinSpeed;
	float SpinStartTime;
	uint32 SpinBounceStart;
	uint32 BounceMax;
};

class GfFieldObjManager : public GfSingleton<GfFieldObjManager>, public IGfObjListener, public IGfEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void RegisterDropItem(GfFieldObjDropItem* InDropItem);
	static void LeaveGameField(GfObjHandle InObjHandle);
	static void DestroyObj();
	static void SetDropItemForceCollect(float InRadius, bool bInHealPotion);
	static const GfDropItemParam* GetDropItemParam(uint32 InParamId);
	static float GetDropItemExtraCollectDistance();
	static float GetDropItemForceCollectRadius(bool bInHealPotion);
	static bool IsExistObj();
	static GfFieldObjCollectEffect& GetCollectEffect();
	static GfFieldObjSe& GetSe();

	GfFieldObjManager();
	virtual ~GfFieldObjManager() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	virtual void IGfEvent_GameObjLeave(GfObjHandle InObjHandle) override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	void UpdateParams();
	void UpdateEnhanceEffect();

private:
	bool bUpdate = true;
	float DropItemExtraCollectDistance = 0.0f;
	float DropItemForceCollectRadius = 0.0f;
	bool bDropItemForceCollectHealPotion = false;
	GfFieldObjCollectEffect CollectEffect;
	GfFieldObjSe Se;
	mm::InlineList<GfFieldObjDropItem*, 1024> DropItems;
	mm::InlineList<GfFieldObjDropItem*, 1024> PendingAddDropItems;
	mm::Vector<GfDropItemParam> DropItemParams;
};

MM_NAMESPACE_END()
