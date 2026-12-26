#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfObjListener.h"

#include "mm/InlineList.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

MM_FORWARD_DECL(using GfGameObjList = mm::InlineList<GfObjHandle, 1024>);

struct GfGameObjInOutInfo
{
	GfObjHandle ObjHandle;
	float FadeDuration;
	float FadeAlpha;
	float FadeOutElapsed;
	bool bEnable;
	bool bNew;
	bool bFadeOutEffect;
};

struct GfGameObjOutEffect
{
	GfObjHandle ObjHandle;
	GfAttribute Attribute = GfAttribute_None;
};

class GfGameObjManager : public GfSingleton<GfGameObjManager>, public IGfObjListener
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void EnterStayObj(GfObjHandle InObjHandle);
	static void EnterStayObjWithVolumeFade(GfObjHandle InObjHandle);
	static void EnterStayObjMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void EnterStayObjMountWithVolumeFade(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot);
	static void SetupEnterGameObj(GfObjHandle InObjHandle, float InFadeDuration);
	static void SetupEnterGameObjMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, float InFadeDuration);
	static void SetupLeaveGameObj(GfObjHandle InObjHandle, float InFadeDuration);
	static void SetupLeaveGameObjMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, float InFadeDuration);
	static void DestroyGameObj(GfObjHandle InObjHandle, float InFadeDuration);
	static void DestroyGameObjWithAttribute(GfObjHandle InObjHandle, GfAttribute InFadeAttribute, float InFadeDuration);
	static void DeadGameObj(GfObjHandle InObjHandle, bool bInFadeEffect, GfAttribute InAttribute);
	static bool IsEnterGameObj(GfObjHandle InObjHandle);
	static bool IsLeaveGameObj(GfObjHandle InObjHandle);
	static bool IsValidGameObj(GfObjHandle InObjHandle, bool bInIncludeEntering);
	static bool IsDestroyGameObj(GfObjHandle InObjHandle);
	static bool IsEmpty();
	static GfGameObjList* GetObjList(GfObjType InObjType);
	static GfGameObjList* GetEnemyBladeObjList();
	static uint32 GetObjCountByEnemyArrangeId(uint32 InArrangeId);

	GfGameObjManager();
	virtual ~GfGameObjManager() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	void AddGameObj(GfObjHandle InObjHandle);
	void RemoveGameObj(GfObjHandle InObjHandle);
	void EnableGameObj(GfObjAcc& InObjAcc, bool bInEnable);
	void AddInObj(GfObjHandle InObjHandle, float InDuration);
	bool AddOutObj(GfObjHandle InObjHandle, float InDuration, bool bInMultiBind);
	void UpdateEnterLeave(const fw::UpdateInfo& InUpdateInfo);
	void UpdateEnable(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc);
	bool UpdateFadeIn(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc, const fw::UpdateInfo& InUpdateInfo);
	bool UpdateFadeOut(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc, const fw::UpdateInfo& InUpdateInfo);
	void UpdateCameraFade(const GfGameObjList& InObjList, const mm::Vec3& InCameraPos);
	void SetupFadeOutEffect(GfGameObjInOutInfo& InObjInfo, GfObjAcc& InObjAcc);
	void FlushEvents();
	void UpdateObjProperty();
	GfGameObjList* GetObjList(GfObjType InObjType, GfObjHandle InObjHandle);

private:
	GfGameObjList DriverList;
	GfGameObjList BladeList;
	GfGameObjList EnemyList;
	GfGameObjList EnemyBladeList;
	GfGameObjList NpcList;
	GfGameObjList MobList;
	GfGameObjList GimmickList;
	GfGameObjList FieldObjList;
	GfGameObjList DriverWeaponList;
	GfGameObjList ExtraList;
	GfGameObjList EnemyWeaponList;
	GfGameObjList EventObjList;
	GfGameObjList BelongingList;
	GfGameObjList OtherList;
	mm::InlineList<GfGameObjInOutInfo, 1024> EnterObjs;
	mm::InlineList<GfGameObjInOutInfo, 1024> LeaveObjs;
	mm::InlineVector<GfObjHandle, 1024> EnterObjHandles;
	mm::InlineVector<GfObjHandle, 1024> LeaveObjHandles;
	mm::InlineList<GfGameObjOutEffect, 256> FadeEffects;
};

MM_NAMESPACE_END()
