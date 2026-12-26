#include "ObjRoutedMob.h"

#include "IObjList.h"
#include "Set.h"
#include "Squad.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfObjAcc.h"
#include "gf/IGfObjListener.h"

gmk::ObjRoutedMob::ObjRoutedMob()
{
}

gmk::ObjRoutedMob::~ObjRoutedMob()
{
	gmk::ObjRoutedMob::Dispose();
}

void gmk::ObjRoutedMob::Create(const gmk::ObjParams& InParams)
{
	gmk::ObjRoute::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	gmk::MobParams MobParams;

	MobParams.Obj = this;
	MobParams.Interface = this;
	MobParams.Sheet = GetSheet();
	MobParams.Id = InParams.Id;

	Mob.Create(MobParams);
}

void gmk::ObjRoutedMob::Dispose()
{
	DisposeRouteNavis();

	Mob.Dispose();

	gmk::ObjRoute::Dispose();
}

void gmk::ObjRoutedMob::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	Mob.Update(InDeltaTime);
}

void gmk::ObjRoutedMob::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		UnbindRouteNavi(InGameObjHandle);

		Mob.RemoveGameObj(InGameObjHandle);
	}
}

void gmk::ObjRoutedMob::SetDisp(bool bInDisp)
{
	Mob.SetDisp(bInDisp);
}

void gmk::ObjRoutedMob::ApplyDisp()
{
	Mob.ApplyDisp();
}

bool gmk::ObjRoutedMob::IsValid() const
{
	if (not gmk::ObjRoute::IsValid())
	{
		return false;
	}

	if (not Mob.IsValid())
	{
		return false;
	}

	return true;
}

bool gmk::ObjRoutedMob::IsValidView() const
{
	if (not Mob.IsValidView())
	{
		return false;
	}

	return true;
}

uint32 gmk::ObjRoutedMob::GetGameObjCount() const
{
	return Mob.GetGameObjCount();
}

GfObjHandle gmk::ObjRoutedMob::GetGameObjHandle(uint32 InIndex) const
{
	return Mob.GetGameObjHandle(InIndex);
}

gmk::IObjList* gmk::ObjRoutedMob::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_RoutedMobPoint);
}

bool gmk::ObjRoutedMob::IMob_GetCheckPos(mm::Vec3& OutPosition)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	return GetNearestPos(OutPosition, gmk::Util::GetPlayerPos());
}

bool gmk::ObjRoutedMob::IMob_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation)
{
	PopRouteNavi = FindFreeRouteNavi();

	if (not PopRouteNavi)
	{
		return false;
	}

	uint32 SquadMemberIndex;

	if (Mob.GetGameObjCount() and GetSquadMemberIndex(SquadMemberIndex))
	{
		if (not GfObjAcc(Mob.GetGameObjHandle(0)).IsValidTransform())
		{
			return false;
		}

		Mob.GetSquad()->GetPosRot(OutPosition, OutRotation.Y, SquadMemberIndex);
	}
	else
	{
		gmk::RouteNaviParams RouteNaviParams;

		RouteNaviParams.RouteObjSetId = GetSet()->GetId();
		RouteNaviParams.RouteObjType = GetType();
		RouteNaviParams.RouteObjIndex = BaseParams.Index;
		RouteNaviParams.SideOffset = mm::ThreadRand::Float(-1.0f, 1.0f);

		PopRouteNavi->Create(RouteNaviParams);

		gmk::RouteInitResult InitResult;

		if (not PopRouteNavi->InitAtRandom(InitResult))
		{
			return false;
		}

		OutPosition = InitResult.Pos;
		OutRotation.Y = mm::Math::ATan2(InitResult.Dir.X, InitResult.Dir.Z);
	}

	OutRotation.X = 0.0f;
	OutRotation.Z = 0.0f;

	if (not gmk::Util::GetPositionYSnap(OutPosition, OutPosition + mm::Vec3(0.0f, 3.0f, 0.0f), 6.0f))
	{
		return false;
	}

	return true;
}

void gmk::ObjRoutedMob::IMob_OnPopGameObj(GfObjHandle InGameObjHandle)
{
	if (PopRouteNavi)
	{
		BindRouteNavi(InGameObjHandle, PopRouteNavi);

		PopRouteNavi = nullptr;
	}
}

void gmk::ObjRoutedMob::IMob_OnCreateGameObjs(uint32 InCount)
{
	CreateRouteNavis(InCount);
}

void gmk::ObjRoutedMob::CreateRouteNavis(uint32 InCount)
{
	DisposeRouteNavis();

	NaviInfos.Initialize(GfMem_Program);
	NaviInfos.Resize(InCount);
}

void gmk::ObjRoutedMob::DisposeRouteNavis()
{
	NaviInfos.Finalize();
}

void gmk::ObjRoutedMob::BindRouteNavi(GfObjHandle InGameObjHandle, gmk::RouteNavi* InRouteNavi)
{
	if (not InGameObjHandle)
	{
		return;
	}

	UnbindRouteNavi(InGameObjHandle);

	for (gmk::RoutedMobNaviInfo& NaviInfo : NaviInfos)
	{
		if (&NaviInfo.RouteNavi == InRouteNavi)
		{
			NaviInfo.GameObjHandle = InGameObjHandle;

			break;
		}
	}
}

void gmk::ObjRoutedMob::UnbindRouteNavi(GfObjHandle InGameObjHandle)
{
	if (not InGameObjHandle)
	{
		return;
	}

	for (gmk::RoutedMobNaviInfo& NaviInfo : NaviInfos)
	{
		if (NaviInfo.GameObjHandle == InGameObjHandle)
		{
			NaviInfo.GameObjHandle = GfObjHandle();
			NaviInfo.RouteNavi.Dispose();

			break;
		}
	}
}

gmk::RouteNavi* gmk::ObjRoutedMob::FindRouteNavi(GfObjHandle InGameObjHandle)
{
	for (gmk::RoutedMobNaviInfo& NaviInfo : NaviInfos)
	{
		if (NaviInfo.GameObjHandle == InGameObjHandle)
		{
			return &NaviInfo.RouteNavi;
		}
	}

	return nullptr;
}

gmk::RouteNavi* gmk::ObjRoutedMob::FindFreeRouteNavi()
{
	for (gmk::RoutedMobNaviInfo& NaviInfo : NaviInfos)
	{
		if (not NaviInfo.GameObjHandle)
		{
			return &NaviInfo.RouteNavi;
		}
	}

	return nullptr;
}

bool gmk::ObjRoutedMob::GetSquadMemberIndex(uint32& OutIndex) const
{
	if (gmk::Squad* Squad = Mob.GetSquad())
	{
		uint32 GameObjCount = Mob.GetGameObjCount();

		if (GameObjCount < Squad->GetMemberCount())
		{
			OutIndex = GameObjCount;

			return true;
		}
	}

	return false;
}

gmk::Squad* gmk::ObjRoutedMob::GetSquad() const
{
	return Mob.GetSquad();
}
