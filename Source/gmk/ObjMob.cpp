#include "ObjMob.h"

#include "Binary.h"
#include "Squad.h"

#include "bdat/Sheet.h"

#include "gf/GfGameManager.h"
#include "gf/GfObjAcc.h"
#include "gf/IGfObjListener.h"

gmk::ObjMob::ObjMob()
{
}

gmk::ObjMob::~ObjMob()
{
	gmk::ObjMob::Dispose();
}

void gmk::ObjMob::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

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

void gmk::ObjMob::Dispose()
{
	Mob.Dispose();

	gmk::Obj::Dispose();
}

void gmk::ObjMob::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	Mob.Update(InDeltaTime);
}

void gmk::ObjMob::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		Mob.RemoveGameObj(InGameObjHandle);
	}
}

void gmk::ObjMob::SetDisp(bool bInDisp)
{
	Mob.SetDisp(bInDisp);
}

void gmk::ObjMob::ApplyDisp()
{
	Mob.ApplyDisp();
}

bool gmk::ObjMob::IsValid() const
{
	if (not gmk::Obj::IsValid())
	{
		return false;
	}

	if (not Mob.IsValid())
	{
		return false;
	}

	return true;
}

bool gmk::ObjMob::IsValidView() const
{
	if (GfGameManager::IsEvent(false))
	{
		if (not Mob.IsValidView())
		{
			return false;
		}
	}

	return true;
}

uint32 gmk::ObjMob::GetGameObjCount() const
{
	return Mob.GetGameObjCount();
}

GfObjHandle gmk::ObjMob::GetGameObjHandle(uint32 InIndex) const
{
	return Mob.GetGameObjHandle(InIndex);
}

bool gmk::ObjMob::IMob_GetCheckPos(mm::Vec3& OutPosition)
{
	OutPosition = GetPosition();

	return true;
}

bool gmk::ObjMob::IMob_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation)
{
	uint32 SquadMemberIndex;

	if (Mob.GetGameObjCount() and GetSquadMemberIndex(SquadMemberIndex))
	{
		if (not GfObjAcc(Mob.GetGameObjHandle(0)).IsValidTransform())
		{
			return false;
		}

		Mob.GetSquad()->GetPosRot(OutPosition, OutRotation.Y, SquadMemberIndex);

		OutRotation.X = 0.0f;
		OutRotation.Z = 0.0f;
	}
	else
	{
		if (Mob.GetPopCountMax() == 1)
		{
			OutPosition = GetPosition();
		}
		else
		{
			OutPosition = GetPositionInShape(false);
		}

		OutRotation = GetRotation();
	}

	if (GetBinData().bSnapToGround)
	{
		if (not GetPositionSnapToGround(OutPosition, OutPosition, false))
		{
			return false;
		}
	}

	return true;
}

void gmk::ObjMob::IMob_OnPopGameObj(GfObjHandle InGameObjHandle)
{
}

void gmk::ObjMob::IMob_OnCreateGameObjs(uint32 InCount)
{
}

bool gmk::ObjMob::GetSquadMemberIndex(uint32& OutIndex) const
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

gmk::Squad* gmk::ObjMob::GetSquad() const
{
	return Mob.GetSquad();
}
