#pragma once

#include "gf.h"

#include "GfObjCommon.h"
#include "GfSingleton.h"
#include "IGfEvent.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"
#include "mm/InlinePool.h"

MM_NAMESPACE(gf)

struct GfObjModelSpeedInfo
{
	bool bDirty = false;
	float Speed = 1.0f;
};

class GfObjManager : public GfSingleton<GfObjManager>, public IGfEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void AddListener(IGfObjListener* InListener, GfObjEventType InType);
	static void RemoveListener(IGfObjListener* InListener);
	static void UpdateLoad(GfObjHandle InObjHandle);
	static void UpdateDestroy();
	static void UpdateModelSpeedRequests();
	static void UpdateLayerPauseObjects();
	static void UpdateFirstObjects();
	static void ResetModelSpeedRequests();
	static void UpdateApplyParam(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateCameraFade(GfObjHandle InObjHandle, float InDeltaFrame);
	static GfObjHandle CreateHandle(uint32 InIndex, uint32 InFixedIndex);
	static GfObjHandle CreateObj(GfObjType InType, const GfObjParams& InParams);
	static void CreateProperty(GfObjHandle InObjHandle);
	static void DestroyObj(GfObjHandle InObjHandle, bool bInMultiBind);
	static void DestroyFollowObj(GfObjHandle InObjHandle);
	static void DestroyLayerObj(GfObjLayer InLayer);
	static void DestroyAllObj(bool bInExcludeMap);
	static void AddApplyParamObj(GfObjHandle InObjHandle);
	static void AddApplyParamObj(GfObj* InObj);
	static void AddHandle(GfObjHandle InObjHandle);
	static void CallEvent(GfObjEventType InType, GfObjHandle InObjHandle);
	static void SetStateLoad(GfObjHandle InObjHandle);
	static void SetStateUpdate(GfObjHandle InObjHandle);
	static void SetStateDestroy(GfObjHandle InObjHandle);
	static bool IsFinishLoadState(GfObjAcc& InObjAcc, bool bInStay);
	static bool IsExistLayerObj(GfObjLayer InLayer);
	static bool IsExistDestroyObj(bool bInExcludeMap);
	static bool IsSuspendUpdate();
	static void RequestModelSpeed(GfObjLayer InLayer, float InSpeed);
	static void AddFollowObj(GfObjHandle InObjHandle);
	static void EnterStayObj(GfObjHandle InObjHandle);
	static void GetObjList(mm::InlineVector<GfObjHandle, 768>& OutObjList);
	static bool GetFollowObj(mm::InlineVector<GfObjHandle, 768>& OutObjList, GfObjHandle InObjHandle);
	static bool GetWaitingMultiBindObj(mm::InlineVector<GfObjHandle, 768>& OutObjList, uint32 InMultiBindId);
	static void SetMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId, uint32 InCapacity, bool bInNoDestroy);
	static void DestroyMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId);
	static void LoadedMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId);
	static void UnloadedMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId);
	static GfAssetMultiBind* GetMultiBind(GfObjHandle InObjHandle);
	static GfAssetMultiBind* GetMultiBind(uint32 InMultiBindId);
	static const mm::InlineList<GfObjHandle, 32>* GetMultiBindList(GfObjHandle InObjHandle);
	static bool IsValidMultiBind(uint32 InMultiBindId);
	static GfObjInfo* GetObjInfo(GfObjHandle InObjHandle);
	static GfObjHandle GetFixedObjHandle(uint32 InIndex);
	static uint32 GetObjCapacity(GfObjType InObjType);
	static uint32 GetObjCount(GfObjType InObjType);
	static uint32 GetSetupObjCountByEnemyArrangeId(uint32 InArrangeId);

	GfObjManager();
	virtual ~GfObjManager() override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;

private:
	bool bSuspendUpdate = false;
	mm::FixedCounter<uint32, 1, 0xFFFFE> HandleCounter;
	uint16 ObjCounts[GfObjType_COUNT] = {};
	GfObjModelSpeedInfo ModelSpeedRequests[fw::LAYER_MAX] = {};
	mm::InlineList<GfObjHandle, 4096> LoadObjHandles;
	mm::InlineList<GfObjHandle, 2048> UpdateObjHandles;
	mm::InlineList<GfObjHandle, 4096> DestroyObjHandles;
	mm::InlineList<GfObjHandle, 2048> PendingDestroyObjHandles;
	mm::InlineList<GfObjHandle, 2048> ApplyParamObjHandles;
	mm::InlineList<GfObjHandle, 4096> LayerPauseObjHandles;
	mm::InlineList<GfObjHandle, 4096> FirstObjHandles;
	mm::InlineList<GfObjHandle, 256> FollowObjHandles;
	mm::InlineList<GfAssetMultiBind*, 64> MultiBinds;
	mm::InlinePool<GfObjInfo, 4096, 256> ObjInfoPool;
};

MM_NAMESPACE_END()
