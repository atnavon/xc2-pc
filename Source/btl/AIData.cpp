#include "AIData.h"

#include "AIUtility.h"
#include "BattleGlobal.h"

#include "gf/GfBdat_RSC_En.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameParty.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjCommon.h"
#include "gf/GfObjSetupEnemy.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSaveData.h"

btl::AIData::AIData(GfObjHandle InObjHandle, uint32 InId)
{
	ObjHandle = InObjHandle;
	Id = InId;
}

btl::AIData::~AIData()
{
}

void btl::AIData::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (InUpdateInfo.GameUpdateSpeed == 0.0f)
	{
		return;
	}

	if (FrameRemaining > 0.0f)
	{
		if (ObjHandle and not btl::AIUtility::CheckState(ObjHandle, btl::AIState_DriverArts))
		{
			FrameRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
		}
	}
}

void btl::AIData::SetFrameCount(float InCount)
{
	FrameRemaining = InCount;
}

void btl::AIData::SetParam(uint32 InIndex, int32 InValue)
{
	Params[InIndex] = InValue;
}

GfObjHandle btl::AIData::GetObjHandle() const
{
	return ObjHandle;
}

GfObjHandle btl::AIData::GetTargetObjHandle() const
{
	if (not ObjHandle)
	{
		return GfObjHandle();
	}

	int32 TargetId = btl::AIUtility::GetTargetCharacterId(ObjHandle);

	return btl::AIUtility::GetCharacterObjHandle(TargetId);
}

uint32 btl::AIData::GetId() const
{
	return Id;
}

int32 btl::AIData::GetParam(uint32 InIndex) const
{
	return Params[InIndex];
}

float btl::AIData::GetRadius(GfObjHandle InObjHandle) const
{
	if (not InObjHandle)
	{
		return 0.0f;
	}

	GfObjAcc ObjAcc(InObjHandle);
	GfObjType ObjType = ObjAcc.GetType();

	if (ObjType == GfObjType_Driver)
	{
		return 0.5f;
	}
	else if (ObjType == GfObjType_Enemy)
	{
		GfDataObjAcc DataAcc(InObjHandle);

		if (const GfEnemyData* EnemyData = DataAcc.GetEnemyData())
		{
			float Radius = RSC_En_EnRadius(EnemyData->ResourceId);

			if (GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle))
			{
				Radius *= ObjSetup->Scale.X;
			}

			return Radius;
		}
	}

	return 0.0f;
}

float btl::AIData::GetRadius() const
{
	return GetRadius(ObjHandle);
}

float btl::AIData::GetRadiusTarget() const
{
	return GetRadius(GetTargetObjHandle());
}

mm::Vec3 btl::AIData::GetPosition(GfObjHandle InObjHandle) const
{
	if (not InObjHandle)
	{
		return mm::Vec3::Zero;
	}

	GfObjAcc ObjAcc(InObjHandle);

	return ObjAcc.GetWorldTransform().Position;
}

mm::Vec3 btl::AIData::GetPosition() const
{
	return GetPosition(ObjHandle);
}

mm::Vec3 btl::AIData::GetPositionTarget() const
{
	return GetPosition(GetTargetObjHandle());
}

uint32 btl::AIData::GetScoutStartHp() const
{
	if (not ObjHandle)
	{
		return 0;
	}

	gf::GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		GfDataObjAcc DataAcc(ObjHandle);

		if (const GfEnemyData* EnemyData = DataAcc.GetEnemyData())
		{
			return EnemyData->ScoutStarHp;
		}
	}

	return 0;
}

bool btl::AIData::IsValid() const
{
	if (bSleep)
	{
		return false;
	}

	if (not ObjHandle)
	{
		return false;
	}

	if (not btl::BattleGlobal::IsValidAutoMode() and ObjHandle == GfGameParty::GetLeader())
	{
		return false;
	}

	GfObjAcc ObjAcc(ObjHandle);

	if (not ObjAcc.IsBattle())
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_DriverArts))
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_Dead))
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_BladeChange))
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_BladeArts))
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_Rescue))
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_ChainAttack))
	{
		return false;
	}

	if (btl::AIUtility::CheckState(ObjHandle, btl::AIState_Turn))
	{
		return false;
	}

	return true;
}

bool btl::AIData::IsSleep() const
{
	return bSleep;
}

bool btl::AIData::IsFrameCountEnd() const
{
	return FrameRemaining <= 0.0f;
}
