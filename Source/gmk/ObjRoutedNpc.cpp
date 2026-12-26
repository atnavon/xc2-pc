#include "ObjRoutedNpc.h"

#include "RouteNavi.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfComBehaviorNpc.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjRoutedNpc::ObjRoutedNpc()
{
}

gmk::ObjRoutedNpc::~ObjRoutedNpc()
{
	gmk::ObjRoutedNpc::Dispose();
}

void gmk::ObjRoutedNpc::Create(const gmk::ObjParams& InParams)
{
	gmk::ObjRoute::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	gmk::NpcParams NpcParams;

	NpcParams.Obj = this;
	NpcParams.Interface = this;
	NpcParams.Sheet = GetSheet();
	NpcParams.Id = InParams.Id;

	Npc.Create(NpcParams);

	if (CanCreateGameObj())
	{
		gmk::RouteNaviParams RouteNaviParams;

		RouteNaviParams.RouteObjSetId = GetSet()->GetId();
		RouteNaviParams.RouteObjType = GetType();
		RouteNaviParams.RouteObjIndex = BaseParams.Index;
		RouteNaviParams.SideOffset = mm::ThreadRand::Float(-1.0f, 1.0f);

		RouteNavi = mm::New<gmk::RouteNavi>(MM_TAG_ALLOC(GfMem_Program));
		RouteNavi->Create(RouteNaviParams);
	}

	bResetPop = true;
}

void gmk::ObjRoutedNpc::Dispose()
{
	if (RouteNavi)
	{
		RouteNavi->Dispose();

		mm::SafeDelete(GfMem_Program, RouteNavi);
	}

	Npc.Dispose();

	gmk::ObjRoute::Dispose();
}

void gmk::ObjRoutedNpc::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::ObjRoute::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		Npc.RemoveGameObj(InGameObjHandle);

		bResetPop = true;
	}
}

void gmk::ObjRoutedNpc::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjRoutedNpc::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GetGameObjHandle(0), bDisp);
}

bool gmk::ObjRoutedNpc::IsValidView() const
{
	if (GfObjHandle GameObjHandle = GetGameObjHandle(0))
	{
		if (not GfObjUtil::IsSearchEmptyResource(GameObjHandle))
		{
			if (not gmk::Util::IsValidView(GameObjHandle))
			{
				return false;
			}
		}
	}

	return true;
}

uint32 gmk::ObjRoutedNpc::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjRoutedNpc::GetGameObjHandle(uint32 InIndex) const
{
	return Npc.GetGameObjHandle();
}

gmk::IObjList* gmk::ObjRoutedNpc::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_RoutedNpcPoint);
}

bool gmk::ObjRoutedNpc::INpc_GetCheckPos(mm::Vec3& OutPosition)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	return GetNearestPos(OutPosition, gmk::Util::GetPlayerPos());
}

bool gmk::ObjRoutedNpc::INpc_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation)
{
	mm::Vec3 Position;
	mm::Vec3 Direction;

	if (bResetPop)
	{
		bResetPop = false;

		gmk::RouteInitResult InitResult;

		if (not RouteNavi->InitAtRandom(InitResult))
		{
			return false;
		}

		Position = InitResult.Pos;
		Direction = mm::Vec3::Normalize(InitResult.Dir);
	}
	else
	{
		Position = UnbindTransform.Position;
		Direction = mm::Quat::Rotate(UnbindTransform.Rotation, mm::Vec3::UnitZ);
	}

	OutPosition = Position;
	OutRotation.X = 0.0f;
	OutRotation.Y = mm::Math::ATan2(Direction.X, Direction.Z);
	OutRotation.Z = 0.0f;

	return true;
}

void gmk::ObjRoutedNpc::INpc_OnPopGameObj(GfObjHandle InGameObjHandle)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (GfObj* GameObj = GameObjAcc.GetObj())
	{
		if (GfComBehaviorNpc* BehaviorComponent = GameObj->GetBehaviorNpcComponent())
		{
			BehaviorComponent->UpdateBoundGmk(true);
		}
	}
}

void gmk::ObjRoutedNpc::INpc_OnDepopGameObj(GfObjHandle InGameObjHandle)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (GameObjAcc.IsValidTransform())
	{
		UnbindTransform = GameObjAcc.GetWorldTransformNoSync();
	}
}

bool gmk::ObjRoutedNpc::IsPopCondMatchedExceptDist() const
{
	if (not Npc.IsActive())
	{
		return false;
	}

	if (not Npc.IsPopCondMatchedExceptDist())
	{
		return false;
	}

	return true;
}

gmk::RouteNavi* gmk::ObjRoutedNpc::GetRouteNavi()
{
	return RouteNavi;
}
