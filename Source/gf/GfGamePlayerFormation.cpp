#include "GfGamePlayerFormation.h"

#include "GfEventManager.h"
#include "GfGameParty.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjUtil.h"
#include "GfUtil.h"

#include "fw/NaviUtil.h"

#include "navi/AccUtil.h"

void GfGamePlayerFormation::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->ParamIndex = GfObjUtil::IsBattle(GfGameParty::GetLeader()) ? GfParamFormation_Battle : GfParamFormation_Field;

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (GfObj* Obj = GfObjUtil::GetObj(This->Members[i].ObjHandle))
		{
			GfObjAcc ObjAcc(Obj);

			This->Transforms[i] = ObjAcc.GetWorldTransform();
		}
	}

	const GfFormationParams* FormationParams = GfUtil::GetFormationParams(This->ParamIndex);
	float FlipSign = This->bFlip ? -1.0f : 1.0f;

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		const GfPlayerFormationMember& Member = This->Members[i];

		if (Member.ObjHandle)
		{
			if (i == 0 or Member.FollowIndex == NO_INDEX)
			{
				This->NaviGoalPositions[i] = This->Transforms[i].Position;
			}
			else
			{
				mm::Vec2 Offset = FormationParams->PlayerOffsets[i - 1];
				const fw::Transform& SelfTransform = This->Transforms[i];
				const fw::Transform& FollowTransform = This->Transforms[Member.FollowIndex];

				This->TargetPositions[i] = fw::Transform::TransformPos(FollowTransform, mm::Vec3(Offset.X * FlipSign, 0.0f, Offset.Y));

				if (fw::NaviUtil::TestStraightLine(FollowTransform.Position, This->TargetPositions[i], 3.0f, 20.0f) == navi::StraightLineResult_Valid)
				{
					This->NaviGoalPositions[i] = This->TargetPositions[i];
				}
				else
				{
					This->NaviGoalPositions[i] = FollowTransform.Position;

					for (uint32 j = 0; j < GF_FORMATION_MAX; ++j)
					{
						const GfPlayerFormationMember& OtherMember = This->Members[j];
						const fw::Transform& OtherTransform = This->Transforms[j];

						if (i != j and OtherMember.ObjHandle and (OtherMember.bMainChar or OtherMember.FollowIndex != i))
						{
							mm::Vec2 SelfToOther = mm::Vec2(OtherTransform.Position - SelfTransform.Position);

							if (mm::Vec2::LengthSqr(SelfToOther) <= mm::Math::Sqr(1.5f))
							{
								mm::Vec2 SelfToFollow = mm::Vec2(FollowTransform.Position - SelfTransform.Position);
								mm::Vec2 FollowToOther = mm::Vec2(OtherTransform.Position - FollowTransform.Position);

								if (mm::Vec2::LengthSqr(FollowToOther) <= mm::Math::Sqr(1.5f)
									or (mm::Vec2::Dot(SelfToFollow, -FollowToOther) >= 0.0f and mm::Vec2::Dot(SelfToFollow, SelfToOther) >= 0.0f))
								{
									This->NaviGoalPositions[i] = SelfTransform.Position;

									break;
								}
							}
						}
					}
				}
			}
		}
	}
}

GfObjHandle GfGamePlayerFormation::GetObjHandle(uint32 InIndex)
{
	return This->Members[InIndex].ObjHandle;
}

uint32 GfGamePlayerFormation::GetFollowIndex(uint32 InIndex)
{
	return This->Members[InIndex].FollowIndex;
}

GfObjHandle GfGamePlayerFormation::GetFollowObjHandle(uint32 InIndex)
{
	uint32 FollowIndex = GetFollowIndex(InIndex);

	if (FollowIndex != NO_INDEX)
	{
		return GetObjHandle(FollowIndex);
	}

	return GfObjHandle();
}

const fw::Transform& GfGamePlayerFormation::GetFollowTransform(uint32 InIndex)
{
	uint32 FollowIndex = This->Members[InIndex].FollowIndex;

	if (FollowIndex == NO_INDEX)
	{
		return This->Transforms[InIndex];
	}
	else
	{
		return This->Transforms[FollowIndex];
	}
}

bool GfGamePlayerFormation::IsMainChar(uint32 InIndex)
{
	return This->Members[InIndex].bMainChar;
}

const fw::Transform& GfGamePlayerFormation::GetTransform(uint32 InIndex)
{
	return This->Transforms[InIndex];
}

mm::Vec3 GfGamePlayerFormation::GetTargetPos(uint32 InIndex)
{
	return This->TargetPositions[InIndex];
}

mm::Vec3 GfGamePlayerFormation::GetNaviGoalPos(uint32 InIndex)
{
	return This->NaviGoalPositions[InIndex];
}

mm::Vec3 GfGamePlayerFormation::CalcFormationPosition(uint32 InIndex, const fw::Transform& InBaseTransform)
{
	if (InIndex == 0)
	{
		return InBaseTransform.Position;
	}

	const GfFormationParams* FormationParams = GfUtil::GetFormationParams(This->ParamIndex);
	float FlipSign = This->bFlip ? -1.0f : 1.0f;

	mm::Vec2 Offset = FormationParams->PlayerOffsets[InIndex - 1];

	if (mm::Math::Odd(InIndex) and InIndex > 1)
	{
		Offset += FormationParams->PlayerOffsets[InIndex - 2];
	}

	return fw::Transform::TransformPos(InBaseTransform, mm::Vec3(Offset.X * FlipSign, 0.0f, Offset.Y));
}

uint32 GfGamePlayerFormation::FindMember(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (This->Members[i].ObjHandle == InObjHandle)
		{
			return i;
		}
	}

	return NO_INDEX;
}

bool GfGamePlayerFormation::IsFarRandomTalk(GfObjHandle InObjHandle)
{
	uint32 MemberIndex = FindMember(InObjHandle);

	if (MemberIndex == NO_INDEX)
	{
		return false;
	}

	const GfRandomTalkWarpParams* RandomTalkWarpParams = GfUtil::GetRandomTalkWarpParams();

	mm::Vec3 LeaderPosition = GetTransform(0).Position;
	mm::Vec3 MemberPosition = GetTransform(MemberIndex).Position;

	if (mm::Math::Abs(LeaderPosition.Y - MemberPosition.Y) >= RandomTalkWarpParams->Height)
	{
		return true;
	}

	if (mm::Vec3::DistanceSqrXZ(LeaderPosition, MemberPosition) >= mm::Math::Sqr(RandomTalkWarpParams->Distance))
	{
		return true;
	}

	return false;
}

uint32 GfGamePlayerFormation::GetFormationIndex(GfObjHandle InObjHandle)
{
	if (GfObjUtil::IsTrinityBlade(InObjHandle))
	{
		return NO_INDEX;
	}

	uint32 Hierarchy = GfGameParty::GetHierarchyByHandle(InObjHandle);

	if (not Hierarchy)
	{
		return NO_INDEX;
	}

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.IsRebuild())
	{
		uint32 FormationIndex = NO_INDEX;

		if (ObjAcc.GetType() == GfObjType_Driver)
		{
			FormationIndex = GfObjUtil::GetSetupDriver(InObjHandle)->FormationIndex;
		}
		else if (ObjAcc.GetType() == GfObjType_Blade)
		{
			FormationIndex = GfObjUtil::GetSetupBlade(InObjHandle)->FormationIndex;
		}

		if (FormationIndex != NO_INDEX)
		{
			return FormationIndex;
		}
	}

	return Hierarchy - 1;
}

uint32 GfGamePlayerFormation::SetFormationParam(GfObjHandle InObjHandle)
{
	if (GfObjUtil::IsTrinityBlade(InObjHandle))
	{
		return NO_INDEX;
	}

	GfObjType ObjType = GfObjUtil::GetType(InObjHandle);
	uint32 PartyIndex = GfGameParty::GetPartyIndex(InObjHandle);
	uint32 FormationIndex = NO_INDEX;

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(GfGamePlayerFormation::GetObjHandle(i)))
		{
			if (ObjSetup->PartyIndex == PartyIndex and ObjSetup->Type == ObjType)
			{
				FormationIndex = i;

				break;
			}
		}
	}

	if (FormationIndex == NO_INDEX)
	{
		FormationIndex = GetFormationIndex(InObjHandle);

		if (FormationIndex != NO_INDEX)
		{
			GfPlayerFormationMember& Member = This->Members[FormationIndex];

			Member.ObjHandle = InObjHandle;

			if (ObjType == GfObjType_Driver)
			{
				Member.FollowIndex = FormationIndex ? 0 : -1;
				Member.bMainChar = FormationIndex != 1;
			}
			else if (ObjType == GfObjType_Blade)
			{
				Member.FollowIndex = FormationIndex - 1;
				Member.bMainChar = FormationIndex == 0;
			}
			else
			{
				Member.FollowIndex = NO_INDEX;
				Member.bMainChar = true;
			}
		}
	}
	else
	{
		This->Members[FormationIndex].ObjHandle = InObjHandle;
	}

	return FormationIndex;
}

void GfGamePlayerFormation::ResetFormationParam(GfObjHandle InObjHandle)
{
	if (GfObjUtil::IsTrinityBlade(InObjHandle))
	{
		return;
	}

	uint32 FormationIndex = FindMember(InObjHandle);

	if (FormationIndex != NO_INDEX)
	{
		This->Members[FormationIndex] = GfPlayerFormationMember();
	}
}

void GfGamePlayerFormation::SwapFormation(GfObjHandle InObjHandle1, GfObjHandle InObjHandle2)
{
	SwapFormation(FindMember(InObjHandle1), FindMember(InObjHandle2));
}

void GfGamePlayerFormation::SwapFormation(uint32 InIndex1, uint32 InIndex2)
{
	if (InIndex1 != NO_INDEX and InIndex2 != NO_INDEX)
	{
		GfPlayerFormationMember& Member1 = This->Members[InIndex1];
		GfPlayerFormationMember& Member2 = This->Members[InIndex2];

		mm::Swap(Member1.ObjHandle, Member2.ObjHandle);

		if (GfObj* Obj1 = GfObjUtil::GetObj(Member1.ObjHandle))
		{
			GfMsgPcFieldNotifyChangePlayerId NotifyChangePlayerIdMsg;

			NotifyChangePlayerIdMsg.FormationIndex = InIndex1;

			Obj1->ReceiveMessage(This, NotifyChangePlayerIdMsg);
		}

		if (GfObj* Obj2 = GfObjUtil::GetObj(Member2.ObjHandle))
		{
			GfMsgPcFieldNotifyChangePlayerId NotifyChangePlayerIdMsg;

			NotifyChangePlayerIdMsg.FormationIndex = InIndex2;

			Obj2->ReceiveMessage(This, NotifyChangePlayerIdMsg);
		}

		GfEventManager::CallSwapFormation(InIndex1, InIndex2);
	}
}

void GfGamePlayerFormation::FlipFormation()
{
	This->bFlip = not This->bFlip;
}

GfGamePlayerFormation::GfGamePlayerFormation()
{
	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		Transforms[i] = fw::Transform::Identity;
		TargetPositions[i] = mm::Vec3::Zero;
		NaviGoalPositions[i] = mm::Vec3::Zero;
	}
}

GfGamePlayerFormation::~GfGamePlayerFormation()
{
}
