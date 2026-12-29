#include "GfObjManager.h"

#include "GfAppend.h"
#include "GfAssetManager.h"
#include "GfAssetMultiBind.h"
#include "GfDataObjAcc.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjProperty.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfObjVolumeFade.h"
#include "IGfObjListener.h"

#include "fw/UpdatableObjManager.h"

#include "mm/InlineList.h"

struct GfObjListenerInfo
{
	IGfObjListener* Listener = nullptr;
	GfObjEventType Type = GfObjEventType_All;
};

static mm::InlineList<GfObjListenerInfo, 256> EventListenerInfos;

void GfObjManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	UpdateLoad(GfObjHandle());
	UpdateDestroy();
	UpdateModelSpeedRequests();
}

void GfObjManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	UpdateLayerPauseObjects();
	UpdateFirstObjects();
	UpdateApplyParam(InUpdateInfo);
	ResetModelSpeedRequests();
}

void GfObjManager::AddListener(IGfObjListener* InListener, GfObjEventType InType)
{
	GfObjListenerInfo& Info = EventListenerInfos.Add();

	Info.Listener = InListener;
	Info.Type = InType;
}

void GfObjManager::RemoveListener(IGfObjListener* InListener)
{
	EventListenerInfos.RemoveWhere([InListener](const GfObjListenerInfo& IterInfo)
	{
		return IterInfo.Listener == InListener;
	});
}

void GfObjManager::UpdateLoad(GfObjHandle InObjHandle)
{
	mm::InlineList<GfObjHandle, 1024> DestroyObjHandles;
	mm::InlineList<GfObjHandle, 1024> CreateObjHandles;

	for (auto Iter = This->LoadObjHandles.Iter(); Iter; ++Iter)
	{
		GfObjHandle ObjHandle = *Iter;

		if (InObjHandle and ObjHandle != InObjHandle)
		{
			continue;
		}

		GfObjAcc ObjAcc(ObjHandle);

		if (not ObjAcc)
		{
			Iter.RemoveCurrent();

			continue;
		}

		if (not ObjAcc.TestFlag(GfObjFlag_Destroy) and GfManager::IsDestroyNow())
		{
			GfObjUtil::Destroy(ObjHandle);
		}

		GfAssetHandle AssetHandle = ObjAcc.GetAssetHandle();

		if (ObjAcc.TestFlag(GfObjFlag_Destroy) or ObjAcc.TestFlag(GfObjFlag_Out) or GfAssetManager::IsDestroy(AssetHandle))
		{
			Iter.RemoveCurrent();

			DestroyObjHandles.Add(ObjHandle);
		}
		else if (GfAssetManager::IsLoaded(AssetHandle))
		{
			GfAssetManager::SetupStreamObj(AssetHandle);

			if (IsFinishLoadState(ObjAcc, InObjHandle != GfObjHandle()))
			{
				Iter.RemoveCurrent();

				CreateObjHandles.Add(ObjHandle);

				if (not ObjAcc.IsDisp(GfObjDispFlag_LayerPause))
				{
					This->LayerPauseObjHandles.Add(ObjHandle);
				}
			}
		}
	}

	for (GfObjHandle DestroyObjHandle : DestroyObjHandles)
	{
		GfObjInfo* ObjInfo = GetObjInfo(DestroyObjHandle);

		GfAssetManager::DestroyAsset(ObjInfo->AssetHandle);

		ObjInfo->AssetHandle = GfAssetHandle();

		SetStateDestroy(DestroyObjHandle);
	}

	for (auto Iter = CreateObjHandles.Iter(); Iter; ++Iter)
	{
		GfObjHandle CreateObjHandle = *Iter;

		if (GfObjFactory::LoadedAsset(CreateObjHandle))
		{
			SetStateLoad(CreateObjHandle);

			Iter.RemoveCurrent();
		}
		else
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(CreateObjHandle);

			GfAssetManager::EnableGameResource(AssetHandle);
		}
	}

	for (GfObjHandle CreateObjHandle : CreateObjHandles)
	{
		GfObjFactory::CreateComponent(CreateObjHandle);

		SetStateUpdate(CreateObjHandle);
		CallEvent(GfObjEventType_CreateEnd, CreateObjHandle);

		GfObjAcc ObjAcc(CreateObjHandle);

		if (ObjAcc.IsRebuild())
		{
			ObjAcc.SetFlag(GfObjFlag_Rebuild, false);
		}

		if (ObjAcc.TestFlag(GfObjFlag_Staying))
		{
			ObjAcc.SetFlag(GfObjFlag_Staying, false);
		}
	}
}

void GfObjManager::UpdateDestroy()
{
	for (GfObjHandle ObjHandle : This->PendingDestroyObjHandles)
	{
		GfObjInfo* ObjInfo = GetObjInfo(ObjHandle);

		if (GfObjUtil::TestFlag(ObjInfo, GfObjFlag_Rebuild))
		{
			GfObjUtil::SaveRebuildInfo(ObjHandle);
		}

		GfObjFactory::DestroyComponent(ObjHandle);
		GfAssetManager::DisableGameResource(ObjInfo->AssetHandle);

		if (GfAssetMultiBind* MultiBind = GetMultiBind(ObjInfo->MultiBindId))
		{
			MultiBind->UnloadedAsset(ObjHandle);
		}

		This->UpdateObjHandles.Remove(ObjHandle);

		if (GfObjUtil::TestFlag(ObjInfo, GfObjFlag_Rebuild))
		{
			GfObjFactory::RebuildAsset(ObjHandle);

			SetStateLoad(ObjHandle);
		}
		else
		{
			SetStateDestroy(ObjHandle);
		}
	}

	This->PendingDestroyObjHandles.Clear();

	for (GfObjHandle ObjHandle : This->DestroyObjHandles)
	{
		if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
		{
			--This->ObjCounts[Obj->GetGroupIndex()];
		}

		GfObjFactory::DestroyObjHandle(ObjHandle);
	}

	for (GfObjHandle ObjHandle : This->DestroyObjHandles)
	{
		This->FollowObjHandles.Remove(ObjHandle);

		if (GfObjInfo* ObjInfo = GetObjInfo(ObjHandle))
		{
			DestroyMultiBind(ObjHandle, ObjInfo->MultiBindId);

			mm::SafeDelete(GfMem_Program, ObjInfo->VolumeFade);
			mm::SafeDelete(GfMem_Program, ObjInfo->Setup);
			mm::SafeDelete(GfMem_Program, ObjInfo->Property);

			This->ObjInfoPool.Free(ObjInfo);
		}
	}

	This->DestroyObjHandles.Clear();
}

void GfObjManager::UpdateModelSpeedRequests()
{
	bool bDirty = false;

	for (const GfObjModelSpeedInfo& SpeedRequest : This->ModelSpeedRequests)
	{
		if (SpeedRequest.bDirty)
		{
			bDirty = true;

			break;
		}
	}

	if (bDirty)
	{
		for (GfObjHandle ObjHandle : This->UpdateObjHandles)
		{
			GfObjAcc ObjAcc(ObjHandle);
			GfObjLayer ObjLayer = ObjAcc.GetLayer();

			if (This->ModelSpeedRequests[ObjLayer].bDirty)
			{
				ObjAcc.SetModelSpeed(This->ModelSpeedRequests[ObjLayer].Speed);
			}
		}
	}
}

void GfObjManager::UpdateLayerPauseObjects()
{
	for (auto Iter = This->LayerPauseObjHandles.Iter(); Iter; ++Iter)
	{
		GfObjHandle ObjHandle = *Iter;
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc)
		{
			if (not ObjAcc.HasParent() and not ObjAcc.IsLayerPause())
			{
				ObjAcc.SetDisp(GfObjDispFlag_LayerPause, true);
				ObjAcc.ApplyDisp();

				Iter.RemoveCurrent();
			}
		}
		else
		{
			Iter.RemoveCurrent();
		}
	}

	for (auto Iter = This->LayerPauseObjHandles.Iter(); Iter; ++Iter)
	{
		GfObjHandle ObjHandle = *Iter;
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.HasParent() and not ObjAcc.IsLayerPause())
		{
			ObjAcc.SetDisp(GfObjDispFlag_LayerPause, true);
			ObjAcc.ApplyDisp();

			Iter.RemoveCurrent();
		}
	}
}

void GfObjManager::UpdateFirstObjects()
{
	for (GfObjHandle ObjHandle : This->FirstObjHandles)
	{
		if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(ObjHandle))
		{
			if (ObjInfo->Handle == ObjHandle)
			{
				GfObjUtil::SetFlag(ObjInfo, GfObjFlag_First, true);
			}
		}
	}

	This->FirstObjHandles.Clear();
}

void GfObjManager::ResetModelSpeedRequests()
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		This->ModelSpeedRequests[i].bDirty = false;
		This->ModelSpeedRequests[i].Speed = 1.0f;
	}
}

void GfObjManager::UpdateApplyParam(const fw::UpdateInfo& InUpdateInfo)
{
	for (GfObjHandle ObjHandle : This->ApplyParamObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (not ObjAcc)
		{
			continue;
		}

		bool bForce = false;

		if (ObjAcc.TestFlag(GfObjFlag_ForceUpdate))
		{
			bForce = true;

			ObjAcc.SetFlag(GfObjFlag_ForceUpdate, false);
		}

		if (bForce or (ObjAcc.TestFlag(GfObjFlag_CameraFadeUpdate)))
		{
			UpdateCameraFade(ObjHandle, ml::TimeToFrame(InUpdateInfo.ElapsedGameTime));

			ObjAcc.SetFlag(GfObjFlag_CameraFadeUpdate, false);
		}

		ObjAcc.SetModelCameraFadeEnable(ObjAcc.TestFlag(GfObjFlag_ModelCameraFade) and not ObjAcc.TestFlag(GfObjFlag_CameraFadeDisableForBattle));
		ObjAcc.SetModelCameraClipEnable(ObjAcc.TestFlag(GfObjFlag_ModelCameraClip) and not ObjAcc.TestFlag(GfObjFlag_CameraFadeDisableForBattle));
		ObjAcc.ApplyAlpha();

		if (bForce or ObjAcc.IsDispChanged())
		{
			ObjAcc.ApplyDisp();
		}

		if (bForce or (ObjAcc.TestFlag(GfObjFlag_Clip) != ObjAcc.TestFlag(GfObjFlag_Clip, true)))
		{
			ObjAcc.ApplyClip();
		}

		if (bForce or (ObjAcc.TestFlag(GfObjFlag_GpuClip) != ObjAcc.TestFlag(GfObjFlag_GpuClip, true)))
		{
			ObjAcc.ApplyClipGpu();
		}
	}

	for (GfObjHandle ObjHandle : This->ApplyParamObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc)
		{
			GfObjInfo* ObjInfo = ObjAcc.GetObjInfo();

			ObjInfo->PrevFlags = ObjInfo->Flags;

			if (ObjAcc.IsDispAny())
			{
				GfMsgObjAlpha AlphaMsg;

				AlphaMsg.Type = GfObjAlphaType_COUNT;
				AlphaMsg.Value = 1.0f;

				ObjInfo->Obj->ReceiveMessage(AlphaMsg);
			}
		}
	}

	This->ApplyParamObjHandles.Clear();
}

void GfObjManager::UpdateCameraFade(GfObjHandle InObjHandle, float InDeltaFrame)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.IsNoCameraFade())
	{
		ObjAcc.SetAlphaCamera(1.0f);
	}
	else
	{
		float Alpha = 1.0f;

		if (not ObjAcc.HasParent())
		{
			Alpha = ObjAcc.GetAlphaCamera();

			if (ObjAcc.IsCameraFadeAllOk())
			{
				if (not ObjAcc.IsModelCameraClip() or ObjAcc.TestFlag(GfObjFlag_CameraFadeDisableForEvent) or ObjAcc.TestFlag(GfObjFlag_CameraFadeDisableForBattle))
				{
					if (Alpha < 1.0f)
					{
						Alpha = mm::Math::Min(Alpha + (InDeltaFrame * 0.125f), 1.0f);
					}
				}
				else
				{
					if (Alpha > 0.0f)
					{
						Alpha = mm::Math::Max(Alpha - (InDeltaFrame * 0.125f), 0.0f);
					}
				}
			}
			else
			{
				if (Alpha <= MM_SMALL_FLOAT)
				{
					Alpha = 1.0f;
				}
			}
		}

		ObjAcc.SetAlphaCamera(Alpha);
	}
}

GfObjHandle GfObjManager::CreateHandle(uint32 InIndex, uint32 InFixedIndex)
{
	GfObjHandle Handle;

	if (InFixedIndex == NO_INDEX)
	{
		Handle.Counter = This->HandleCounter.Next();
	}
	else
	{
		Handle.Counter = 0xFFFFF;
	}

	Handle.Index = InIndex;

	return Handle;
}

GfObjHandle GfObjManager::CreateObj(GfObjType InType, const GfObjParams& InParams)
{
	if (not GfObjUseIsParty(InParams.Use)
		and not GfObjUseIsPartyMomo(InParams.Use)
		and not GfObjUseIsSalvage(InParams.Use)
		and not GfObjUseIsEvent(InParams.Use)
		and not GfObjUseIsUI(InParams.Use))
	{
		uint32 ObjCapacity = GetObjCapacity(InType);

		if (ObjCapacity != NO_INDEX)
		{
			if (This->ObjCounts[InType] >= ObjCapacity)
			{
				return GfObjHandle();
			}
		}
	}

	GfObjInfo* ObjInfo = nullptr;

	if (InParams.FixedObjIndex == NO_INDEX)
	{
		ObjInfo = This->ObjInfoPool.Allocate();
	}
	else
	{
		MM_ASSERT(not This->ObjInfoPool.IsValidIndex(InParams.FixedObjIndex));

		ObjInfo = This->ObjInfoPool.AllocateIndex(InParams.FixedObjIndex);
	}

	GfObjHandle ObjHandle = CreateHandle(This->ObjInfoPool.GetIndex(ObjInfo), InParams.FixedObjIndex);

	ObjInfo->Handle = ObjHandle;
	ObjInfo->Flags.Set(GfObjFlag_UpdateDisp);
	ObjInfo->Flags.Set(GfObjFlag_Clip);
	ObjInfo->Flags.Set(GfObjFlag_GpuClip);
	ObjInfo->Flags.Set(GfObjFlag_CameraFade);

	if (InParams.bModelCameraFade)
	{
		ObjInfo->Flags.Set(GfObjFlag_ModelCameraFade);
	}

	if (InParams.bModelCameraClip)
	{
		ObjInfo->Flags.Set(GfObjFlag_ModelCameraClip);
	}

	if (InParams.PartyIndex != NO_INDEX)
	{
		ObjInfo->Flags.Set(GfObjFlag_Party);
	}

	ObjInfo->Scale = mm::Vec3(InParams.Scale);

	GfObj* Obj = fw::UpdatableObjManager::Get().CreateObj<GfObj>(InType, InParams.Layer, ObjHandle, ObjInfo);

	ObjInfo->Obj = Obj;
	ObjInfo->UpdatableHandle = Obj->GetHandle();
	ObjInfo->Layer = InParams.Layer;

	GfObjUtil::ApplyExecUpdate(Obj);

	This->ObjCounts[InType]++;

	return ObjHandle;
}

void GfObjManager::CreateProperty(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	if (GfObjInfo* ObjInfo = GetObjInfo(InObjHandle))
	{
		if (not ObjInfo->Property)
		{
			ObjInfo->Property = GfObjProperty::Create(InObjHandle);
		}
	}
}

void GfObjManager::DestroyObj(GfObjHandle InObjHandle, bool bInMultiBind)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	if (This->PendingDestroyObjHandles.Contains(InObjHandle))
	{
		return;
	}

	if (This->DestroyObjHandles.Contains(InObjHandle))
	{
		return;
	}

	This->PendingDestroyObjHandles.Add(InObjHandle);

	if (not ObjAcc.IsRebuild())
	{
		DestroyFollowObj(InObjHandle);
	}

	if (bInMultiBind)
	{
		if (const mm::InlineList<GfObjHandle, 32>* MultiBindObjHandles = GetMultiBindList(InObjHandle))
		{
			for (GfObjHandle MultiBindObjHandle : *MultiBindObjHandles)
			{
				GfObjUtil::Destroy(MultiBindObjHandle);
			}
		}
	}
}

void GfObjManager::DestroyFollowObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfObj* Obj = ObjAcc.GetObj();

	for (GfObjHandle FollowObjHandle : This->FollowObjHandles)
	{
		GfObjInfo* FollowObjInfo = GetObjInfo(FollowObjHandle);

		if (FollowObjInfo->MasterObjHandle == InObjHandle)
		{
			if (GfObjUtil::GetParentObj(FollowObjInfo->Obj) != Obj)
			{
				GfObjUtil::Destroy(FollowObjHandle);
			}
		}
	}
}

void GfObjManager::DestroyLayerObj(GfObjLayer InLayer)
{
	for (GfObjHandle ObjHandle : This->LoadObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetLayer() == InLayer)
		{
			GfObjUtil::Destroy(ObjHandle);
		}
	}

	for (GfObjHandle ObjHandle : This->UpdateObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetLayer() == InLayer)
		{
			GfObjUtil::Destroy(ObjHandle);
		}
	}
}

void GfObjManager::DestroyAllObj(bool bInExcludeMap)
{
	if (bInExcludeMap)
	{
		for (GfObjHandle ObjHandle : This->LoadObjHandles)
		{
			GfObjAcc ObjAcc(ObjHandle);

			if (ObjAcc.GetType() != GfObjType_Map)
			{
				GfObjUtil::Destroy(ObjHandle);
			}
		}

		for (GfObjHandle ObjHandle : This->UpdateObjHandles)
		{
			GfObjAcc ObjAcc(ObjHandle);

			if (ObjAcc.GetType() != GfObjType_Map)
			{
				GfObjUtil::Destroy(ObjHandle);
			}
		}
	}
	else
	{
		for (GfObjHandle ObjHandle : This->LoadObjHandles)
		{
			GfObjUtil::Destroy(ObjHandle);
		}

		for (GfObjHandle ObjHandle : This->UpdateObjHandles)
		{
			GfObjUtil::Destroy(ObjHandle);
		}
	}
}

void GfObjManager::AddApplyParamObj(GfObjHandle InObjHandle)
{
	AddApplyParamObj(GfObjUtil::GetObj(InObjHandle));
}

void GfObjManager::AddApplyParamObj(GfObj* InObj)
{
	if (not InObj)
	{
		return;
	}

	GfObjHandle ObjHandle = InObj->GetObjHandle();

	if (This->ApplyParamObjHandles.Contains(ObjHandle))
	{
		return;
	}

	This->ApplyParamObjHandles.Add(ObjHandle);

	for (fw::UpdatableObj* ChildUpdatableObj : InObj->GetChildObjects())
	{
		if (GfObj* ChildObj = mm::RTTI::Cast<GfObj>(ChildUpdatableObj))
		{
			AddApplyParamObj(ChildObj);
		}
	}
}

void GfObjManager::AddHandle(GfObjHandle InObjHandle)
{
	SetStateLoad(InObjHandle);
}

void GfObjManager::CallEvent(GfObjEventType InType, GfObjHandle InObjHandle)
{
	GfObjType ObjType = GfObjUtil::GetType(InObjHandle);

	for (GfObjListenerInfo& Info : EventListenerInfos)
	{
		if (mm::OneOf(Info.Type, GfObjEventType_All, InType))
		{
			Info.Listener->IGfObjListener_OnEvent(InType, InObjHandle, ObjType);
		}
	}
}

void GfObjManager::SetStateLoad(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = This->ObjInfoPool.GetItem(InObjHandle.Index);

	ObjInfo->State = GfObjState_Load;

	if (not This->LoadObjHandles.Contains(InObjHandle))
	{
		This->LoadObjHandles.Add(InObjHandle);

		GfAssetManager::SetupLoadStart(GfObjUtil::GetAssetHandle(InObjHandle));
	}
}

void GfObjManager::SetStateUpdate(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = This->ObjInfoPool.GetItem(InObjHandle.Index);

	ObjInfo->State = GfObjState_Update;

	This->UpdateObjHandles.Add(InObjHandle);
	This->FirstObjHandles.Add(InObjHandle);
}

void GfObjManager::SetStateDestroy(GfObjHandle InObjHandle)
{
	GfObjInfo* ObjInfo = This->ObjInfoPool.GetItem(InObjHandle.Index);

	ObjInfo->State = GfObjState_Destroy;

	This->DestroyObjHandles.Add(InObjHandle);
}

bool GfObjManager::IsFinishLoadState(GfObjAcc& InObjAcc, bool bInStay)
{
	LoadedMultiBind(InObjAcc.GetHandle(), InObjAcc.GetMultiBindId());

	if (not bInStay and not IsValidMultiBind(InObjAcc.GetMultiBindId()))
	{
		return false;
	}

	if (not InObjAcc.IsLoadedWaitOk())
	{
		return false;
	}

	if (InObjAcc.IsLayerPause())
	{
		InObjAcc.SetDisp(GfObjDispFlag_LayerPause, false);
		InObjAcc.ApplyDisp();
	}

	return true;
}

bool GfObjManager::IsExistLayerObj(GfObjLayer InLayer)
{
	for (GfObjHandle ObjHandle : This->LoadObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetLayer() == InLayer)
		{
			return true;
		}
	}

	for (GfObjHandle ObjHandle : This->UpdateObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetLayer() == InLayer)
		{
			return true;
		}
	}

	for (GfObjHandle ObjHandle : This->DestroyObjHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetLayer() == InLayer)
		{
			return true;
		}
	}

	return false;
}

bool GfObjManager::IsExistDestroyObj(bool bInExcludeMap)
{
	if (bInExcludeMap)
	{
		for (GfObjHandle ObjHandle : This->LoadObjHandles)
		{
			GfObjAcc ObjAcc(ObjHandle);

			if (ObjAcc.GetType() != GfObjType_Map)
			{
				return true;
			}
		}

		for (GfObjHandle ObjHandle : This->UpdateObjHandles)
		{
			GfObjAcc ObjAcc(ObjHandle);

			if (ObjAcc.GetType() != GfObjType_Map)
			{
				return true;
			}
		}

		for (GfObjHandle ObjHandle : This->DestroyObjHandles)
		{
			GfObjAcc ObjAcc(ObjHandle);

			if (ObjAcc.GetType() != GfObjType_Map)
			{
				return true;
			}
		}
	}
	else
	{
		if (not This->LoadObjHandles.IsEmpty())
		{
			return true;
		}

		if (not This->UpdateObjHandles.IsEmpty())
		{
			return true;
		}

		if (not This->DestroyObjHandles.IsEmpty())
		{
			return true;
		}
	}

	return false;
}

bool GfObjManager::IsSuspendUpdate()
{
	return This->bSuspendUpdate;
}

void GfObjManager::RequestModelSpeed(GfObjLayer InLayer, float InSpeed)
{
	This->ModelSpeedRequests[InLayer].Speed = InSpeed;
	This->ModelSpeedRequests[InLayer].bDirty = true;
}

void GfObjManager::AddFollowObj(GfObjHandle InObjHandle)
{
	if (This->FollowObjHandles.Contains(InObjHandle))
	{
		return;
	}

	This->FollowObjHandles.Add(InObjHandle);
}

void GfObjManager::EnterStayObj(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.TestFlag(GfObjFlag_Stay))
	{
		ObjAcc.SetFlag(GfObjFlag_Staying, true);

		UpdateLoad(InObjHandle);
	}
}

void GfObjManager::GetObjList(mm::InlineVector<GfObjHandle, 768>& OutObjList)
{
	OutObjList.Clear();

	for (GfObjHandle ObjHandle : This->UpdateObjHandles)
	{
		OutObjList.Add(ObjHandle);
	}
}

bool GfObjManager::GetFollowObj(mm::InlineVector<GfObjHandle, 768>& OutObjList, GfObjHandle InObjHandle)
{
	for (GfObjHandle FollowObjHandle : This->FollowObjHandles)
	{
		GfObjInfo* FollowObjInfo = GetObjInfo(FollowObjHandle);

		if (FollowObjInfo->MasterObjHandle == InObjHandle)
		{
			OutObjList.Add(FollowObjHandle);
		}
	}

	return not OutObjList.IsEmpty();
}

bool GfObjManager::GetWaitingMultiBindObj(mm::InlineVector<GfObjHandle, 768>& OutObjList, uint32 InMultiBindId)
{
	if (GfAssetMultiBind* MultiBind = GetMultiBind(InMultiBindId))
	{
		for (GfObjHandle ObjHandle : MultiBind->GetBoundObjHandles())
		{
			OutObjList.Add(ObjHandle);
		}
	}

	return not OutObjList.IsEmpty();
}

void GfObjManager::SetMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId, uint32 InCapacity, bool bInNoDestroy)
{
	GfObjInfo* ObjInfo = GetObjInfo(InObjHandle);
	GfAssetMultiBind* MultiBind = GetMultiBind(InMultiBindId);

	if (not MultiBind)
	{
		MultiBind = mm::New<GfAssetMultiBind>(MM_TAG_ALLOC(GfMem_Program), InMultiBindId, bInNoDestroy);

		This->MultiBinds.Add(MultiBind);
	}

	MultiBind->SetCapacity(InCapacity);
	MultiBind->Bind(InObjHandle);

	ObjInfo->MultiBindId = InMultiBindId;
}

void GfObjManager::DestroyMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId)
{
	if (GfAssetMultiBind* MultiBind = GetMultiBind(InMultiBindId))
	{
		if (MultiBind->Unbind(InObjHandle))
		{
			if (MultiBind->IsEmpty())
			{
				This->MultiBinds.Remove(MultiBind);

				mm::Delete(GfMem_Program, MultiBind);
			}
		}
	}
}

void GfObjManager::LoadedMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId)
{
	if (not InMultiBindId)
	{
		return;
	}

	if (GfAssetMultiBind* MultiBind = GetMultiBind(InMultiBindId))
	{
		MultiBind->LoadedAsset(InObjHandle);
	}
}

void GfObjManager::UnloadedMultiBind(GfObjHandle InObjHandle, uint32 InMultiBindId)
{
	if (not InMultiBindId)
	{
		return;
	}

	if (GfAssetMultiBind* MultiBind = GetMultiBind(InMultiBindId))
	{
		MultiBind->UnloadedAsset(InObjHandle);
	}
}

GfAssetMultiBind* GfObjManager::GetMultiBind(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	return GetMultiBind(ObjAcc.GetMultiBindId());
}

GfAssetMultiBind* GfObjManager::GetMultiBind(uint32 InMultiBindId)
{
	if (not InMultiBindId)
	{
		return nullptr;
	}

	for (GfAssetMultiBind* MultiBind : This->MultiBinds)
	{
		if (MultiBind->GetId() == InMultiBindId)
		{
			return MultiBind;
		}
	}

	return nullptr;
}

const mm::InlineList<GfObjHandle, 32>* GfObjManager::GetMultiBindList(GfObjHandle InObjHandle)
{
	if (GfAssetMultiBind* MultiBind = GetMultiBind(InObjHandle))
	{
		if (not MultiBind->IsExclusive())
		{
			return &MultiBind->GetBoundObjHandles();
		}
	}

	return nullptr;
}

bool GfObjManager::IsValidMultiBind(uint32 InMultiBindId)
{
	if (not InMultiBindId)
	{
		return true;
	}

	if (GfAssetMultiBind* MultiBind = GetMultiBind(InMultiBindId))
	{
		return MultiBind->IsValid();
	}

	return false;
}

GfObjInfo* GfObjManager::GetObjInfo(GfObjHandle InObjHandle)
{
	if (InObjHandle)
	{
		if (GfObjInfo* ObjInfo = This->ObjInfoPool.GetItem(InObjHandle.Index))
		{
			if (ObjInfo->Handle == InObjHandle)
			{
				return ObjInfo;
			}
		}
	}

	return nullptr;
}

GfObjHandle GfObjManager::GetFixedObjHandle(uint32 InIndex)
{
	if (InIndex >= This->ObjInfoPool.GetReservedCapacity())
	{
		return GfObjHandle();
	}

	GfObjInfo* ObjInfo = This->ObjInfoPool.GetItem(InIndex);

	if (not ObjInfo)
	{
		return GfObjHandle();
	}

	return ObjInfo->Handle;
}

uint32 GfObjManager::GetObjCapacity(GfObjType InObjType)
{
	switch (InObjType)
	{
		case GfObjType_Enemy:
		{
			return 40;
		}
		case GfObjType_Npc:
		{
			return 32;
		}
		case GfObjType_Mob:
		{
			if (GfGameManager::IsPlayEvent())
			{
				return 64;
			}
			else
			{
				return 40;
			}
		}
	}

	return NO_INDEX;
}

uint32 GfObjManager::GetObjCount(GfObjType InObjType)
{
	return This->ObjCounts[InObjType];
}

uint32 GfObjManager::GetSetupObjCountByEnemyArrangeId(uint32 InArrangeId)
{
	uint32 Count = 0;

	for (GfObjHandle ObjHandle : This->LoadObjHandles)
	{
		if (GfObjUtil::GetType(ObjHandle) == GfObjType_Enemy and GfObjUtil::GetId(ObjHandle) == InArrangeId)
		{
			Count++;
		}
	}

	for (GfObjHandle ObjHandle : This->DestroyObjHandles)
	{
		if (GfObjUtil::GetType(ObjHandle) == GfObjType_Enemy and GfObjUtil::GetId(ObjHandle) == InArrangeId)
		{
			Count++;
		}
	}

	return Count;
}

GfObjManager::GfObjManager()
{
	GfEventManager::AddListener(this);
}

GfObjManager::~GfObjManager()
{
	DestroyAllObj(false);

	while (not LoadObjHandles.IsEmpty() or not UpdateObjHandles.IsEmpty() or not DestroyObjHandles.IsEmpty() or not FollowObjHandles.IsEmpty())
	{
		GfSleepTicks();
	}

	GfEventManager::RemoveListener(this);

	GfSleepTicks(10);
}

void GfObjManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpFadeOut:
		{
			This->bSuspendUpdate = true;

			for (GfObjHandle ObjHandle : This->LoadObjHandles)
			{
				GfObjUtil::ApplyExecUpdate(ObjHandle);
			}

			for (GfObjHandle ObjHandle : This->UpdateObjHandles)
			{
				GfObjUtil::ApplyExecUpdate(ObjHandle);
			}

			break;
		}
		case GfEventType_MapJumpFadeIn:
		{
			This->bSuspendUpdate = false;

			for (GfObjHandle ObjHandle : This->LoadObjHandles)
			{
				GfObjUtil::ApplyExecUpdate(ObjHandle);
			}

			for (GfObjHandle ObjHandle : This->UpdateObjHandles)
			{
				GfObjUtil::ApplyExecUpdate(ObjHandle);
			}

			break;
		}
	}
}
