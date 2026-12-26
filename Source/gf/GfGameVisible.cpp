#include "GfGameVisible.h"

#include "GfComModel.h"
#include "GfComVisible.h"
#include "GfGameObjManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjCommon.h"
#include "GfObjUtil.h"

#include "fw/CameraManager.h"
#include "fw/ColiQuery.h"

void GfGameVisible::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateObj();
}

bool GfGameVisible::IsVisible(GfObjHandle InObjHandle)
{
	GfGameVisibleInfo* Info = This->InfoMap.FindRef(InObjHandle);

	if (Info)
	{
		return Info->bVisible;
	}

	return false;
}

GfGameVisible::GfGameVisible()
{
	InfoMap.Initialize(fw::Mem_Proc);

	for (uint32 i = 0; i < mm::CountOf(InfoBuffer); ++i)
	{
		FreeInfoQueue.PushBack(&InfoBuffer[i]);
	}
}

GfGameVisible::~GfGameVisible()
{
}

void GfGameVisible::UpdateObj()
{
	for (auto& Pair : InfoMap)
	{
		Pair.Value->bActive = false;
	}

	mm::Vec3 CameraPos = mm::Vec3::Zero;

	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		CameraPos = CameraManager->GetLayer(0).GetPosition();
	}

	SearchObj(GfObjType_Enemy, CameraPos);
	SearchObj(GfObjType_Npc, CameraPos);
	SearchObj(GfObjType_Mob, CameraPos);
	SearchObj(GfObjType_Gimmick, CameraPos);

	for (auto Iter = InfoMap.Iter(); Iter; ++Iter)
	{
		GfGameVisibleInfo* ObjInfo = (*Iter).Value;

		if (not ObjInfo->bActive)
		{
			Iter.RemoveCurrent();

			FreeInfoQueue.PushBack(ObjInfo);
		}
	}
}

void GfGameVisible::SearchObj(GfObjType InObjType, const mm::Vec3& InCameraPos)
{
	GfGameObjList* ObjList = GfGameObjManager::GetObjList(InObjType);

	for (GfObjHandle ObjHandle : *ObjList)
	{
		GfGameVisibleInfo* ObjInfo = InfoMap.FindRef(ObjHandle);

		if (not ObjInfo)
		{
			ObjInfo = FreeInfoQueue.PopFront();

			if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
			{
				ObjInfo->bModel = Obj->GetModelComponent() != nullptr;
			}

			InfoMap[ObjHandle] = ObjInfo;
		}

		ObjInfo->bActive = true;

		if (ObjInfo->DelayFrameCount > 0)
		{
			--ObjInfo->DelayFrameCount;
		}
		else
		{
			ObjInfo->bVisible = CheckVisible(ObjHandle, InCameraPos, ObjInfo->bModel);

			if (ObjInfo->bVisible or ObjInfo->bModel)
			{
				ObjInfo->DelayFrameCount = 0;
			}
			else
			{
				ObjInfo->DelayFrameCount = mm::ThreadRand::IntExc(5, 10);
			}
		}
	}
}

bool GfGameVisible::CheckVisible(GfObjHandle InObjHandle, const mm::Vec3& InCameraPos, bool bInModel)
{
	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj)
	{
		return false;
	}

	if (bInModel)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			return ModelComponent->IsRender();
		}
	}
	else
	{
		if (GfComVisible* VisibleComponent = Obj->GetVisibleComponent())
		{
			if (VisibleComponent->IsRender())
			{
				return true;
			}

			GfMsgPcGetLookPoint GetLookPointMsg;

			if (Obj->ReceiveMessage(GetLookPointMsg) and GetLookPointMsg.bValid)
			{
				float TraceLength;
				mm::Vec3 TraceDir = mm::Vec3::Normalize(GetLookPointMsg.Point - InCameraPos, TraceLength);

				if (TraceLength > 0.1f and TraceLength <= 30.0f)
				{
					fw::ColiQueryResult QueryResult;
					fw::ColiQueryParams QueryParams;

					QueryParams.Type = fw::ColiQueryType_ResultOne;
					QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
					QueryParams.MaterialFlags = fw::ColiMaterialFlag_Solid;

					fw::ColiQuery::TestLineChar(QueryResult, InCameraPos, InCameraPos + TraceDir * mm::Math::Max(TraceLength - 0.1f, 0.0f), QueryParams);

					return QueryResult.HitCount == 0;
				}
			}
		}
	}

	return false;
}
