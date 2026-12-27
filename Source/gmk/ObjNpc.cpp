#include "ObjNpc.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_NpcPop.h"
#include "gf/GfComBehaviorNpc.h"
#include "gf/GfCommon.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjNpc::ObjNpc()
{
}

gmk::ObjNpc::~ObjNpc()
{
	gmk::ObjNpc::Dispose();
}

void gmk::ObjNpc::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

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
}

void gmk::ObjNpc::Dispose()
{
	Npc.Dispose();

	gmk::Obj::Dispose();
}

void gmk::ObjNpc::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		Npc.RemoveGameObj(InGameObjHandle);
	}
}

void gmk::ObjNpc::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjNpc::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GetGameObjHandle(0), bDisp and bDispOverride);
}

bool gmk::ObjNpc::IsValidView() const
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

uint32 gmk::ObjNpc::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjNpc::GetGameObjHandle(uint32 InIndex) const
{
	return Npc.GetGameObjHandle();
}

bool gmk::ObjNpc::INpc_GetCheckPos(mm::Vec3& OutPosition)
{
	OutPosition = GetPosition();

	return true;
}

bool gmk::ObjNpc::INpc_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation)
{
	OutPosition = GetPosition();
	OutRotation = GetRotation();

	return true;
}

void gmk::ObjNpc::INpc_OnPopGameObj(GfObjHandle InGameObjHandle)
{
	if (gmk::Util::IsValidGameObj(InGameObjHandle))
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
}

void gmk::ObjNpc::INpc_OnDepopGameObj(GfObjHandle InGameObjHandle)
{
}

void gmk::ObjNpc::SetDispOverride(bool bInDisp)
{
	bDispOverride = true;

	if (not bInDisp)
	{
		uint32 NpcId = FLD_NpcPop_NpcID(GetId(), GetSheet());

		if (mm::OneOf(NpcId,
			GfNpcId_Minstrel1,
			GfNpcId_Minstrel2,
			GfNpcId_Minstrel3,
			GfNpcId_Minstrel4,
			GfNpcId_Minstrel5,
			GfNpcId_Minstrel6,
			GfNpcId_Minstrel7,
			GfNpcId_Minstrel8,
			GfNpcId_Minstrel9,
			GfNpcId_Minstrel10,
			GfNpcId_Minstrel11,
			GfNpcId_Minstrel12))
		{
			bDispOverride = false;
		}
	}

	ApplyDisp();
}

bool gmk::ObjNpc::IsPopCondMatchedExceptDist() const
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
