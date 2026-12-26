#include "SquadNavi.h"

#include "Binary.h"
#include "ObjSquadLeader.h"
#include "Squad.h"

gmk::SquadNavi::SquadNavi()
{
}

gmk::SquadNavi::~SquadNavi()
{
	Dispose();
}

void gmk::SquadNavi::Create(const gmk::SquadNaviParams& InParams)
{
	Dispose();

	Params = InParams;

	Params.Squad->AddSquadNavi(this);
}

void gmk::SquadNavi::Dispose()
{
	if (Params.Squad and Params.GameObjHandle)
	{
		Params.Squad->RemoveSquadNavi(this);

		Params = gmk::SquadNaviParams();
	}
}

void gmk::SquadNavi::Clear()
{
	Params = gmk::SquadNaviParams();
}

void gmk::SquadNavi::Update(const mm::Vec3& InPosition) const
{
	if (not IsValid())
	{
		return;
	}

	if (gmk::ObjSquadLeader* SquadLeaderObj = Params.Squad->GetSquadLeader())
	{
		if (SquadLeaderObj->GetBinData().Type == gmk::bin::SquadType_Circle and MemberIndex != 0 and IsArrived(InPosition))
		{
			Params.Squad->UpdateMemberPosRotCircle(MemberIndex);
		}
	}
}

void gmk::SquadNavi::SetMemberIndex(uint32 InIndex)
{
	MemberIndex = InIndex;
}

void gmk::SquadNavi::SetGoalOffset(const mm::Vec3& InOffset)
{
	GoalOffset = InOffset;
}

bool gmk::SquadNavi::GetGoalPosRot(mm::Vec3& OutPosition, float& OutRotation) const
{
	if (not IsValid())
	{
		return false;
	}

	if (not Params.Squad->IsValid())
	{
		return false;
	}

	Params.Squad->GetPosRot(OutPosition, OutRotation, MemberIndex);

	OutPosition += GoalOffset;

	return true;
}

bool gmk::SquadNavi::IsValid() const
{
	if (not Params.Squad)
	{
		return false;
	}

	if (not Params.GameObjHandle)
	{
		return false;
	}

	if (MemberIndex >= Params.Squad->GetMemberCount())
	{
		return false;
	}

	return true;
}

bool gmk::SquadNavi::IsLeader() const
{
	if (not IsValid())
	{
		return false;
	}

	return MemberIndex == 0;
}

bool gmk::SquadNavi::IsMember() const
{
	if (not IsValid())
	{
		return false;
	}

	return MemberIndex != 0;
}

bool gmk::SquadNavi::IsArrived(const mm::Vec3& InPosition) const
{
	mm::Vec3 GoalPosition;
	float GoalRotation;

	if (not GetGoalPosRot(GoalPosition, GoalRotation))
	{
		return false;
	}

	if ((GoalPosition.Y - InPosition.Y) > Params.AcceptanceHeight)
	{
		return false;
	}

	if (mm::Vec3::DistanceSqrXZ(InPosition, GoalPosition) > mm::Math::Sqr(Params.AcceptanceRadius))
	{
		return false;
	}

	return true;
}

uint32 gmk::SquadNavi::GetMemberIndex() const
{
	return MemberIndex;
}

GfObjHandle gmk::SquadNavi::GetGameObjHandle() const
{
	return Params.GameObjHandle;
}

gmk::Squad* gmk::SquadNavi::GetSquad() const
{
	return Params.Squad;
}
