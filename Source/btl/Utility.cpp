#include "Utility.h"

#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "Character.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "DataManager.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "UIManager.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "bdat/Sheet.h"

#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"
#include "fw/ModelObj.h"
#include "fw/PadResEventManager.h"

#include "gf/GfBdat_BTL_Bl_KizunaUpDown.h"
#include "gf/GfBdat_BTL_Class.h"
#include "gf/GfBdat_BTL_Condition.h"
#include "gf/GfBdat_BTL_HealPot.h"
#include "gf/GfBdat_BTL_Kizuna.h"
#include "gf/GfBdat_BTL_SE.h"
#include "gf/GfBdat_FLD_IdeaTable.h"
#include "gf/GfComCollider.h"
#include "gf/GfComModel.h"
#include "gf/GfComPropertyPc.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfManager.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMenuObjDamage.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSmallComAchievement.h"
#include "gf/GfSmallComEnemyBookBossTime.h"
#include "gf/GfSmallComEnemyBookDeadPlayer.h"
#include "gf/GfSmallComEnemyBookDefeatEnemy.h"
#include "gf/GfSmallComEnemyBookInBattle.h"
#include "gf/GfSmallComObjVolumeFade.h"
#include "gf/GfSummonEnemyManager.h"

#include "ml/SceneAccVolumeFade.h"

GfObjHandle btl::Utility::GetControlCharacterHandle()
{
	if (btl::ChainAttackManager::IsProc(false))
	{
		uint32 GroupIndex = btl::ChainAttackManager::GetGroupIndex();

		if (GroupIndex != NO_INDEX)
		{
			return GfGameParty::GetHandleDriver(GroupIndex);
		}
	}

	return GfGameManager::GetPartyLeader();
}

bool btl::Utility::IsCameraProc()
{
	if (btl::BattleGlobal::IsUniteComboCameraProc())
	{
		return true;
	}

	if (btl::BattleGlobal::IsElementalComboDirector())
	{
		return true;
	}

	if (btl::SpAttackManager::IsCameraProc())
	{
		return true;
	}

	return false;
}

bool btl::Utility::IsSatisfyCondition(btl::ConditionType InType)
{
	if (InType == btl::ConditionType_ChainAttack and btl::BattleChallengeManager::GetChallengeType() == GfArenaChallengeType_ThirdParty)
	{
		return false;
	}

	uint32 ConditionId = BTL_Condition_FLD_CondID(InType);

	return ConditionId and GfGameCondition::IsCondition(ConditionId);
}

uint32 btl::Utility::GetConditionParameter(btl::ConditionType InType)
{
	return BTL_Condition_Param01(InType);
}

bool btl::Utility::IsBanOperateForField()
{
	if (not btl::BattleChallengeManager::IsEnableOperate())
	{
		return true;
	}

	return false;
}

bool btl::Utility::IsBattleStart(GfObjHandle InObjHandle)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj)
	{
		return false;
	}

	GfComPropertyPc* PropertyComponent = Obj->GetPropertyPcComponent();

	if (not PropertyComponent)
	{
		return false;
	}

	if (PropertyComponent->IsOnSlide())
	{
		return false;
	}

	if (GfObjUtil::GetType(PropertyComponent->GetTarget()) != GfObjType_Enemy)
	{
		return false;
	}

	if (GfGameManager::IsDisableDrawWeapon())
	{
		return false;
	}

	if (btl::BattleChallengeManager::IsResult())
	{
		return false;
	}

	if (btl::UIManager::IsTutorialPlayerBattle())
	{
		return true;
	}

	if (PropertyComponent->IsInputFlag(GfPcInput_BattleStart))
	{
		return true;
	}

	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (Character->IsBuff(btl::BuffType_Taunt))
		{
			return true;
		}
	}

	return false;
}

bool btl::Utility::IsTrinityBlade(GfObjHandle InObjHandle)
{
	return GfObjUtil::IsTrinityBlade(InObjHandle);
}

bool btl::Utility::IsEnablePreciousDrop()
{
	if (btl::BattleGlobal::IsPause()
		or btl::ButtonChallenge::IsProc()
		or btl::ChainAttackManager::IsProc(true)
		or btl::BattleGlobal::IsFutureView())
	{
		return false;
	}

	return true;
}

bool btl::Utility::IsDummyDriver(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.IsScenarioMask();
}

bool btl::Utility::IsDummyBlade(GfObjHandle InObjHandle)
{
	return GfDataBlade::IsDummyBlade(GfObjUtil::GetId(InObjHandle));
}

bool btl::Utility::IsEnableAwakening(btl::CharacterHandle InCharacterHandle)
{
	if (btl::BattleGlobal::IsAwakeningFinished() or btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_MAX)
	{
		return false;
	}

	if (not IsSatisfyCondition(btl::ConditionType_Awakening))
	{
		return false;
	}

	if (IsSatisfyCondition(btl::ConditionType_NoHikariToHomura))
	{
		return false;
	}

	if (IsSatisfyCondition(btl::ConditionType_NoHomuraToHikari))
	{
		return false;
	}

	btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

	if (not ControlCharacter)
	{
		return false;
	}

	btl::Character* RexCharacter = nullptr;

	if (InCharacterHandle)
	{
		RexCharacter = btl::CharacterManager::GetCharacter(InCharacterHandle);
	}
	else
	{
		RexCharacter = btl::CharacterManager::GetCharacter(GfObjHandle(), btl::CharacterListMode_Player, btl::CharacterListSkipFlag_None, GfDriverId_Rex);
	}

	if (not RexCharacter)
	{
		return false;
	}

	if (not RexCharacter->IsBattle())
	{
		return false;
	}

	if (RexCharacter->IsDead())
	{
		return false;
	}

	if (RexCharacter->IsBuff(btl::BuffType_ShackleDriver))
	{
		return false;
	}

	if (RexCharacter->IsBuff(btl::BuffType_ShackleBlade))
	{
		return false;
	}

	GfDataObjAcc RexDataAcc(RexCharacter->GetObjHandle());
	uint32 ActiveBladeSlot = RexDataAcc.GetActiveBladeSlot();

	if (ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_PNEUMA)
	{
		return false;
	}

	uint32 HomuraSlot = btl::BattleGlobal::GetHomuraSlot();

	if (HomuraSlot == NO_INDEX)
	{
		return false;
	}

	if (InCharacterHandle)
	{
		if (not mm::OneOf(ActiveBladeSlot, HomuraSlot, GF_DRIVER_BLADE_SLOT_HIKARI))
		{
			return false;
		}

		if (not RexCharacter->IsKizunaMax())
		{
			return false;
		}
	}
	else
	{
		btl::GroupData* Group = RexCharacter->GetGroup();

		if (not Group)
		{
			return false;
		}

		btl::GroupBladeData& GroupBlade = Group->GetBlade(HomuraSlot);

		if (not mm::OneOf(ActiveBladeSlot, HomuraSlot, GF_DRIVER_BLADE_SLOT_HIKARI))
		{
			if (not GroupBlade.IsCoolTimeEnd())
			{
				return false;
			}
		}

		if (not GroupBlade.GetKizunaGauge().IsMax())
		{
			return false;
		}
	}

	btl::Character* BladeCharacter = RexCharacter->GetBuddyCharacter();

	if (not BladeCharacter)
	{
		return false;
	}

	if (not BladeCharacter->IsBattle())
	{
		return false;
	}

	return true;
}

bool btl::Utility::IsEnableMindEye(btl::CharacterHandle InCharacterHandle)
{
	if (btl::BattleGlobal::IsMindEyeFinished())
	{
		return false;
	}

	btl::Character* Character = nullptr;

	if (InCharacterHandle)
	{
		Character = btl::CharacterManager::GetCharacter(InCharacterHandle);
	}
	else
	{
		Character = btl::CharacterManager::GetCharacter(GfObjHandle(), btl::CharacterListMode_Player, btl::CharacterListSkipFlag_None, GfDriverId_Sieg);
	}

	if (not Character
		or not Character->IsBattle()
		or Character->IsDead()
		or Character->IsBuff(btl::BuffType_ShackleDriver)
		or Character->IsBuff(btl::BuffType_ShackleBlade)
		or Character->GetParameter()->IsMindEye())
	{
		return false;
	}

	uint32 SaikaSlot = NO_INDEX;
	GfDataObjAcc DataAcc(Character->GetObjHandle());

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (DataAcc.GetBladeId(i) == GfBladeId_Saika)
		{
			SaikaSlot = i;

			break;
		}
	}

	if (SaikaSlot == NO_INDEX)
	{
		return false;
	}

	if (Character->SatisfyEnhanceCondition(btl::EnhanceType_MindEye) <= 0.0f)
	{
		return false;
	}

	uint32 ActiveBladeSlot = DataAcc.GetActiveBladeSlot();

	if (InCharacterHandle)
	{
		if (ActiveBladeSlot != SaikaSlot)
		{
			return false;
		}

		if (not Character->IsKizunaMax())
		{
			return false;
		}
	}
	else
	{
		btl::GroupBladeData* GroupBlade = Character->GetGroupBlade(SaikaSlot);

		if (not GroupBlade)
		{
			return false;
		}

		if (ActiveBladeSlot != SaikaSlot and not GroupBlade->IsCoolTimeEnd())
		{
			return false;
		}

		if (not GroupBlade->GetKizunaGauge().IsMax())
		{
			return false;
		}
	}

	btl::Character* BuddyCharacter = Character->GetBuddyCharacter();

	if (not BuddyCharacter)
	{
		return false;
	}

	if (not BuddyCharacter->IsBattle())
	{
		return false;
	}

	return true;
}

bool btl::Utility::IsEnableOCG(btl::CharacterHandle InCharacterHandle)
{
	if (not btl::BattleGlobal::IsBattle())
	{
		return false;
	}

	if (btl::BattleGlobal::IsOCG())
	{
		return false;
	}

	uint32 ElmaGroupIndex = btl::BattleGlobal::GetElmaGroupIndex();

	if (ElmaGroupIndex == NO_INDEX)
	{
		return false;
	}

	if (btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_MAX)
	{
		return false;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(ElmaGroupIndex));

	if (not Character
		or not Character->IsBattle()
		or Character->IsDead())
	{
		return false;
	}

	uint32 ElmaSlot = NO_INDEX;
	GfDataObjAcc DataAcc(Character->GetObjHandle());

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (DataAcc.GetBladeId(i) == GfBladeId_Elma)
		{
			ElmaSlot = i;

			break;
		}
	}

	if (ElmaSlot == NO_INDEX)
	{
		return false;
	}

	uint32 ActiveBladeSlot = DataAcc.GetActiveBladeSlot();

	if (InCharacterHandle)
	{
		if (ActiveBladeSlot != ElmaSlot)
		{
			return false;
		}
	}
	else
	{
		btl::GroupBladeData* GroupBlade = Character->GetGroupBlade(ElmaSlot);

		if (not GroupBlade)
		{
			return false;
		}

		if (ActiveBladeSlot != ElmaSlot and not GroupBlade->IsCoolTimeEnd())
		{
			return false;
		}
	}

	btl::Character* BuddyCharacter = Character->GetBuddyCharacter();

	if (not BuddyCharacter)
	{
		return false;
	}

	if (not BuddyCharacter->IsBattle())
	{
		return false;
	}

	return true;
}

bool btl::Utility::IsEnableDeadSequence()
{
	return not btl::TalkManager::IsPlayEnemyWinVoice();
}

bool btl::Utility::IsEnableEventStart()
{
	if (btl::TalkManager::IsPlayEnemyVoice())
	{
		return false;
	}

	if (btl::BladeArtsManager::IsProc())
	{
		return false;
	}

	if (btl::SpAttackManager::IsProc())
	{
		return false;
	}

	if (btl::BladeChangeManager::IsDisableCancel())
	{
		return false;
	}

	if (btl::BattleGlobal::IsUniteComboCameraProc())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (btl::BattleGlobal::IsJinglePlaying() and not btl::BattleChallengeManager::IsProc())
	{
		return false;
	}

	if (not btl::BattleGlobal::IsAlwaysAwakening() and btl::CharacterManager::IsExistPneuma())
	{
		return false;
	}

	if (btl::BattleGlobal::IsFutureView())
	{
		return false;
	}

	return true;
}

bool btl::Utility::IsEnableEnemyBattle()
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (not btl::BattleChallengeManager::IsEnableEnemyBattle())
	{
		return false;
	}

	return true;
}

bool btl::Utility::IsBattleAutoHeal()
{
	return btl::BattleChallengeManager::IsEnableAutoHeal();
}

bool btl::Utility::IsCharacterAutoHeal(GfObjHandle InObjHandle)
{
	if (const btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (not Character->IsAutoHeal())
		{
			return false;
		}
	}

	return true;
}

bool btl::Utility::IsEnableFieldBladeChange()
{
	if (const btl::Character* Character = btl::CharacterManager::GetCharacter(GfGameManager::GetPartyLeader()))
	{
		if (Character->IsBattle() and Character->GetAction() != btl::ActionType_PutAwayWeapon)
		{
			return false;
		}
	}

	return true;
}

uint32 btl::Utility::GetPartyIndex(GfObjHandle InObjHandle)
{
	if (not IsTrinityBlade(InObjHandle))
	{
		return GfGameParty::GetPartyIndex(InObjHandle);
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfGameParty::GetDriverId(i) == GfDriverId_Rex)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 btl::Utility::GetBladeSlot(uint32 InPartyIndex, uint32 InSlotIndex)
{
	GfDataObjAcc DriverDataAcc(GfGameParty::GetHandleDriver(InPartyIndex));

	if (not DriverDataAcc.IsValid())
	{
		return NO_INDEX;
	}

	uint32 BladeSlotCount = GfMenuObjUtil::GetBladeSlotCount();

	if (InSlotIndex >= BladeSlotCount)
	{
		return NO_INDEX;
	}

	uint32 BladeSlot = DriverDataAcc.GetActiveBladeSlot();

	if (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle) or GfMenuManager::IsBattleState(GfMenuBattleState_Battle))
	{
		BladeSlot = GfGameParty::GetBattleStartBladeSlot(InPartyIndex);
	}

	MM_ASSERT(BladeSlot != NO_INDEX);

	if (DriverDataAcc.GetId() == GfDriverId_Rex)
	{
		if (mm::OneOf(BladeSlot, GF_DRIVER_BLADE_SLOT_HIKARI, GF_DRIVER_BLADE_SLOT_PNEUMA))
		{
			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				if (DriverDataAcc.GetBladeId(i) == GfBladeId_Homura)
				{
					BladeSlot = i;

					break;
				}
			}
		}
	}

	BladeSlot += InSlotIndex;

	if (BladeSlot >= BladeSlotCount)
	{
		BladeSlot -= BladeSlotCount;
	}

	return BladeSlot;
}

float btl::Utility::GetBladeCoolTime(uint32 InBladeId)
{
	GfDataObjAcc DataAcc(GfObjType_Blade, InBladeId);
	float CoolFrame = DataAcc.GetCoolTime();

	if (uint32 TrustRank = GetTrustRank(InBladeId))
	{
		CoolFrame = CoolFrame + FLD_IdeaTable_BladeChangeRev(TrustRank);
	}

	mm::InlineVector<uint16, 64> EnhanceIds;

	GfDataBlade::GetOrbEnhance(EnhanceIds, InBladeId);
	GfDataBlade::GetSkillEnhance(EnhanceIds, InBladeId);

	float CoolTime = ml::FrameToTime(CoolFrame);

	if (not EnhanceIds.IsEmpty())
	{
		float EnhanceRatio = 0.0f;

		for (uint16 EnhanceId : EnhanceIds)
		{
			btl::Enhance Enhance;

			if (btl::DataManager::GetEnhanceData(EnhanceId, Enhance, false) and Enhance.Type == btl::EnhanceType_BladeCoolTimeDown)
			{
				EnhanceRatio += Enhance.Effect.Rate / 100.0f;
			}
		}

		if (EnhanceRatio != 0.0f)
		{
			CoolTime *= mm::Math::Max(1.0f - EnhanceRatio, 0.0f);
		}
	}

	return CoolTime;
}

uint32 btl::Utility::GetKizunaStage(uint32 InGaugeValue, float* OutAlpha)
{
	for (uint32 i = 0; i < btl::KIZUNA_STAGE_MAX; ++i)
	{
		uint32 KizunaId = KizunaStageToId(i);
		uint32 StageMin = BTL_Kizuna_KizunaMin(KizunaId);
		uint32 StageMax = BTL_Kizuna_KizunaMax(KizunaId);

		if (mm::Math::IsWithin(InGaugeValue, StageMin, StageMax))
		{
			if (OutAlpha)
			{
				*OutAlpha = mm::Math::Alpha(InGaugeValue, StageMin, StageMax);
			}

			return i;
		}
	}

	if (OutAlpha)
	{
		*OutAlpha = 1.0f;
	}

	return btl::KIZUNA_STAGE_MAX;
}

uint32 btl::Utility::KizunaStageToId(uint32 InStage)
{
	return btl::KIZUNA_STAGE_MAX - InStage + 1;
}

uint32 btl::Utility::GetTrustRank(uint32 InBladeId)
{
	return GfDataBlade::GetTrustRank(InBladeId);
}

GfAttribute btl::Utility::GetAntiAttribute(GfAttribute InAttribute)
{
	switch (InAttribute)
	{
		case GfAttribute_Fire:
			return GfAttribute_Water;
		case GfAttribute_Water:
			return GfAttribute_Fire;
		case GfAttribute_Wind:
			return GfAttribute_Ice;
		case GfAttribute_Earth:
			return GfAttribute_Volt;
		case GfAttribute_Volt:
			return GfAttribute_Earth;
		case GfAttribute_Ice:
			return GfAttribute_Wind;
		case GfAttribute_Light:
			return GfAttribute_Dark;
		case GfAttribute_Dark:
			return GfAttribute_Light;
	}

	return GfAttribute_None;
}

GfObjHandle btl::Utility::GetLeader()
{
	return GfGameManager::GetPartyLeader();
}

bool btl::Utility::GetObjectPosition(GfObjHandle InObjHandle, mm::Vec3& OutPosition)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return false;
	}

	OutPosition = ObjAcc.GetWorldTransform().Position;

	return true;
}

bool btl::Utility::GetObjectDirection(GfObjHandle InObjHandle, mm::Vec3& OutDirection, bool bInXZ)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return false;
	}

	OutDirection = mm::Quat::Rotate(ObjAcc.GetWorldTransform().Rotation, mm::Vec3::UnitZ);

	if (bInXZ)
	{
		btl::Utility::NormalizeXZ(OutDirection);
	}

	return true;
}

bool btl::Utility::GetNodePosition(GfObjHandle InObjHandle, const char* InName, mm::Vec3& OutPosition)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return false;
	}

	fw::Transform BoneTransform;

	if (not ObjAcc.GetBoneTransformByName(BoneTransform, InName))
	{
		return false;
	}

	OutPosition = BoneTransform.Position;

	return true;
}

float btl::Utility::CalcAngle(const mm::Vec3& InFrom, const mm::Vec3& InTo, bool bInClosestXZ)
{
	mm::Vec3 From = btl::Utility::Normalized(InFrom);
	mm::Vec3 To = btl::Utility::Normalized(InTo);
	float Angle = mm::Vec3::Angle(From, To);

	if (bInClosestXZ and ((From.Z * To.X) - (From.X * To.Z)) < 0.0f)
	{
		return -Angle;
	}
	else
	{
		return Angle;
	}
}

float btl::Utility::CalcYaw(const mm::Vec3& InDirection)
{
	return CalcAngle(mm::Vec3::UnitZ, InDirection, true);
}

bool btl::Utility::CalcDirection(const mm::Vec3& InFrom, const mm::Vec3& InTo, mm::Vec3& OutDirection)
{
	OutDirection = InTo - InFrom;

	return Normalize(OutDirection);
}

bool btl::Utility::CalcDirectionXZ(const mm::Vec3& InFrom, const mm::Vec3& InTo, mm::Vec3& OutDirection)
{
	OutDirection = InTo - InFrom;

	return NormalizeXZ(OutDirection);
}

mm::Vec3 btl::Utility::GetDirection(const mm::Vec3& InFrom, const mm::Vec3& InTo)
{
	mm::Vec3 Direction;

	CalcDirection(InFrom, InTo, Direction);

	return Direction;
}

mm::Vec3 btl::Utility::GetDirectionXZ(const mm::Vec3& InFrom, const mm::Vec3& InTo)
{
	mm::Vec3 Direction;

	CalcDirectionXZ(InFrom, InTo, Direction);

	return Direction;
}

float btl::Utility::TurnDirectionAngle(mm::Vec3& InOutDirection, const mm::Vec3& InAxis, float InAngle, bool bIgnoreClose)
{
	float CosAngleToAxis = mm::Vec3::Dot(InOutDirection, InAxis);

	if (CosAngleToAxis >= 1.0f)
	{
		return 0.0f;
	}

	if (not bIgnoreClose)
	{
		float AngleToAxis = mm::Math::ACos(CosAngleToAxis);

		if (AngleToAxis <= InAngle)
		{
			InOutDirection = InAxis;

			return AngleToAxis;
		}
	}

	mm::Vec3 Up = Normalized(mm::Vec3::Cross(InOutDirection, InAxis));
	mm::Vec3 Side = mm::Vec3::Cross(Up, InOutDirection);
	float Proj = mm::Math::Clamp(mm::Vec3::Dot(InOutDirection, Up), -1.0f, 1.0f);
	float Sin;
	float Cos;

	mm::Math::SinCos(InAngle, Sin, Cos);

	InOutDirection = (Side * Sin) + (Up * Proj) + ((InOutDirection - (Up * Proj)) * Cos);

	return InAngle;
}

mm::Vec3 btl::Utility::GetTurnDirectionAngle(const mm::Vec3& InDirection, const mm::Vec3& InAxis, float InAngle, bool bIgnoreClose)
{
	mm::Vec3 Direction = InDirection;

	TurnDirectionAngle(Direction, InAxis, InAngle, bIgnoreClose);

	return Direction;
}

mm::Vec3 btl::Utility::GetPostureDirection(const mm::Quat& InRotation)
{
	return mm::Quat::Rotate(InRotation, mm::Vec3::UnitZ);
}

mm::Vec3 btl::Utility::GetCrossDirection(const mm::Vec3& InDirection, bool bInClockwise)
{
	mm::Vec3 CrossDirection;

	CrossDirection.Y = 0.0f;

	if (bInClockwise)
	{
		CrossDirection.X = InDirection.Z;
	}
	else
	{
		CrossDirection.X = -InDirection.Z;
	}

	if (bInClockwise)
	{
		CrossDirection.Z = -InDirection.X;
	}
	else
	{
		CrossDirection.Z = InDirection.X;
	}

	return CrossDirection;
}

bool btl::Utility::Normalize(mm::Vec3& InOutVector)
{
	float Length = mm::Vec3::Length(InOutVector);

	if (Length > MM_SMALL_FLOAT)
	{
		InOutVector /= Length;

		return true;
	}
	else if (Length != 0.0f)
	{
		InOutVector = mm::Vec3::Normalize(InOutVector * 1000000.0f);

		return true;
	}
	else
	{
		InOutVector = mm::Vec3::UnitZ;

		return false;
	}
}

bool btl::Utility::NormalizeXZ(mm::Vec3& InOutVector)
{
	float Length = mm::Vec3::LengthXZ(InOutVector);

	if (Length > MM_SMALL_FLOAT)
	{
		InOutVector.Y = 0.0f;
		InOutVector /= Length;

		return true;
	}
	else
	{
		InOutVector = mm::Vec3::UnitZ;

		return false;
	}
}

mm::Vec3 btl::Utility::Normalized(const mm::Vec3& InVector)
{
	mm::Vec3 Vector = InVector;

	Normalize(Vector);

	return Vector;
}

mm::Vec3 btl::Utility::NormalizedXZ(const mm::Vec3& InVector)
{
	mm::Vec3 Vector = InVector;

	NormalizeXZ(Vector);

	return Vector;
}

mm::Vec3 btl::Utility::MakeXZ(const mm::Vec2& InVector)
{
	return mm::Vec3(InVector.X, 0.0f, InVector.Y);
}

mm::Vec3 btl::Utility::RandomVector()
{
	mm::Vec3 Vector;

	Vector.X = mm::ThreadRand::Float(-0.5f, 0.5f);
	Vector.Y = mm::ThreadRand::Float(-0.5f, 0.5f);
	Vector.Z = mm::ThreadRand::Float(-0.5f, 0.5f);

	Normalize(Vector);

	return Vector;
}

mm::Vec3 btl::Utility::RandomVectorXZ()
{
	mm::Vec3 Vector;

	Vector.X = mm::ThreadRand::Float(-0.5f, 0.5f);
	Vector.Y = 0.0f;
	Vector.Z = mm::ThreadRand::Float(-0.5f, 0.5f);

	NormalizeXZ(Vector);

	return Vector;
}

bool btl::Utility::CheckHitSegment(GfComCollider* InColliderComponent, const mm::Vec3& InStartPosition, const mm::Vec3& InEndPosition, mm::Vec3* OutHitPosition)
{
	if (not InColliderComponent)
	{
		return false;
	}

	fw::ColiObj* ColiObj = InColliderComponent->GetColiObj(0);

	if (not ColiObj)
	{
		return false;
	}

	idcoli::Obj* IDObj = ColiObj->GetIDObj();

	if (not IDObj)
	{
		return false;
	}

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;

	float Distance = mm::Vec3::Distance(InStartPosition, InEndPosition);
	bool bHit;

	if (Distance > 0.001f)
	{
		bHit = fw::ColiQuery::TestLineObject(QueryResult, IDObj, InStartPosition, InEndPosition, QueryParams);
	}
	else
	{
		bHit = fw::ColiQuery::TestSphereObject(QueryResult, IDObj, InStartPosition, Distance * 0.5f, QueryParams);
	}

	if (bHit and OutHitPosition)
	{
		*OutHitPosition = QueryResult.Hits[0].Position;

		if (ColiObj->GetShape().Type == fw::ColiShapeType_Data)
		{
			if (GfComModel* ModelComponent = InColliderComponent->GetObj()->GetModelComponent())
			{
				if (anm::Skeleton* Skeleton = ModelComponent->GetSkeleton())
				{
					if (anm::Pose* Pose = ModelComponent->GetPose())
					{
						GfObjAcc ObjAcc(InColliderComponent->GetObjHandle());
						fw::Transform Transform = ObjAcc.GetWorldTransform();
						float BestDistanceSqr = FLT_MAX;
						mm::Vec3 BestHitPos;

						for (uint32 i = 0; i < Skeleton->GetBoneCount(); ++i)
						{
							const anm::Transform& BoneTransformMS = Pose->GetBoneMS(i);
							fw::Transform BoneTransform = fw::Transform::Mul(Transform, fw::Transform(BoneTransformMS.Position, BoneTransformMS.Rotation));
							float DistanceSqr = mm::Vec3::DistanceSqr(BoneTransform.Position, QueryResult.Hits[0].Position);

							if (DistanceSqr < BestDistanceSqr)
							{
								BestDistanceSqr = DistanceSqr;
								BestHitPos = BoneTransform.Position;
							}
						}

						if (BestDistanceSqr != FLT_MAX)
						{
							mm::Vec3 HitDirection = btl::Utility::Normalized(QueryResult.Hits[0].Position - BestHitPos);

							*OutHitPosition = BestHitPos + (HitDirection * mm::Math::Max(mm::Math::Sqrt(BestDistanceSqr) * 0.1f, 0.15f));
						}
					}
				}
			}
		}
	}

	return bHit;
}

bool btl::Utility::CheckInRange(const mm::Vec3& InPosition, const mm::Vec3& InTargetPosition, float InRange, bool bInXZ)
{
	float Distance;

	if (bInXZ)
	{
		Distance = mm::Vec3::DistanceXZ(InPosition, InTargetPosition);
	}
	else
	{
		Distance = mm::Vec3::Distance(InPosition, InTargetPosition);
	}

	return Distance <= InRange;
}

bool btl::Utility::CheckInRange(const mm::Vec3& InPosition, GfObjHandle InTargetObjHandle, float InRange, bool bInXZ)
{
	if (not InTargetObjHandle)
	{
		return false;
	}

	GfObjAcc ObjAcc(InTargetObjHandle);

	if (not ObjAcc)
	{
		return false;
	}

	mm::Vec3 TargetPosition = ObjAcc.GetWorldTransform().Position;

	if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(InTargetObjHandle))
	{
		InRange += TargetCharacter->GetParameter()->GetRadius();
	}

	return CheckInRange(InPosition, TargetPosition, InRange, bInXZ);
}

bool btl::Utility::CheckInRange(const mm::Vec3& InPosition, btl::Character* InTargetCharacter, float InRange, bool bInXZ)
{
	if (not InTargetCharacter)
	{
		return false;
	}

	InRange += InTargetCharacter->GetParameter()->GetRadius();

	return CheckInRange(InPosition, InTargetCharacter->GetPosition(), InRange, bInXZ);
}

bool btl::Utility::IsValidLandHeight(const mm::Vec3& InPosition, float InLandHeight)
{
	return InLandHeight > (InPosition.Y + 1.0f - btl::INVALID_POSITION);
}

float btl::Utility::GetLandHeight(const mm::Vec3& InPosition, float InRange, bool bInWater, bool bInValid)
{
	if (bInWater)
	{
		mm::Vec3 WaterPosition;

		if (GetWaterHeight(WaterPosition, InPosition + mm::Vec3(0.0f, InRange, 0.0f), InRange + 15.0f))
		{
			return WaterPosition.Y;
		}
	}
	else if (bInValid)
	{
		mm::Vec3 LandPosition;

		if (GetValidLandHeight(LandPosition, InPosition + mm::Vec3(0.0f, InRange, 0.0f), InRange + 15.0f))
		{
			return LandPosition.Y;
		}
	}
	else
	{
		mm::Vec3 Position;

		if (fw::ColiQuery::GetSnapPos(Position, InPosition + mm::Vec3(0.0f, InRange, 0.0f), InRange + 5.0f, fw::ColiMaterialFlag_Solid | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Move))
		{
			return Position.Y;
		}

		if (fw::ColiQuery::GetSnapPos(Position, InPosition - mm::Vec3(0.0f, 5.0f, 0.0f), 10.0f, fw::ColiMaterialFlag_Solid | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Move))
		{
			return Position.Y;
		}
	}

	return InPosition.Y - btl::INVALID_POSITION;
}

bool btl::Utility::GetValidLandHeight(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InRange)
{
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultMany;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Solid | fw::ColiMaterialFlag_Move;

	fw::ColiQuery::TestLine(QueryResult, InPosition, InPosition - mm::Vec3(0.0f, InRange, 0.0f), QueryParams);

	float BestDistanceSqr = FLT_MAX;
	const mm::Vec3* BestPosition = nullptr;

	for (uint32 i = 0; i < QueryResult.HitCount; ++i)
	{
		const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

		if (not (Hit.Material->PropertyBitmap & (fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Ladder)))
		{
			float DistanceSqr = mm::Vec3::DistanceSqr(InPosition, Hit.Position);

			if (DistanceSqr < BestDistanceSqr)
			{
				BestDistanceSqr = DistanceSqr;
				BestPosition = &Hit.Position;
			}
		}
	}

	if (BestPosition)
	{
		OutPosition = *BestPosition;

		return true;
	}
	else
	{
		OutPosition = InPosition;

		return false;
	}
}

bool btl::Utility::GetWaterHeight(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InRange)
{
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultMany;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Move;

	fw::ColiQuery::TestLine(QueryResult, InPosition, InPosition - mm::Vec3(0.0f, InRange, 0.0f), QueryParams);

	float BestDistanceSqr = FLT_MAX;
	const mm::Vec3* BestPosition = nullptr;

	for (uint32 i = 0; i < QueryResult.HitCount; ++i)
	{
		const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

		if (Hit.Material->PropertyBitmap & (fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Damage))
		{
			float DistanceSqr = mm::Vec3::DistanceSqr(InPosition, Hit.Position);

			if (DistanceSqr < BestDistanceSqr)
			{
				BestDistanceSqr = DistanceSqr;
				BestPosition = &Hit.Position;
			}
		}
	}

	if (BestPosition)
	{
		OutPosition = *BestPosition;

		return true;
	}
	else
	{
		OutPosition = InPosition;

		return false;
	}
}

bool btl::Utility::IsInWater(const mm::Vec3& InPosition, float InRange)
{
	float WaterHeight = GetLandHeight(InPosition, InRange, true, false);

	if (not IsValidLandHeight(InPosition, WaterHeight))
	{
		return false;
	}

	if (WaterHeight < InPosition.Y)
	{
		return false;
	}

	float LandHeight = GetLandHeight(InPosition, InRange, false, false);

	if (not IsValidLandHeight(InPosition, LandHeight))
	{
		return true;
	}

	if (LandHeight > WaterHeight)
	{
		return true;
	}

	if (LandHeight < InPosition.Y)
	{
		return true;
	}

	return false;
}

const btl::ArtsData& btl::Utility::GetArtsData(btl::ArtsDataType InType, uint32 InId)
{
	return btl::DataManager::GetArtsData(InType, InId);
}

void btl::Utility::SetVolumeFadeRate(GfObjHandle InObjHandle, float InRate, uint32 InPartIndex)
{
	GfSmallComObjVolumeFade::CreateBattleParts(InObjHandle, 0.0f, InRate, InPartIndex);

	GfObjAcc ObjAcc(InObjHandle);

	if (InPartIndex != NO_INDEX or InRate > 0.0f)
	{
		ObjAcc.SetAlphaNormal(1.0f);
	}
	else
	{
		ObjAcc.SetAlphaNormal(0.0f);
	}
}

float btl::Utility::GetVolumeFadeAlphaRate(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				ml::SceneAccVolumeFade VolumeFadeAcc(ModelObj->GetSceneObj());

				return 1.0f - VolumeFadeAcc.GetRatio(0);
			}
		}
	}

	return 0.0f;
}

GfMenuObjDamageAttackerType btl::Utility::GetDamageAttackerType(GfObjHandle InObjHandle, GfObjHandle InSrcObjHandle, bool bInHeal)
{
	if (btl::Character* SourceCharacter = btl::CharacterManager::GetCharacter(InSrcObjHandle))
	{
		if (not SourceCharacter->IsPlayer())
		{
			return GfMenuObjDamageAttackerType_Enemy;
		}
		else if (SourceCharacter->IsControlCharacterGroup())
		{
			return GfMenuObjDamageAttackerType_Player;
		}
		else
		{
			return GfMenuObjDamageAttackerType_Party;
		}
	}
	else
	{
		bool bEnemy = GfObjUtil::GetType(InObjHandle) == GfObjType_Enemy;

		if (bInHeal)
		{
			return bEnemy ? GfMenuObjDamageAttackerType_Enemy : GfMenuObjDamageAttackerType_Player;
		}
		else
		{
			return bEnemy ? GfMenuObjDamageAttackerType_Player : GfMenuObjDamageAttackerType_Enemy;
		}
	}
}

btl::SeType btl::Utility::GetSeType(const char* InPackName)
{
	if (mm::String::IsNullOrEmpty(InPackName))
	{
		return btl::SeType_None;
	}

	for (uint32 IterSeType : BTL_SE)
	{
		if (mm::String::Equals(InPackName, BTL_SE_PackName(IterSeType)))
		{
			return (btl::SeType)IterSeType;
		}
	}

	return btl::SeType_None;
}

btl::SeType btl::Utility::GetAttributeSeType(GfAttribute InAttribute)
{
	if (mm::Math::IsWithin(InAttribute, GfAttribute_Fire, GfAttribute_Dark))
	{
		return (btl::SeType)(btl::SeType_Attribute_Start + (uint32)InAttribute - 1);
	}

	return btl::SeType_None;
}

btl::SeType btl::Utility::GetWeaponSeType(uint32 InWeaponTypeId)
{
	if (mm::Math::IsWithin(InWeaponTypeId, GfWeaponTypeId_GrailSword, GfWeaponTypeId_Tonfa))
	{
		return (btl::SeType)(btl::SeType_Weapon_Start + InWeaponTypeId - 1);
	}

	return btl::SeType_None;
}

int32 btl::Utility::GetKizunaFluctuateValue(btl::KizunaFluctuateType InFluctuateType, uint32 InTrustRank)
{
	switch (InTrustRank)
	{
		case GfTrustRank_E:
			return BTL_Bl_KizunaUpDown_ParamE(InFluctuateType);
		case GfTrustRank_D:
			return BTL_Bl_KizunaUpDown_ParamD(InFluctuateType);
		case GfTrustRank_C:
			return BTL_Bl_KizunaUpDown_ParamC(InFluctuateType);
		case GfTrustRank_B:
			return BTL_Bl_KizunaUpDown_ParamB(InFluctuateType);
		case GfTrustRank_A:
			return BTL_Bl_KizunaUpDown_ParamA(InFluctuateType);
		case GfTrustRank_S:
			return BTL_Bl_KizunaUpDown_ParamS(InFluctuateType);
		case GfTrustRank_S1:
			return BTL_Bl_KizunaUpDown_ParamS1(InFluctuateType);
		case GfTrustRank_S2:
			return BTL_Bl_KizunaUpDown_ParamS2(InFluctuateType);
		case GfTrustRank_S3:
			return BTL_Bl_KizunaUpDown_ParamS3(InFluctuateType);
		case GfTrustRank_S4:
			return BTL_Bl_KizunaUpDown_ParamS4(InFluctuateType);
		case GfTrustRank_S5:
			return BTL_Bl_KizunaUpDown_ParamS5(InFluctuateType);
		case GfTrustRank_S6:
			return BTL_Bl_KizunaUpDown_ParamS6(InFluctuateType);
		case GfTrustRank_S7:
			return BTL_Bl_KizunaUpDown_ParamS7(InFluctuateType);
		case GfTrustRank_S8:
			return BTL_Bl_KizunaUpDown_ParamS8(InFluctuateType);
		case GfTrustRank_S9:
			return BTL_Bl_KizunaUpDown_ParamS9(InFluctuateType);
		case GfTrustRank_SS:
			return BTL_Bl_KizunaUpDown_ParamSS(InFluctuateType);
	}

	return 0;
}

bool btl::Utility::IsKizunaFluctuateParty(btl::KizunaFluctuateType InFluctuateType)
{
	if (BTL_Bl_KizunaUpDown_Target(InFluctuateType) != 1)
	{
		return false;
	}

	switch (InFluctuateType)
	{
		case btl::KizunaFluctuateType_BladeArts:
		case btl::KizunaFluctuateType_ButtonChallengeGood:
		case btl::KizunaFluctuateType_ButtonChallengeGreat:
		case btl::KizunaFluctuateType_ButtonChallengeExcellent:
		{
			return not btl::ChainAttackManager::IsProc(true);
		}
	}

	return true;
}

uint32 btl::Utility::GetUniteComboId(btl::FightComboType InFightComboType, uint32 InElementalComboId)
{
	if (InFightComboType != btl::FightComboType_None and InElementalComboId)
	{
		uint32 ElementalComboStage = btl::BattleGlobal::GetElementalComboStage(InElementalComboId);

		return InFightComboType + ElementalComboStage - 1;
	}

	return 0;
}

void btl::Utility::AchieveCondition(btl::AchievementType InType, GfObjHandle InObjHandle, uint32 InParam)
{
	switch (InType)
	{
		case btl::AchievementType_BladeArts:
			GfSmallComAchievement::CreateBladeArts(InObjHandle, InParam);
			break;
		case btl::AchievementType_SpAttack:
			GfSmallComAchievement::CreateBladeArtsSp(InObjHandle, InParam);
			break;
		case btl::AchievementType_BladeSupportArts:
			GfSmallComAchievement::CreateBladeSupportArts(InObjHandle);
			break;
		case btl::AchievementType_Kizuna:
			GfSmallComAchievement::CreateKizuna(InObjHandle);
			break;
		case btl::AchievementType_FightCombo:
			GfSmallComAchievement::CreateFightCombo();
			break;
		case btl::AchievementType_DriverCombo:
			GfSmallComAchievement::CreateDriverCombo2(InObjHandle);
			break;
		case btl::AchievementType_FightComboFinish:
			GfSmallComAchievement::CreateFightComboFinish();
			GfSmallComAchievement::CreateDriverCombo4(InObjHandle);
			break;
		case btl::AchievementType_ElementalCombo:
			GfSmallComAchievement::CreateElementalCombo(InObjHandle);
			break;
		case btl::AchievementType_BladeCombo:
			GfSmallComAchievement::CreateBladeCombo2();
			break;
		case btl::AchievementType_ElementalComboFinish:
			GfSmallComAchievement::CreateElementalComboFinish(InObjHandle);
			GfSmallComAchievement::CreateBladeCombo3();
			break;
		case btl::AchievementType_FusionCombo:
			GfSmallComAchievement::CreateFusionCombo();
			break;
		case btl::AchievementType_ChainAttack:
			GfSmallComAchievement::CreateChainAttack(InObjHandle);
			break;
		case btl::AchievementType_ButtonChallenge:
			GfSmallComAchievement::CreateButtonChallenge();
			break;
		case btl::AchievementType_Help:
			GfSmallComAchievement::CreateHelp(InObjHandle);
			break;
		case btl::AchievementType_Potion:
			GfSmallComAchievement::CreatePotion();
			break;
		case btl::AchievementType_Avoid:
			GfSmallComAchievement::CreateAvoid(InObjHandle);
			break;
		case btl::AchievementType_Guard:
			GfSmallComAchievement::CreateGuard(InObjHandle);
			break;
		case btl::AchievementType_BladeChange:
			GfSmallComAchievement::CreateBladeChange(InObjHandle);
			break;
		case btl::AchievementType_Recover:
			GfSmallComAchievement::CreateRecover(InObjHandle, InParam);
			break;
		case btl::AchievementType_BackAttack:
			GfSmallComAchievement::CreateBackAttack(InObjHandle);
			break;
		case btl::AchievementType_Overkill:
			GfSmallComAchievement::CreateOverKill();
			break;
	}
}

void btl::Utility::RegisterEnemyBook(btl::EnemyBookType InType, GfObjHandle InObjHandle, uint32 InParam)
{
	switch (InType)
	{
		case btl::EnemyBookType_InBattle:
			GfSmallComEnemyBookInBattle::Create(InObjHandle);
			break;
		case btl::EnemyBookType_BossTime:
			GfSmallComEnemyBookBossTime::Create(InObjHandle, InParam);
			break;
		case btl::EnemyBookType_DefeatEnemy:
			GfSmallComEnemyBookDefeatEnemy::Create(InObjHandle);
			break;
		case btl::EnemyBookType_DeadPlayer:
			GfSmallComEnemyBookDeadPlayer::Create(InObjHandle);
			break;
	}
}

ml::PadButton btl::Utility::GetActionButton(const char* InActionName)
{
	if (fw::PadResEventManager* PadResEventManager = fw::PadResEventManager::GetPtr())
	{
		ml::PadButton Button;

		if (PadResEventManager->GetActionButton(GfPadResource_Battle, InActionName, 0, 0, Button))
		{
			return Button;
		}
	}

	return ml::PadButton_COUNT;
}

void btl::Utility::SomebodyPraise(btl::CharacterHandle InCharacterHandle, bool bInNoBuddy, bool bInShort)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle);

	if (not Character)
	{
		return;
	}

	mm::InlineVector<btl::Character*, 5> PraiseCharacters;

	if (not bInNoBuddy and not bInShort)
	{
		if (btl::Character* BuddyCharacter = Character->GetBuddyCharacterNoDummy())
		{
			if (BuddyCharacter->IsEnableSpeakVoice(false))
			{
				PraiseCharacters.Add(BuddyCharacter);
			}
		}
	}

	if (Character->IsPlayer())
	{
		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			if (i != Character->GetGroupIndex())
			{
				if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(i)))
				{
					if (DriverCharacter->IsEnableSpeakVoice(false))
					{
						PraiseCharacters.Add(DriverCharacter);
					}
				}
			}
		}
	}

	if (PraiseCharacters.IsEmpty())
	{
		return;
	}

	PraiseCharacters.Rand()->NotifyTalkTrigger(bInShort ? btl::TalkTriggerType_Affirm : btl::TalkTriggerType_PraiseOther);
}

void btl::Utility::PickupEtherCube(GfObjHandle InObjHandle, uint32 InCount)
{
	btl::BattleChallengeManager::AddEtherCube(InCount);
}

void btl::Utility::PickupHealPotion(GfObjHandle InObjHandle, uint32 InItemId)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);
	float HealRate = mm::Math::FNext(BTL_HealPot_HpRatio(InItemId) / 100.0f);

	if (HealRate > 0.0f and Character)
	{
		if (uint32 ClassId = Character->GetParameter()->GetClassId())
		{
			if (uint32 HealUp = BTL_Class_HealUP(ClassId))
			{
				HealRate *= (HealUp / 100.0f) + 1.0f;
			}
		}
	}
	else if (HealRate <= 0.0f)
	{
		return;
	}

	btl::CharacterListSkipFlags SkipFlags = btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward;

	if (Character and not Character->IsPlayer())
	{
		SkipFlags |= btl::CharacterListSkipFlag_NotBattle;
	}

	btl::CharacterManager::ForEachCharacter(
		InObjHandle,
		btl::CharacterListMode_Friend,
		SkipFlags,
		[&](btl::Character* IterCharacter)
	{
		IterCharacter->HealHpRate(HealRate, btl::DirectDamageType_HealPotion, Character);

		return false;
	});

	GfSmallComAchievement::CreatePotion();

	if (Character)
	{
		Character->SatisfyEnhanceCondition(btl::EnhanceType_HealPotionDamageUp);
		Character->FluctuatePartyGauge(btl::PartyGaugeFluctuateType_HealPotion);
		Character->NotifyTalkTrigger(btl::TalkTriggerType_HealPotion);

		if (Character->IsPlayer() and btl::BattleChallengeManager::IsProc())
		{
			btl::BattleChallengeManager::AddScore((btl::BattleChallengeScoreType)(btl::BattleChallengeScoreType_Potion + (InItemId - GfHealPotionItemId_START)), Character);
		}
	}
}

bool btl::Utility::IsRewardEnemyLevel(uint32 InLevel, uint32 InEnemyLevel)
{
	if (InEnemyLevel == NO_INDEX)
	{
		return true;
	}

	uint32 LevelDiff = btl::BalanceAccess::GetEnemyRewardLevelDifference();

	if (InLevel <= LevelDiff)
	{
		return true;
	}

	if ((InLevel - LevelDiff) <= InEnemyLevel)
	{
		return true;
	}

	return false;
}
