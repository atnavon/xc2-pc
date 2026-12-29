#include "Character.h"

#include "AIUtility.h"
#include "ArtsPaletteData.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "EffectManager.h"
#include "HateRingManager.h"
#include "ShakeCameraElementAxis.h"
#include "ShakeCameraElementRandom.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "bdat/Sheet.h"

#include "fw/CameraManager.h"
#include "fw/ColiObj.h"
#include "fw/EffectKizunaManager.h"
#include "fw/EffectManager.h"
#include "fw/EffectPointPack.h"
#include "fw/MessageManager.h"
#include "fw/NaviManager.h"
#include "fw/PadManager.h"

#include "gf/GfAppend.h"
#include "gf/GfAppendHandles.h"
#include "gf/GfBdat_BLD_Idea.h"
#include "gf/GfBdat_BTL_Arts_Bl_Cam.h"
#include "gf/GfBdat_BTL_Bl_KizunaLink.h"
#include "gf/GfBdat_BTL_Bl_Personality.h"
#include "gf/GfBdat_BTL_Bl_TrustUp.h"
#include "gf/GfBdat_BTL_Buff.h"
#include "gf/GfBdat_BTL_Bullet.h"
#include "gf/GfBdat_BTL_BulletEffect.h"
#include "gf/GfBdat_BTL_ChBtlScore.h"
#include "gf/GfBdat_BTL_Class.h"
#include "gf/GfBdat_BTL_Dr_IdeaUp.h"
#include "gf/GfBdat_BTL_Dr_IdeaUpType.h"
#include "gf/GfBdat_BTL_Drop_Heal.h"
#include "gf/GfBdat_BTL_ElementalCombo.h"
#include "gf/GfBdat_BTL_ElementalEffect.h"
#include "gf/GfBdat_BTL_EnDropItem.h"
#include "gf/GfBdat_BTL_EnDropQuest.h"
#include "gf/GfBdat_BTL_FightCombo.h"
#include "gf/GfBdat_BTL_Grow.h"
#include "gf/GfBdat_BTL_HitCameraParam.h"
#include "gf/GfBdat_BTL_HitDirection.h"
#include "gf/GfBdat_BTL_HitEffect.h"
#include "gf/GfBdat_BTL_Kizuna.h"
#include "gf/GfBdat_BTL_Lv_Rev.h"
#include "gf/GfBdat_BTL_Reaction.h"
#include "gf/GfBdat_BTL_SpArtsRecast.h"
#include "gf/GfBdat_BTL_UniteCombo.h"
#include "gf/GfBdat_CHR_Bl.h"
#include "gf/GfBdat_CHR_Dr.h"
#include "gf/GfBdat_CHR_EnArrange.h"
#include "gf/GfBdat_CHR_EnParam.h"
#include "gf/GfBdat_FLD_IdeaTable.h"
#include "gf/GfBdat_ITM_PcWpnType.h"
#include "gf/GfBdat_MSG_btl_buff_ms.h"
#include "gf/GfBdat_MSG_btl_fightcombo_ms.h"
#include "gf/GfBdat_RSC_En.h"
#include "gf/GfBdat_RSC_PcWpn.h"
#include "gf/GfComAsm.h"
#include "gf/GfComBehaviorEnemy.h"
#include "gf/GfComBehaviorPc.h"
#include "gf/GfComCollider.h"
#include "gf/GfComDynamics.h"
#include "gf/GfComEffectCaster.h"
#include "gf/GfComEnvSensor.h"
#include "gf/GfComModel.h"
#include "gf/GfComPropertyPc.h"
#include "gf/GfComSound.h"
#include "gf/GfComTransform.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfDataEnemyBook.h"
#include "gf/GfDataIdea.h"
#include "gf/GfDataItem.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfDataWeapon.h"
#include "gf/GfEnemyCommon.h"
#include "gf/GfFieldObjDropItem.h"
#include "gf/GfFieldTime.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGameInsideBattleLock.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameObjManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfGimmickCamera.h"
#include "gf/GfItemUtil.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMenuObjBattleTelop.h"
#include "gf/GfMenuObjBuff.h"
#include "gf/GfMenuObjDamage.h"
#include "gf/GfMenuReference.h"
#include "gf/GfMessage.h"
#include "gf/GfMomoManager.h"
#include "gf/GfMountManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjSetupFieldObj.h"
#include "gf/GfObjUtil.h"
#include "gf/GfQuestManager.h"
#include "gf/GfQuestTaskUtil.h"
#include "gf/GfSaveData.h"
#include "gf/GfSmallComAddIdea.h"
#include "gf/GfSmallComAddItem.h"
#include "gf/GfSmallComAddTrust.h"
#include "gf/GfSmallComBladeChangeParticle.h"
#include "gf/GfSmallComCharDead.h"
#include "gf/GfSmallComDestroyGameObj.h"
#include "gf/GfSmallComMount.h"
#include "gf/GfSmallComObjAlpha.h"
#include "gf/GfSmallComObjVolumeFade.h"
#include "gf/GfSummonEnemyManager.h"
#include "gf/GfUtil.h"

#include "mm/Function.h"
#include "mm/ScopeExit.h"

#include "navi/Obj.h"

#define ARTS_SLOT_EXCEPT(x) (~(x))
#define ARTS_SLOT_ALL ~btl::ARTS_SLOT_MAX

struct ActionInfo
{
	mm::MemberFunction<void(btl::Character::*)()> ActionFunction;
	mm::MemberFunction<void(btl::Character::*)(btl::ActionCommand&)> CommandFunction;
	mm::MemberFunction<void(btl::Character::*)()> CommandEndFunction;
};

static ActionInfo ActionTable[] =
{
	{ nullptr, nullptr, nullptr },
	{ &btl::Character::ActionIdle, &btl::Character::ActionCommandIdle, nullptr },
	{ &btl::Character::ActionPutOutWeapon, nullptr, nullptr },
	{ &btl::Character::ActionPutAwayWeapon, nullptr, nullptr },
	{ &btl::Character::ActionMove, &btl::Character::ActionCommandMove, &btl::Character::ActionCommandEndMove },
	{ &btl::Character::ActionKizunaMax, nullptr, nullptr },
	{ &btl::Character::ActionAttack, &btl::Character::ActionCommandAttack, nullptr },
	{ &btl::Character::ActionArts, &btl::Character::ActionCommandArts, nullptr },
	{ &btl::Character::ActionBladeArts, &btl::Character::ActionCommandBladeArts, &btl::Character::ActionCommandEndBladeArts },
	{ &btl::Character::ActionBladeChange, nullptr, nullptr },
	{ &btl::Character::ActionSpAttack, nullptr, nullptr },
	{ &btl::Character::ActionSupport, nullptr, nullptr },
	{ &btl::Character::ActionBladeGuard, nullptr, nullptr },
	{ &btl::Character::ActionRepelled, nullptr, nullptr },
	{ &btl::Character::ActionDown, nullptr, nullptr },
	{ &btl::Character::ActionKnockback, nullptr, nullptr },
	{ &btl::Character::ActionBreak, nullptr, nullptr },
	{ &btl::Character::ActionDead, nullptr, nullptr },
	{ &btl::Character::ActionRescue, nullptr, nullptr },
	{ &btl::Character::ActionMindEye, nullptr, nullptr },
	{ &btl::Character::ActionOCG, nullptr, nullptr },
	{ &btl::Character::ActionHanaBusterReboot, nullptr, nullptr },
};

static constexpr const char* AnimationTable[] =
{
	"C_btidle",
	"C_idle",
	"C_btstart",
	"C_btend",
	"C_btmoveF",
	"C_btmoveB",
	"C_move",
	"C_btturnLA",
	"C_btturnLB",
	"C_btturnRA",
	"C_btturnRB",
	"C_max",
	"C_attack_%02d_%02d",
	"C_arts_%02d_%02d",
	"C_deathblow_%02d_%02d",
	"C_inculde",
	"C_bladedefense",
	"C_send",
	"C_send_02",
	"C_bladearts_%02d",
	"C_arts_%02d_%02d",
	"C_cheer",
	"C_weaponchange_00",
	"C_weaponchange_01",
	"C_weaponchange_02",
	"C_weaponchange_00",
	"C_weaponchange_02",
	"C_change_%02d",
	"C_reflection",
	"C_damage",
	"C_damage",
	"C_knockback",
	"C_down_00",
	"C_down_01",
	"C_bounce",
	"C_downpose",
	"C_rise",
	"C_dead",
	"C_help",
};

static bool IsBounceAnimation(btl::AnimationType InType)
{
	switch (InType)
	{
		case btl::AnimationType_DownStart:
		case btl::AnimationType_DownFall:
		case btl::AnimationType_Bounce:
		case btl::AnimationType_Down:
			return true;
	}

	return false;
}

static bool IsBackAttackArtsTarget(btl::ArtsTargetType InTargetType)
{
	switch (InTargetType)
	{
		case btl::ArtsTargetType_Range:
		case btl::ArtsTargetType_RangeBattle:
		case btl::ArtsTargetType_RangeBattleNoMain:
			return true;
	}

	return false;
}

btl::Character::Character()
	: ElementalComboManager(this)
{
	Flags.Set(btl::CharacterFlag_CollisionEnable);
	NaviObj = fw::NaviManager::Get().CreateObj();

	for (uint32 i = 0; i < btl::AlphaSetType_COUNT; ++i)
	{
		AlphaSetRate[i] = 1.0f;
	}

	ResetCustomVoiceData();
}

btl::Character::~Character()
{
	for (uint32 i = 0; i < btl::EffectType_COUNT; ++i)
	{
		fw::EffectManager::Get().Remove(EffectHandles[i]);
	}

	if (NaviObj)
	{
		if (fw::NaviManager* NaviManager = fw::NaviManager::GetPtr())
		{
			NaviManager->ReleaseObj(NaviObj);
		}

		NaviObj = nullptr;
	}
}

void btl::Character::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (Flags.Test(btl::CharacterFlag_FallHitDead))
	{
		if (IsDead())
		{
			Flags.Clear(btl::CharacterFlag_FallHitDead);
		}
		else if (not IsNoDamage(false)
			and not IsInvalidDead(false)
			and Parameter->GetLimitHp() == 0)
		{
			GfObjUtil::SetInvincible(ObjHandle, false, true);
			GfObjUtil::SetLimitHp(ObjHandle, 0);

			GfMsgObjDamage DamageMsg;

			DamageMsg.Type = GfDamageType_FallHit;
			DamageMsg.HpDamage = Parameter->GetMaxHp();
			DamageMsg.DisplayDamage = DamageMsg.HpDamage;
			DamageMsg.bDispUI = true;

			GetObj()->ReceiveMessage(DamageMsg);
		}
	}

	if (btl::BattleGlobal::IsMenu())
	{
		DeltaGameTime = 0.0f;
	}
	else
	{
		DeltaGameTime = InUpdateInfo.ElapsedGameTime;
	}

	SetupPosDir();
	ClearNaviGoal();

	if (IsAnimationLoop())
	{
		float AnimationTime = GetAnimationTime();

		if (AnimationTime >= PrevAnimationTime)
		{
			Flags.Clear(btl::CharacterFlag_AnimationLoopEnd);
		}
		else
		{
			if (AnimationLoopIndex != UINT8_MAX)
			{
				AnimationLoopIndex++;
			}

			Flags.Set(btl::CharacterFlag_AnimationLoopEnd);
		}

		PrevAnimationTime = AnimationTime;
	}

	if (IsPlayer() and IsDriver())
	{
		GfDataObjAcc DataAcc(ObjHandle);
		uint32 ActiveBladeSlot = DataAcc.GetActiveBladeSlot();
		uint32 SlotCount = 3;

		if (ObjId == GfDriverId_Rex)
		{
			SlotCount = 4;
		}

		btl::GroupData* Group = GetGroup();

		for (uint32 i = 0; i < SlotCount; ++i)
		{
			if (i == ActiveBladeSlot)
			{
				continue;
			}

			if (ObjId == GfDriverId_Rex)
			{
				if (ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI and i == btl::BattleGlobal::GetHomuraSlot())
				{
					continue;
				}
				else if (ActiveBladeSlot == btl::BattleGlobal::GetHomuraSlot() and i == GF_DRIVER_BLADE_SLOT_HIKARI)
				{
					continue;
				}
			}

			float Recast;

			if (Group and Group->GetBlade(i).IsCoolTimeEnd())
			{
				Recast = 1.0f;
			}
			else
			{
				Recast = -1.0f;
			}

			GetArtsPalette(i).AddArtsRecast(Recast, true, NO_INDEX);

			if (GfMomoManager::IsMomo(DataAcc.GetBladeId(i)))
			{
				if (Group and Group->GetBlade(GF_DRIVER_BLADE_SLOT_MOMO).IsCoolTimeEnd())
				{
					Recast = 1.0f;
				}
				else
				{
					Recast = -1.0f;
				}

				GetArtsPalette(GF_DRIVER_BLADE_SLOT_MOMO).AddArtsRecast(Recast, true, NO_INDEX);
			}
		}
	}

	if (btl::BattleGlobal::IsBattle())
	{
		if (not Flags.Test(btl::CharacterFlag_FieldReaction))
		{
			Flags.Clear(btl::CharacterFlag_NotEnterBattle);
		}

		Flags.Set(btl::CharacterFlag_BattleOpening);

		if (not IsDead())
		{
			uint32 KizunaStage = GetKizunaStage();

			if (KizunaStage != btl::KIZUNA_STAGE_MAX)
			{
				Flags.Clear(btl::CharacterFlag_KizunaMax);
			}

			if (IsBattle() and (not btl::BattleChallengeManager::IsProc() or btl::BattleChallengeManager::IsEnableOperate()))
			{
				if (not btl::ChainAttackManager::IsProc(true) and IsForward())
				{
					if (IsPlayer())
					{
						uint32 GroupIndex = GetGroupIndex();

						if (btl::DataManager::IsPouchBuffTiming(GroupIndex))
						{
							float PouchArtsRecast = btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_DriverArtsRecast, GroupIndex);

							if (PouchArtsRecast != 0.0f)
							{
								AddSlotRecast(ARTS_SLOT_ALL, PouchArtsRecast, false, false);
							}

							float PouchBladeArtsRecast = btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_BladeArtsRecast, GroupIndex);
							btl::Character* BladeCharacter = this;

							if (not IsBlade())
							{
								BladeCharacter = GetBuddyCharacter();
							}

							if (BladeCharacter)
							{
								BladeCharacter->AddSlotRecast(ARTS_SLOT_ALL, PouchBladeArtsRecast, false, true);
							}
						}
					}
					else
					{
						uint32 SlotIndex;

						if (AttackArtsSlotIndex != NO_INDEX)
						{
							SlotIndex = ARTS_SLOT_EXCEPT(AttackArtsSlotIndex);
						}
						else
						{
							SlotIndex = ARTS_SLOT_ALL;
						}

						AddSlotRecast(SlotIndex, GetDeltaFrame(true), false, false);
					}
				}

				if (IsBlade())
				{
					if (KizunaStage > 0)
					{
						btl::ArtsSlotData& SpAttackSlot = GetArtsSlot(btl::ARTS_SLOT_BLADE_SP_ATTACK);
						bool bSpAttackRecast = false;

						if (IsEnableRecastSpAttack())
						{
							if (Parameter->IsDummyBuddy())
							{
								if (mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Move))
								{
									AddSlotRecast(ARTS_SLOT_ALL, GetDeltaFrame(true) / 519, true, false);
								}
							}
							else
							{
								btl::ArtsSlotData& BladeArtSlot = GetArtsSlot(btl::REGULAR_ARTS_SLOT_MAX - 1);

								if (BladeArtSlot.IsRecastReady())
								{
									btl::Character* BuddyCharacter = GetBuddyCharacter();

									if (BuddyCharacter
										and mm::OneOf(BuddyCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack))
									{
										float AddValue = 1.0f;

										if (IsControlCharacterGroup())
										{
											float DistanceMax;

											if (SpAttackSlot.GetRecastRate() > 0.0f)
											{
												DistanceMax = btl::BalanceAccess::GetBladeSpAttackRecastDistance();
											}
											else
											{
												DistanceMax = btl::BalanceAccess::GetBladeSpAttackRecastStartDistance();
											}

											if (mm::Vec3::Distance(Position, BuddyCharacter->GetPosition()) <= DistanceMax)
											{
												AddValue = btl::BattleGlobal::GetDifficultyPlayerBladeArtsRecastRate();
											}
											else
											{
												AddValue = -1.0f;
											}
										}

										SpAttackSlot.AddRecast(AddValue * GetDeltaFrame(true), false);

										bSpAttackRecast = true;
									}
								}
							}
						}

						if (not bSpAttackRecast)
						{
							SpAttackSlot.ResetRecast(false);
						}

						if (not btl::ChainAttackManager::IsProc(true)
							and mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Move))
						{
							float AddValue = GetDeltaFrame(true);

							AddValue *= Parameter->GetElementalAwakeRecastRate();

							if (IsPlayer())
							{
								AddValue *= btl::BattleGlobal::GetDifficultyPlayerSupportArtsRecastRate();
							}
							else
							{
								AddValue *= btl::BattleGlobal::GetDifficultyEnemyRecastRate();
							}

							for (uint32 i = 0; i < btl::ARTS_SUPPORT_SLOT_MAX; ++i)
							{
								GetSupportSlot(i).AddRecast(AddValue, false);
							}
						}
					}
					else
					{
						GetArtsPalette().ResetAllRecast();
					}
				}
			}

			uint32 ExtraArtsLevel = KizunaStage == btl::KIZUNA_STAGE_MAX ? 1 : 0;

			for (uint32 i = 0; i < Parameter->GetArtsPaletteCount(); ++i)
			{
				btl::ArtsPaletteData& ArtsPalette = GetArtsPalette(i);

				for (uint32 j = 0; j < btl::ARTS_SLOT_MAX; ++j)
				{
					btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(j);

					ArtsSlot.SetLevel(ArtsSlot.GetBaseLevel() + ExtraArtsLevel);
				}

				if (IsPlayer() and IsForward())
				{
					for (uint32 j = 0; j < btl::AUTO_ATTACK_MAX; ++j)
					{
						btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(j, true);

						ArtsSlot.SetLevel(ArtsSlot.GetBaseLevel() + ExtraArtsLevel);
					}
				}
			}
		}

		if (Flags.Test(btl::CharacterFlag_ForceDeleteEffect))
		{
			ForceDeleteEffect();
		}
	}
}

void btl::Character::Update()
{
	AIUpdate();

	bool bStop = false;

	if (GetDeltaTime(true, true) <= MM_SMALL_FLOAT)
	{
		if (not btl::ChainAttackManager::IsSelectAction())
		{
			return;
		}

		if (not IsControlCharacter() and GetGroupIndex() != btl::ChainAttackManager::GetGroupIndex())
		{
			return;
		}

		bStop = true;
	}

	if (Flags.Test(btl::CharacterFlag_FloatEnable)
		and Flags.Test(btl::CharacterFlag_Landing)
		and Flags.Test(btl::CharacterFlag_Floating)
		and not Flags.Test(btl::CharacterFlag_FloatLandDead)
		and not GetEnvironmentSensor().GetWaterInfo())
	{
		Flags.Set(btl::CharacterFlag_FloatLandDead);
	}

	ActionUpdate();
	AttackUpdate();
	EnhanceTimerUpdate();

	if (bStop)
	{
		return;
	}

	AnimSpecialProc();
	ModifyDirection();

	bool bLocomotionHorz = Flags.Test(btl::CharacterFlag_AnimationLocomotionHorz);
	bool bLocomotionVert = Flags.Test(btl::CharacterFlag_AnimationLocomotionVert);
	bool bLocomotionVertLatch = Flags.Test(btl::CharacterFlag_LocomotionVertMoveLatch);

	if (not bLocomotionVert)
	{
		Flags.Clear(btl::CharacterFlag_LocomotionVertMove);
	}

	Flags.Clear(btl::CharacterFlag_LocomotionVertMoveLatch);

	if (bLocomotionHorz or bLocomotionVert)
	{
		if (GfComAsm* AsmComponent = GetAsmComponent())
		{
			mm::Vec3 LocomotionTranslation = AsmComponent->GetLocomotionTransform().Position;
			mm::Vec3 Translation = mm::Vec3::Zero;

			if (bLocomotionHorz)
			{
				Translation.X = LocomotionTranslation.X;
				Translation.Z = LocomotionTranslation.Z * LocomotionForwardRate;
			}

			if (bLocomotionVert)
			{
				Translation.Y = LocomotionTranslation.Y * LocomotionUpRate;

				Flags.Set(btl::CharacterFlag_Jump, Translation.Y > 0.0f);

				if (Translation.Y != 0.0f)
				{
					if (AsmComponent->IsBlend())
					{
						Flags.Set(btl::CharacterFlag_LocomotionVertBlend);
					}
					else if (not Flags.Test(btl::CharacterFlag_LocomotionVertMove))
					{
						if (bLocomotionVertLatch)
						{
							Flags.Set(btl::CharacterFlag_LocomotionVertMove);
						}
						else if (Flags.Test(btl::CharacterFlag_LocomotionMove))
						{
							float DeltaFrame = GetDeltaFrame(true);

							if (DeltaFrame > MM_SMALL_FLOAT and (mm::Math::Abs(Translation.Y) / DeltaFrame) >= 0.02f)
							{
								Flags.Set(btl::CharacterFlag_LocomotionVertMoveLatch);
							}
						}
					}
				}
			}

			float Angle = btl::Utility::CalcAngle(Direction, TurnDirection, true);

			if (AngularVelocity != 0.0f)
			{
				Angle = Angle - AngularVelocity;
			}

			GfObjAcc ObjAcc(ObjHandle);
			mm::Quat Rotation = mm::Quat::Mul(ObjAcc.GetWorldTransform().Rotation, mm::Quat::AxisAngle(mm::Vec3::UnitY, Angle));

			LinearVelocity += mm::Quat::Rotate(Rotation, Translation);
		}

		Flags.Set(btl::CharacterFlag_LocomotionMove);
	}
}

void btl::Character::PostUpdate()
{
	if (IsReturnField())
	{
		SetAnimation(btl::AnimationType_WeaponInIdle);
		SetBattleFace(false, 0.2f);
	}

	ReflectAnimationSpeed(false);

	if (GetDeltaTime(true, true) <= MM_SMALL_FLOAT)
	{
		return;
	}

	bool bExternalForceLanding = ExternalForceProc();
	bool bModifyMoveLanding = ModifyMoveData();

	Flags.Set(btl::CharacterFlag_ModifyMoveLanding, bModifyMoveLanding);

	bool bGravity = false;

	if (bModifyMoveLanding)
	{
		ExternalForce.Y = 0.0f;
		GravityStrength = 1.0f;

		bGravity = false;
	}
	else if (Flags.Test(btl::CharacterFlag_ArtsGravity) and not Flags.Test(btl::CharacterFlag_Flying))
	{
		if (Flags.Test(btl::CharacterFlag_FloatEnable) and Flags.Test(btl::CharacterFlag_Floating))
		{
			bGravity = false;
		}
		else if (bExternalForceLanding)
		{
			bGravity = true;
		}
		else if (not Flags.Test(btl::CharacterFlag_Jump) and ExternalForce.Y <= 0.0f)
		{
			bGravity = Flags.Test(btl::CharacterFlag_Landing);
		}
	}

	Flags.Set(btl::CharacterFlag_EnableGravity, bGravity);

	AimIKProc();

	SpeedXZ = mm::Vec3::LengthXZ(LinearVelocity);
	PositionBeforeMove = Position;

	if (IsForward())
	{
		PrevKizunaStage = UINT8_MAX;
	}
	else
	{
		uint32 KizunaStage = GetKizunaStage();
		btl::TalkTriggerType TalkTriggerType = btl::TalkTriggerType_COUNT;

		if (PrevKizunaStage != UINT8_MAX and KizunaStage != PrevKizunaStage)
		{
			if (IsControlCharacterGroup())
			{
				uint32 SeIndex;

				if (KizunaStage == btl::KIZUNA_STAGE_MAX)
				{
					SeIndex = btl::CommonSystemSe_KizunaMax;
					TalkTriggerType = btl::TalkTriggerType_KizunaMax;
				}
				else if (KizunaStage)
				{
					SeIndex = KizunaStage > PrevKizunaStage ? btl::CommonSystemSe_KizunaUp : btl::CommonSystemSe_KizunaDown;
					TalkTriggerType = KizunaStage > PrevKizunaStage ? btl::TalkTriggerType_KizunaUp : btl::TalkTriggerType_KizunaDown;
				}
				else
				{
					SeIndex = btl::CommonSystemSe_KizunaLost;
					TalkTriggerType = btl::TalkTriggerType_KizunaLost;
				}

				PlaySe(btl::SeType_CommonSystem, SeIndex, nullptr, true);
			}

			if (KizunaStage != btl::KIZUNA_STAGE_MAX)
			{
				Flags.Clear(btl::CharacterFlag_AwakeningTalk);
			}
		}

		PrevKizunaStage = KizunaStage;

		btl::Character* BuddyCharacter = GetBuddyCharacter();

		if (BuddyCharacter)
		{
			if (BuddyCharacter->Parameter->CheckLowHpVoice())
			{
				NotifyTalkTrigger(btl::TalkTriggerType_LowHpBuddy);
			}

			if (mm::OneOf(ObjId, GfBladeId_Homura, GfBladeId_Hikari) and not Flags.Test(btl::CharacterFlag_AwakeningTalk))
			{
				if (btl::Utility::IsEnableAwakening(BuddyCharacter->GetHandle()))
				{
					if (btl::CharacterManager::IsExistBattleEnemy())
					{
						TalkTriggerType = btl::TalkTriggerType_AwakeningReady;
					}
				}
			}
		}

		if (TalkTriggerType != btl::TalkTriggerType_COUNT)
		{
			if (NotifyTalkTrigger(TalkTriggerType))
			{
				if (TalkTriggerType == btl::TalkTriggerType_AwakeningReady)
				{
					Flags.Set(btl::CharacterFlag_AwakeningTalk);
				}
			}
		}

		if (CanPlayCustomVoice(btl::CustomVoiceType_FullElementalValue))
		{
			if (btl::Character* DriverCharacter = GetBuddyCharacterNoDummy())
			{
				if (DriverCharacter->GetElementalCombo().IsFullElementalValue())
				{
					PlayCustomVoice(btl::CustomVoiceType_FullElementalValue);
				}
			}
		}

		if (CanPlayCustomVoice(btl::CustomVoiceType_EnemyCount))
		{
			uint32 EnemyCount = btl::CharacterManager::GetCharacterCount(
				ObjHandle,
				btl::CharacterListMode_Foe,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward);

			if (EnemyCount >= GetCustomVoiceParam(btl::CustomVoiceType_EnemyCount))
			{
				PlayCustomVoice(btl::CustomVoiceType_EnemyCount);
			}
		}

		if (CanPlayCustomVoice(btl::CustomVoiceType_RescueReady))
		{
			if (btl::DataManager::GetPartyGauge() >= btl::PARTY_GAUGE_SEGMENT_MAX)
			{
				uint32 PartyDeadCount = btl::CharacterManager::GetCharacterCount(
					ObjHandle,
					btl::CharacterListMode_Friend,
					btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Alive | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self);

				if (PartyDeadCount > 0)
				{
					PlayCustomVoice(btl::CustomVoiceType_RescueReady);
				}
			}
		}

		if (CanPlayCustomVoice(btl::CustomVoiceType_BladeArtsMaxReady))
		{
			btl::ArtsSlotData ArtsSlot = GetArtsSlot(btl::REGULAR_ARTS_SLOT_MAX - 1);

			if (ArtsSlot.IsRecastReady())
			{
				PlayCustomVoice(btl::CustomVoiceType_BladeArtsMaxReady);
			}
		}
	}

	DelayVoiceProc();
	UpdateInvincible(false);

	if (NaviObj and NaviObj->IsActive())
	{
		mm::Vec3 GoalPosition;

		if (Flags.Test(btl::CharacterFlag_NaviGoal))
		{
			GoalPosition = NaviGoalPosition;
		}
		else
		{
			GoalPosition = Position + (TurnDirection * 3.0f);
			GoalPosition.Y = GetPositionLandHeight(GoalPosition, 3.5f);
		}

		NaviObj->SetStartPos(Position);
		NaviObj->SetEndPos(GoalPosition);

		Flags.Clear(btl::CharacterFlag_NaviFail);
	}

	Flags.Set(btl::CharacterFlag_AnimationLoop, GetAsmComponent()->IsLoop());

	if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
	{
		ColiObj->SetState(fw::ColiObjState_Slide, IsSlide(false));
	}
}

void btl::Character::Initialize(GfObjHandle InObjHandle, btl::CharacterHandle InHandle)
{
	if (NaviObj)
	{
		NaviObj->SetActive(false);
	}

	ResetHateRingData();
	StopEnd();

	Handle = InHandle;
	AIId = -1;
	WeaponTypeId = 0;
	ObjHandle = InObjHandle;
	TargetObjHandle = GfObjHandle();
	AttackTargetObjHandle = GfObjHandle();
	AutoOperateTargetObjHandle = GfObjHandle();
	Animation = btl::AnimationType_COUNT;
	AnimationParam1 = 0;
	AnimationParam2 = 0;
	AnimationName.Clear();
	AnimationSpeed = 1.0f;
	PrevAnimationTime = 0.0f;
	ExternalForce = mm::Vec3::Zero;
	GravityStrength = 1.0f;
	BounceForce = btl::DEFAULT_BOUNCE_FORCE;
	SpeedXZ = 0.0f;
	FallStartHeight = -FLT_MAX;
	Position = mm::Vec3::Zero;
	PendingWarpPosition = mm::Vec3::Zero;
	PrevPosition = mm::Vec3::Zero;
	PositionBeforeMove = mm::Vec3::Zero;
	Direction = mm::Vec3::UnitZ;
	TurnDirection = mm::Vec3::UnitZ;
	TauntArrowPosition = mm::Vec3::Zero;
	NaviGoalPosition = mm::Vec3::Zero;
	LocomotionRotation = mm::Quat::Identity;
	PendingWarpRotation = mm::Quat::Identity;
	LinearVelocity = mm::Vec3::Zero;
	PrevLinearVelocity = mm::Vec3::Zero;
	FallElapsed = 0.0f;
	TurnStuckElapsed = 0.0f;
	MoveStuckElapsed = 0.0f;
	MoveFreeElapsed = 0.0f;
	NotOnLandCachedHeight = -FLT_MAX;
	RotateBoneIndex = 0;
	LandHeightSpForce = FLT_MAX;
	LandHeightCached = FLT_MAX;
	LandHeightMin = FLT_MAX;
	FlyHeight = 0.0f;
	FloatHeight = 0.01f;
	CollisionAdsorption = 0.0f;
	DeltaGameTime = 0.0f;
	DeltaRealTime = 0.0f;
	BladeTimer = 0.0f;
	TauntEffectElapsedFrame = 0.0f;
	InsideBattleLockRemaining = 0.0f;
	LocomotionForwardRate = 1.0f;
	LocomotionUpRate = 1.0f;
	TurnAngleMin = 0.0f;
	TurnAngleMax = 0.0f;
	AngularVelocity = 0.0f;
	NotOnLandRemaining = -1.0f;
	MoveAmountXZ = UINT8_MAX;
	DriverType = GfDriverType_Player;
	TurnSize = 0;
	AnimationWeaponMountType = btl::AnimationWeaponMountType_None;
	BladeTimerMode = btl::BladeTimerMode_None;
	NextSeAttribute = GfAttribute_COUNT;
	SeType = btl::SeType_None;
	RimBloomId = 0;
	RimBloomIdBitmap.Clear();
	SavedCollisionPriority = btl::COLLISION_PRIO_INVALID;
	SavedDefaultCollisionPriority = btl::COLLISION_PRIO_INVALID;
	LandingSeCooldown = 0;
	AnimationLoopIndex = 0;
	BounceCount = 0;
	BounceMax = 2;
	BanOperateFlags.Clear();
	CameraFadeDisableFlags.Clear();
	bNoDead = false;
	bArtsEffect = false;
	TurnState = -1;
	bNextTurn = false;
	IKState = btl::CharacterIKState_Off;
	IKStartStage = 0;
	IKEndStage = 0;
	IKStartFrame = 0;
	IKEndFrame = 0;
	Flags.Clear();
	PrevKizunaStage = UINT8_MAX;
	WeaponVoiceType = 3;
	Flags.Set(btl::CharacterFlag_NaviEnable);
	Flags.Set(btl::CharacterFlag_NotEnterBattle);
	Flags.Set(btl::CharacterFlag_Landing);
	Flags.Set(btl::CharacterFlag_CollisionEnable);
	Flags.Set(btl::CharacterFlag_EnableGravity);
	Flags.Set(btl::CharacterFlag_ArtsGravity);
	Flags.Set(btl::CharacterFlag_AutoGravity);
	Flags.Set(btl::CharacterFlag_DeadAction);
	TimeScale = 1.0f;

	ResetDelayVoice();

	for (uint32 i = 0; i < btl::SlowType_COUNT; ++i)
	{
		SlowInfos[i] = btl::SlowInfo();
	}

	for (uint32 i = 0; i < btl::AlphaSetType_COUNT; ++i)
	{
		AlphaSetRate[i] = 1.0f;
	}

	for (uint32 i = 0; i < btl::AlphaType_COUNT; ++i)
	{
		AlphaInfos[i] = btl::AlphaInfo();
	}

	AnimationMoveDistanceCache.Clear();
	WeaponAlphaResetRemaining = -1.0f;
	FullBurstState = NO_INDEX;
	FullBurstElapsed = 0.0f;

	InitializeAIData(true);
	InitializeActionData(btl::ActionType_None, true);
	InitializeAttackData(true);

	mm::Mem::Zero(EnhanceTimers);

	FinalizeArtsEffect(true);

	if (InObjHandle)
	{
		ParameterHandle = btl::DataManager::RegisterCharacterParameter(InObjHandle);
		Parameter = btl::DataManager::GetCharacterParameter(ParameterHandle);
		ObjId = Parameter->GetObjId();
		Flags.Set(btl::CharacterFlag_Player, Parameter->IsPlayerParameter());

		btl::Utility::GetObjectDirection(InObjHandle, TurnDirection, true);

		ElementalComboManager.Initialize(ObjHandle);

		GfDataObjAcc DataAcc(InObjHandle);

		FloatHeight = Parameter->GetChestHeight();

		if (IsPlayer())
		{
			CenterBoneName = DataAcc.GetCenterBoneName();

			if (CenterBoneName.IsEmpty())
			{
				CenterBoneName = "JU_spA";
			}

			TurnAnimationAngles[0] = MM_HALF_PI;
			TurnAnimationAngles[1] = MM_HALF_PI;

			Flags.Clear(btl::CharacterFlag_DeadVanish);

			if (IsBlade())
			{
				EffectScale = 1.0f;
			}
			else
			{
				EffectScale = CHR_Dr_RotEffScale(ObjId) / 100.0f;
			}

			StrikeMass = -1.0f;
		}
		else
		{
			const GfEnemyData* EnemyData = DataAcc.GetEnemyData();

			CenterBoneName = RSC_En_CenterBone(EnemyData->ResourceId);

			static constexpr const char* TurnStates[] =
			{
				"S_btturnLA",
				"S_btturnLB",
			};

			GfComAsm* AsmComponent = GetAsmComponent();

			for (uint32 i = 0; i < 2; ++i)
			{
				float PlaybackTime;
				anm::Transform LocomotionTransform;

				if (AsmComponent->GetDuration(TurnStates[i], PlaybackTime)
					and AsmComponent->GetLocomotionReference(TurnStates[i], PlaybackTime, LocomotionTransform))
				{
					mm::Vec3 LocomotionDirection = btl::Utility::NormalizedXZ(mm::Quat::Rotate(LocomotionTransform.Rotation, mm::Vec3::UnitZ));

					TurnAnimationAngles[i] = btl::Utility::CalcAngle(mm::Vec3::UnitZ, LocomotionDirection, false);
				}
				else if (i > 0)
				{
					TurnAnimationAngles[i] = TurnAnimationAngles[i - 1];
				}
				else
				{
					TurnAnimationAngles[i] = 0.0f;
				}
			}

			Flags.Set(btl::CharacterFlag_DeadVanish, not RSC_En_NoVanish(EnemyData->ResourceId));
			Flags.Set(btl::CharacterFlag_DeadMotion, RSC_En_DeathMotion(EnemyData->ResourceId));

			EffectScale = RSC_En_RotEffScale(EnemyData->ResourceId) / 100.0f;
			StrikeMass = 1.0f / mm::Math::Max(Parameter->GetCenterHeight() * 0.05f, 10.0f);

			Flags.Set(btl::CharacterFlag_ExWeaponAlphaProc, btl::BalanceAccess::IsExWeaponAlphaProcEnemy(ObjId));

			if (IsBlade())
			{
				if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
				{
					if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
					{
						uint32 Priority = ColiObj->GetPriority();

						if (Priority > 0)
						{
							ColiObj->SetPriority(Priority - 1);
						}
					}
				}

				if (GfObjInfo* ObjInfo = GetObj()->GetInfo())
				{
					if (ObjInfo->DefaultColiPriority > 0)
					{
						ObjInfo->DefaultColiPriority--;
					}
				}
			}

			RotateBoneName = RSC_En_RotateBone(EnemyData->ResourceId);
		}

		if (RotateBoneName.IsEmpty())
		{
			RotateBoneName = CenterBoneName;
			RotateBoneIndex = 1;
		}
		else
		{
			RotateBoneIndex = GetObj()->GetModelComponent()->GetSkeleton()->GetBoneIndex(RotateBoneName);

			if (RotateBoneIndex == NO_INDEX)
			{
				RotateBoneName = CenterBoneName;
				RotateBoneIndex = 1;
			}
		}

		if (const char* Voice = DataAcc.GetVoice())
		{
			VoiceStr = Voice;
		}
		else
		{
			VoiceStr.Clear();
		}

		SetupCustomVoiceData();

		const char* SePackName = nullptr;

		if (IsBlade())
		{
			if (IsPlayer())
			{
				SePackName = GfDataBlade::GetSoundResourceName(ObjId);
			}
			else
			{
				SePackName = CHR_Bl_SePack(CHR_EnArrange_BladeID(ObjId));
			}
		}
		else if (not IsPlayer())
		{
			const GfEnemyData* EnemyData = DataAcc.GetEnemyData();

			SePackName = GfDataEnemy::GetSoundResourceName(EnemyData->ResourceId);
		}

		SeType = btl::Utility::GetSeType(SePackName);

		if (not IsPlayer())
		{
			const GfEnemyData* EnemyData = DataAcc.GetEnemyData();

			BounceMax = btl::BalanceAccess::IsOneBounceEnemy(EnemyData->ResourceId) ? 1 : 2;

			DriverType = (GfDriverType)RSC_En_DrType(EnemyData->ResourceId);

			if (EnemyData->ActType == GfEnemyActType_Float)
			{
				FloatHeight = RSC_En_ChestHeight(EnemyData->ResourceId) / 100.0f * Parameter->GetScale();

				Flags.Set(btl::CharacterFlag_FloatEnable);
				Flags.Set(btl::CharacterFlag_Floating);
				Flags.Clear(btl::CharacterFlag_NaviEnable);
			}
			else if (EnemyData->ActType == GfEnemyActType_Fly)
			{
				FlyHeight = RSC_En_FlyHeight(EnemyData->ResourceId) / 100.0f;

				if (FlyHeight == 0.0f)
				{
					FlyHeight = 1.5f;
				}

				Flags.Set(btl::CharacterFlag_FlyEnable);
			}

			if (not VoiceStr.IsEmpty())
			{
				if (uint32 VoiceExCount = RSC_En_VoiceEx(EnemyData->ResourceId))
				{
					if (uint32 VoiceExAdd = mm::ThreadRand::Int(VoiceExCount))
					{
						uint32 NewVoiceId = mm::String::ToInt(VoiceStr) + VoiceExAdd;

						VoiceStr.Clear();
						VoiceStr.AppendFormat("%02d", NewVoiceId);
					}
				}
			}

			switch (CHR_EnArrange_TurnSize(EnemyData->ArrangeId))
			{
				case 0:
					TurnSize = 0;
					break;
				case 1:
					TurnSize = 1;
					break;
				case 2:
				case 3:
					TurnSize = 2;
					break;
			}

			uint32 BladeId = 0;

			if (IsBlade())
			{
				BladeId = EnemyData->BladeId;
			}
			else if (IsDriver() and DriverType == GfDriverType_Unique)
			{
				BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId);
			}

			if (BladeId)
			{
				SetWeaponType(CHR_Bl_WeaponType(BladeId));
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < btl::EffectType_COUNT; ++i)
		{
			DeleteEffect((btl::EffectType)i);
		}

		if (ParameterHandle)
		{
			btl::DataManager::UnregisterCharacterParameter(ParameterHandle);

			ParameterHandle = btl::CharacterParameterHandle();
			Parameter = nullptr;
		}

		ElementalComboManager.Reset(false);

		EffectScale = 1.0f;
		ObjId = 0;
		SeType = btl::SeType_None;
		TurnAnimationAngles[0] = 0.0f;
		TurnAnimationAngles[1] = 0.0f;

		ResetCustomVoiceData();

		CenterBoneName.Clear();
		VoiceStr.Clear();
	}
}

void btl::Character::InitializeActionData(btl::ActionType InAction, bool bInInitial)
{
	Action = InAction;
	ActionState = 0;
	ActionCommandCount = 0;
	ActionParamInt = 0;
	ActionParamFloat = 0.0f;

	mm::Mem::Zero(&ActionStorage, sizeof(ActionStorage));

	ActionReactionType = btl::ReactionType_None;
	ActionSeType = btl::SeType_None;
	ActionSeIndex = 0;
	ForceAttackTargetCharacterHandle = btl::CharacterHandle();

	Flags.Clear(btl::CharacterFlag_LocomotionMove);
	Flags.Clear(btl::CharacterFlag_LocomotionVertMove);
	Flags.Clear(btl::CharacterFlag_LocomotionVertMoveLatch);
	Flags.Set(btl::CharacterFlag_AutoGravity);

	ActionFlags.Clear(btl::ActionFlag_Changed);
	ActionFlags.Clear(btl::ActionFlag_PermitArts);
	ActionFlags.Clear(btl::ActionFlag_HealArts);
	ActionFlags.Clear(btl::ActionFlag_GuardArts);
	ActionFlags.Clear(btl::ActionFlag_EnemyArtsInterrupt);

	if (ActionFlags.Test(btl::ActionFlag_NoWeapon))
	{
		RegisterAlphaAnimation(btl::AlphaType_WeaponAction, 1.0f, 0.0f, false);

		ActionFlags.Clear(btl::ActionFlag_NoWeapon);
	}

	if (InAction != btl::ActionType_Down)
	{
		if (InAction == btl::ActionType_None)
		{
			ClearActionCommands();

			ActionStartPosition = mm::Vec3::Zero;
			SendPowerState = NO_INDEX;
			SendPowerExitSpeed = 1.0f;
			FullBurstState = NO_INDEX;
			SendPowerTurnElapsedFrame = 0.0f;
			FullBurstElapsed = 0.0f;
			RisingRotateElapsed = 0.0f;
			RisingRotateAngle = 0.0f;
			BladeActionType = btl::BladeActionType_None;
			ActionSeType = btl::SeType_None;
			ActionSeIndex = 0;
			ButtonChallengeHandle = btl::ButtonChallengeHandle();
			CancelComboAutoAttackIndex = NO_INDEX;

			ActionFlags.Clear(btl::ActionFlag_Return);
			ActionFlags.Clear(btl::ActionFlag_ExitSendPower);
			ActionFlags.Clear(btl::ActionFlag_RisingRotate);
			ActionFlags.Clear(btl::ActionFlag_WeaponTransfer);
			ActionFlags.Clear(btl::ActionFlag_WeaponAnimationFade);
			ActionFlags.Clear(btl::ActionFlag_CancelCombo);
		}

		DownStartHeight = FLT_MAX;
	}

	if (bInInitial)
	{
		ElementalComboDirectorState = 0;
		ElementalComboDirectorComboId = 0;
		ElementalComboDirectorUIHandle = 0;
		ElementalComboDirectorSlowHandle = btl::SlowHandle();
	}
}

void btl::Character::InitializeAttackData(bool bInInitial)
{
	if (bInInitial)
	{
		ResetDelayAttack();

		AttackHandle = btl::AttackHandle();
		AttackRandomElapsed = 0.7f;
		AttackPosition = btl::AttackPosition_Front;
		DamageCharacterHandle = btl::CharacterHandle();
		KillerCharacterHandle = btl::CharacterHandle();
		BackAttackerCharacterHandle = btl::CharacterHandle();
		BackAttackerRemaining = 0.0f;
		KillerAttribute = GfAttribute_None;
		DriverArtsExecCount = 0;
		CancelComboRemaining = -1.0f;
		InitialReactionRemaining = 0.0f;
		InitialReactionType = btl::ReactionType_None;
		InitialReactionLevel = 0;
		SuperArmorRemaining = 0.0f;
		PerfectAvoidRemaining = 0.0f;
		NoDamageRemaining = 0.0f;
		NoHealThankRemaining = 0.0f;
		BladeGuardEffectYaw = 0.0f;
		ElementalEffectUIBitmap.Clear();
		CriticalChainCount = 0;
		AvoidCount = 0;
		CriticalRateBoost = 0;
		GuardRateBoost = 0;

		bool bShootBullet = AttackFlags.Test(btl::AttackFlag_ShootBullet);

		AttackFlags.Clear();
		AttackFlags.Set(btl::AttackFlag_HitEffect);
		AttackFlags.Set(btl::AttackFlag_ShootBullet, bShootBullet);
	}

	AttackArtsPaletteIndex = NO_INDEX;
	AttackArtsSlotIndex = NO_INDEX;
	AttackArtsTimingIndex = 0;
	AttackArtsTimingBitmap.Clear();
	AttackFlags.Clear(btl::AttackFlag_AutoAttack);
	AttackFlags.Clear(btl::AttackFlag_ArtsDamageTiming);
	AttackFlags.Clear(btl::AttackFlag_CancelCombo);
	AttackFlags.Clear(btl::AttackFlag_ArtsCancelCombo);
	AttackFlags.Clear(btl::AttackFlag_ArtsMove);
}

void btl::Character::InitializeAIData(bool bInInitial)
{
	if (Action != btl::ActionType_Move or AIMoveData.Mode != btl::AIMoveMode_Goal)
	{
		mm::Mem::Zero(&AIMoveData, sizeof(btl::AIMoveData));
	}

	bAutoAttack = false;
	bCancelComboEnable = false;

	if (bInInitial)
	{
		HealPotionRecheckRemaining = FLT_MAX;
		BladeStandAdjustRejudgeRemaining = 0.0f;
		BladeStandSideMemory = 0.0f;
		ChainAttackAutoSelectElapsed = 0.0f;
		BladeChangeAIElementalComboFinishSwapRemaining = 0.0f;
		BladeChangeAIPneumaElementChangeElapsed = 0.0f;
		StopAITimeRemaining = 0.0f;
		BladeChangeAIDelayRemaining = 0.0f;
		WarpElapsed = 0.0f;
		NotLandingNotBattleElapsed = 0.0f;
		Stamp = 0;
		WarpStuckElapsed = 0.0f;
		WarpDelayElapsed = 0.0f;
		BladeStandAngle = 150;
		bWarpForce = false;
		ChainAttackSlotSelect = NO_INDEX;
		bAIUseNavi = true;
		BladeSupportBitmap.Clear();
		mm::Mem::Zero(BladeSupportInterval);
		AutoAttackIndex = btl::AUTO_ATTACK_MAX;
	}
	else if (Action == btl::ActionType_Idle)
	{
		AutoAttackIndex = btl::AUTO_ATTACK_MAX;
	}

	BladeStandAdjustCondElapsed = 0.0f;
	BladeStandAdjustSkipRemaining = 0.0f;
	BladeStandAdjustFrameElapsed = 0.0f;
}

void btl::Character::InitializeArtsEffect(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData)
{
	Parameter->SetArtsEffect(InArtsData.GetEffect());

	if (InArtsData.GetEffect() == btl::ArtsEffectType_DamageRelease)
	{
		btl::UIManager::DispSystemMessage(this, btl::UISystemMessageType_DamageRelease, true);
	}

	Parameter->SetSuperArmorLevel(InArtsData.GetSuperArmorLevel());

	btl::ArtsDataType ArtsDataType = InArtsSlot.GetArtsDataType();
	const btl::ArtsData* ArtsData = &InArtsData;

	if (not IsBlade() and InArtsData.GetType() == btl::ArtsDataType_SpAttack and not InArtsData.IsSpAttackActMirror())
	{
		if (btl::Character* BladeCharacter = GetBuddyCharacter())
		{
			const btl::ArtsData& BladeArtsData = BladeCharacter->GetArtsSlotData(InArtsSlot.GetIndex());

			if (BladeArtsData.GetId())
			{
				ArtsData = &BladeArtsData;
			}
		}
	}

	uint32 EnhanceId = ArtsData->GetEnhanceId(InArtsSlot.GetLevel());

	Parameter->SetAdditionalEnhance(btl::AdditionalEnhanceType_Arts, EnhanceId);

	if (IsPlayer() and ArtsDataType == btl::ArtsDataType_Blade and InArtsSlot.GetIndex() < GF_BLADE_ARTS_MAX)
	{
		GfDataObjAcc DataAcc(ObjHandle);

		Parameter->SetAdditionalEnhance(btl::AdditionalEnhanceType_BladeArts, DataAcc.GetBladeArtsEnhance(InArtsSlot.GetIndex()));
	}

	if (ArtsData->IsArt())
	{
		SatisfyEnhanceCondition(btl::EnhanceType_BladeArtKizunaUp);

		if (mm::OneOf(ArtsDataType, btl::ArtsDataType_Driver, btl::ArtsDataType_Enemy))
		{
			SatisfyEnhanceCondition(btl::EnhanceType_DriverArtHeal);
			SatisfyEnhanceCondition(btl::EnhanceType_DriverArtDrainHP);

			if (IsPlayer())
			{
				SatisfyEnhanceCondition(btl::EnhanceType_ArtsPartyGaugeUp);
			}
		}
		else if (ArtsDataType == btl::ArtsDataType_Blade or (ArtsDataType == btl::ArtsDataType_SpAttack and not IsBlade()))
		{
			if (ArtsDataType == btl::ArtsDataType_SpAttack)
			{
				SatisfyEnhanceCondition(btl::EnhanceType_SpAttackAccumDamageUp);
			}

			SatisfyEnhanceCondition(btl::EnhanceType_BladeArtsAccumDamageUp);

			if (IsPlayer())
			{
				Parameter->AddPerfectAvoid(mm::Math::Trunc(SatisfyEnhanceCondition(btl::EnhanceType_PerfectAvoidAdd)));
			}

			if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_BladeArtsRemoveElementalAwake))
			{
				btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle);

				if (TargetCharacter and not TargetCharacter->IsDead())
				{
					if (TargetCharacter->Parameter->IsElementalAwake())
					{
						TargetCharacter->Parameter->EndElementalAwake();
					}
				}
			}

			if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_BladeArtsRemoveAngry))
			{
				btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle);

				if (TargetCharacter and not TargetCharacter->IsDead())
				{
					if (TargetCharacter->Parameter->IsAngry())
					{
						TargetCharacter->Parameter->SetAngry(false);
					}
				}
			}
		}
	}

	if (ArtsData->GetArtsType() == GfArtsType_Guard)
	{
		Parameter->SetBuff(btl::BuffType_GuardRecovery, btl::CharacterHandle(), nullptr, InArtsSlot.GetIndex(), 1.0f);
	}

	ElementalComboManager.SetPauseBallMove(ArtsData->GetArtsType() == GfArtsType_PauseElementalOrb);

	if (ArtsData->IsNoCollision())
	{
		SetCharacterCollisionEnable(false);
	}

	bArtsEffect = true;
}

void btl::Character::FinalizeArtsEffect(bool bInClearAdditionalEnhance)
{
	if (not bArtsEffect)
	{
		return;
	}

	Parameter->SetArtsEffect(btl::ArtsEffectType_None);
	Parameter->SetSuperArmorLevel(0);

	if (bInClearAdditionalEnhance)
	{
		Parameter->SetAdditionalEnhance(btl::AdditionalEnhanceType_Arts, 0);
		Parameter->SetAdditionalEnhance(btl::AdditionalEnhanceType_BladeArts, 0);
	}

	ClearBuff(btl::BuffType_GuardRecovery, false, true);
	ElementalComboManager.SetPauseBallMove(false);

	if (not btl::Utility::IsTrinityBlade(ObjHandle))
	{
		SetCharacterCollisionEnable(true);
	}

	bArtsEffect = false;
}

void btl::Character::ManagerPreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	PrevPosition = Position;
	ElementalEffectUIBitmap.Clear();

	Flags.Clear(btl::CharacterFlag_ControlCharacterCached);
	Flags.Clear(btl::CharacterFlag_ControlGroupCached);
	Flags.Clear(btl::CharacterFlag_LocomotionVertBlend);

	AttackFlags.Clear(btl::AttackFlag_ShootBullet);
	AttackFlags.Clear(btl::AttackFlag_HealEffect);

	if (IsBattle())
	{
		BanOperateFlags.Set(btl::BanOperateFlag_NoBattle, not btl::BattleGlobal::IsEnableBattle());

		if (BanOperateFlags.Test(btl::BanOperateFlag_BladeChange) and not btl::BladeChangeManager::IsRegister(ObjHandle))
		{
			BanOperateFlags.Clear(btl::BanOperateFlag_BladeChange);
		}

		if (BanOperateFlags.Test(btl::BanOperateFlag_BladeArts) and not btl::BladeArtsManager::IsRegister(ObjHandle))
		{
			BanOperateFlags.Clear(btl::BanOperateFlag_BladeArts);
		}

		if (BanOperateFlags.Test(btl::BanOperateFlag_SpAttack) and not btl::SpAttackManager::IsRegister(ObjHandle))
		{
			BanOperateFlags.Clear(btl::BanOperateFlag_SpAttack);
		}
	}
	else
	{
		BanOperateFlags.Clear();
	}
}

void btl::Character::ManagerUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	DeltaGameTime = InUpdateInfo.ElapsedGameTime;
	DeltaRealTime = InUpdateInfo.ElapsedRealTime;

	ActionFlags.Clear(btl::ActionFlag_Changed);
	AttackFlags.Clear(btl::AttackFlag_EnterBattleNow);

	SetupPosDir();

	bool bBattleOrGameOver = btl::BattleGlobal::IsBattle() or btl::BattleGlobal::IsGameOver();

	LandHeightMin = LandHeightSpForce;

	if (IsBattle())
	{
		if (IsInvalidDead(true))
		{
			if (const GfEnvKillInfo* KillInfo = GetEnvironmentSensor().GetKillInfo())
			{
				float HeightMin = KillInfo->Position.Y + 1.5f;

				if (LandHeightMin == FLT_MAX)
				{
					LandHeightMin = HeightMin;
				}
				else
				{
					LandHeightMin = mm::Math::Max(LandHeightMin, HeightMin);
				}
			}
		}

		bool bWaterSurfaceLandHeight = false;
		bool bWaterDiveLandHeight = false;

		if (Flags.Test(btl::CharacterFlag_FloatEnable) or Flags.Test(btl::CharacterFlag_FlyEnable))
		{
			bWaterSurfaceLandHeight = true;
		}
		else if (GetFightComboType() == btl::FightComboType_Smash)
		{
			bWaterSurfaceLandHeight = true;
		}
		else if (btl::SpAttackManager::IsRegister(ObjHandle)
			or (btl::DataManager::GetPermitElementalComboStage() == btl::ELEM_COMBO_STAGE_MAX and btl::DataManager::GetPermitGroupIndex() == GetGroupIndex())
			or (IsBlade() and ObjId == GfBladeId_Pneuma))
		{
			bWaterDiveLandHeight = true;
		}

		if (bWaterSurfaceLandHeight or bWaterDiveLandHeight)
		{
			if (const GfEnvWaterInfo* WaterInfo = GetEnvironmentSensor().GetWaterInfo())
			{
				float HeightMin;

				if (bWaterSurfaceLandHeight)
				{
					HeightMin = WaterInfo->Height - 0.05f;
				}
				else
				{
					HeightMin = WaterInfo->Height + 0.05f - FloatHeight;
				}

				if (LandHeightMin == FLT_MAX)
				{
					LandHeightMin = HeightMin;
				}
				else
				{
					LandHeightMin = mm::Math::Max(LandHeightMin, HeightMin);
				}
			}
		}

		bool bMoving = not mm::Vec3::IsNearlyZero(LinearVelocity);

		if (InUpdateInfo.ElapsedGameTime > MM_SMALL_FLOAT)
		{
			if (bMoving and SpeedXZ > MM_SMALL_FLOAT)
			{
				float MovePct = mm::Vec3::DistanceXZ(Position, PositionBeforeMove) / SpeedXZ / InUpdateInfo.GameUpdateSpeed;

				if (MovePct < 1.0f)
				{
					MoveAmountXZ = mm::Math::Trunc(MovePct * UINT8_MAX);
				}
				else
				{
					MoveAmountXZ = UINT8_MAX;
				}
			}
			else
			{
				if (mm::OneOf(Animation, btl::AnimationType_MoveForward, btl::AnimationType_MoveBackward, btl::AnimationType_Run))
				{
					MoveAmountXZ = 0;
				}
				else
				{
					MoveAmountXZ = UINT8_MAX;
				}
			}

			if (LinearVelocity.Y >= 0.0f)
			{
				FallElapsed = 0.0f;
			}
			else if (Position.Y < PositionBeforeMove.Y and ((Position.Y - PositionBeforeMove.Y) / LinearVelocity.Y / InUpdateInfo.GameUpdateSpeed) >= 0.6f)
			{
				FallElapsed = 0.0f;
			}
			else
			{
				FallElapsed += GetDeltaRealFrame();
			}
		}
		else
		{
			MoveAmountXZ = UINT8_MAX;
			FallElapsed = 0.0f;
		}

		if (bMoving and not mm::Vec3::IsNearlyZero(PrevLinearVelocity))
		{
			mm::Vec3 MoveTargetDirection = btl::Utility::NormalizedXZ(LinearVelocity);
			mm::Vec3 PrevMoveTargetDirection = btl::Utility::NormalizedXZ(PrevLinearVelocity);

			if (btl::Utility::CalcAngle(MoveTargetDirection, PrevMoveTargetDirection, false) >= mm::Math::DegToRad(70.0f))
			{
				TurnStuckElapsed += GetDeltaRealFrame();
			}
			else
			{
				TurnStuckElapsed = 0.0f;
			}
		}
		else
		{
			TurnStuckElapsed = 0.0f;
		}

		PrevLinearVelocity = LinearVelocity;
	}
	else
	{
		PrevLinearVelocity = mm::Vec3::Zero;
		MoveAmountXZ = UINT8_MAX;
		FallElapsed = 0.0f;
		TurnStuckElapsed = 0.0f;
	}

	bool bJump = Flags.Test(btl::CharacterFlag_Jump);

	LinearVelocity = mm::Vec3::Zero;
	AngularVelocity = 0.0f;
	Flags.Clear(btl::CharacterFlag_AnimationLocomotionRotation);
	Flags.Clear(btl::CharacterFlag_Jump);

	SlowProc();

	if (IsBattle())
	{
		if (not IsStop())
		{
			if (IsMoveFree())
			{
				MoveFreeElapsed += GetDeltaRealFrame();

				if (MoveFreeElapsed >= 10.0f)
				{
					MoveStuckElapsed = 0.0f;
					MoveFreeElapsed = 0.0f;
				}
			}
			else
			{
				MoveStuckElapsed += GetDeltaRealFrame();
				MoveFreeElapsed = 0.0f;
			}
		}

		UpdateSpecialEnhance();

		if (not IsBounceAnimation(Animation))
		{
			BounceCount = 0;
		}

		if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
		{
			bool bWasLanding = Flags.Test(btl::CharacterFlag_Landing);
			bool bLanding = false;

			if (not bJump and ExternalForce.Y <= 0.0f)
			{
				if (Flags.Test(btl::CharacterFlag_Floating) and Position.Y <= (GetLandHeight() + 0.05f))
				{
					ExternalForce.Y = 0.0f;
					GravityStrength = 1.0f;

					bLanding = true;
				}
				else if (not Flags.Test(btl::CharacterFlag_Floating) and ColiObj->TestAttr(fw::ColiObjAttr_Landing))
				{
					bLanding = true;
				}
				else if (LandHeightMin != FLT_MAX and Position.Y <= (LandHeightMin + 0.05f))
				{
					bLanding = true;
				}
			}

			Flags.Set(btl::CharacterFlag_Landing, bLanding);

			if (bLanding)
			{
				Flags.Clear(btl::CharacterFlag_LocomotionVertMove);
				Flags.Clear(btl::CharacterFlag_LocomotionVertMoveLatch);

				if (bWasLanding)
				{
					ExternalForce.Y = 0.0f;
					GravityStrength = 1.0f;
				}
				else
				{
					LandingProc(FallElapsed < 5.0f, false);
				}
			}
		}
		else
		{
			ExternalForce.Y = 0.0f;
			GravityStrength = 1.0f;

			Flags.Clear(btl::CharacterFlag_LocomotionVertMove);
			Flags.Clear(btl::CharacterFlag_LocomotionVertMoveLatch);
			Flags.Set(btl::CharacterFlag_Landing);
		}

		if (Flags.Test(btl::CharacterFlag_Landing)
			and (Flags.Test(btl::CharacterFlag_Bounce) or ExternalForce.Y == 0.0f)
			and GetFightComboType() == btl::FightComboType_Rising)
		{
			Parameter->ClearFightCombo();
		}

		if (Flags.Test(btl::CharacterFlag_Landing) or Flags.Test(btl::CharacterFlag_Flying))
		{
			FallStartHeight = -FLT_MAX;
		}
		else
		{
			FallStartHeight = mm::Math::Max(FallStartHeight, Position.Y);
		}
	}
	else
	{
		MoveStuckElapsed = 0.0f;

		if (IsPlayer() and IsForward())
		{
			if (IsDead())
			{
				if (not bBattleOrGameOver or btl::BattleChallengeManager::IsWaveInterval())
				{
					if (not btl::BattleGlobal::IsGameOver())
					{
						btl::NotifyDirectDamageData DirectDamageData;

						DirectDamageData.Type = btl::DirectDamageType_BattleEndHeal;
						DirectDamageData.Damage = 1;
						DirectDamageData.bHeal = true;

						NotifyDirectDamage(DirectDamageData);

						DeleteEffect(btl::EffectType_Dead, 0);
					}
				}
				else
				{
					if (not EffectHandles[btl::EffectType_Dead])
					{
						bool bDeadEffect = true;

						if (not Flags.Test(btl::CharacterFlag_Landing))
						{
							if (Position.Y > (GetLandHeight() + 2.0f))
							{
								bDeadEffect = false;
							}
							else if (const GfEnvKillInfo* KillInfo = GetEnvironmentSensor().GetKillInfo())
							{
								if (Position.Y <= KillInfo->Position.Y)
								{
									bDeadEffect = false;
								}
							}
						}

						if (bDeadEffect)
						{
							CreateDeadEffect();
						}
					}
				}
			}
			else
			{
				if (IsAnimationState("S_lure"))
				{
					if (not Flags.Test(btl::CharacterFlag_Lure))
					{
						btl::TalkManager::SkipLotteryOnce();

						NotifyTalkTrigger(btl::TalkTriggerType_AutoAttack, 2);

						Flags.Set(btl::CharacterFlag_Lure);
					}
				}
				else
				{
					Flags.Clear(btl::CharacterFlag_Lure);
				}

				DeleteEffect(btl::EffectType_Dead);
			}
		}
	}

	if (GfGameInsideBattleLock::IsActive())
	{
		InsideBattleLockRemaining -= DeltaRealTime;

		if (InsideBattleLockRemaining < 0.0f)
		{
			bool bInsideBattleLock;

			if (IsPlayer())
			{
				bInsideBattleLock = GfGameInsideBattleLock::IsInside(Position);
			}
			else
			{
				bInsideBattleLock = GfGameInsideBattleLock::IsInside(ObjHandle);
			}

			if (not bInsideBattleLock and Flags.Test(btl::CharacterFlag_InsideBattleLock) and not IsControlCharacter())
			{
				bInsideBattleLock = true;
			}

			if (bInsideBattleLock)
			{
				InsideBattleLockRemaining = mm::ThreadRand::Float(4.0f, 6.0f);
			}
			else
			{
				InsideBattleLockRemaining = 0.0f;
			}

			Flags.Set(btl::CharacterFlag_InsideBattleLock, bInsideBattleLock);
		}
	}
	else
	{
		InsideBattleLockRemaining = 0.0f;

		Flags.Clear(btl::CharacterFlag_InsideBattleLock);
	}

	if (Flags.Test(btl::CharacterFlag_AwakeningImmortal) and not btl::BattleGlobal::IsAwakening())
	{
		Flags.Clear(btl::CharacterFlag_AwakeningImmortal);
		Flags.Clear(btl::CharacterFlag_AwakeningHeal);
	}

	UpdateTarget();

	if (IsPlayer() and IsForward())
	{
		CheckWeaponDistance(TargetObjHandle);
	}

	UpdateAttackTimers();
	AlphaAnimation(btl::AlphaType_ALL);

	auto ExitAwakening = [&]() -> bool
	{
		btl::BladeChangeType BladeChangeType = btl::BladeChangeType_AwakeningEndReset;

		if (IsLanding())
		{
			if (not bBattleOrGameOver)
			{
				BladeChangeType = btl::BladeChangeType_AwakeningEndField;

				btl::BattleGlobal::SetAwakeningWin();
			}
			else if (IsBattle())
			{
				if (btl::CharacterManager::IsExistBattleEnemy())
				{
					BladeChangeType = btl::BladeChangeType_AwakeningEndBattle;
				}
				else
				{
					BladeChangeType = btl::BladeChangeType_AwakeningEndField;

					btl::BattleGlobal::SetAwakeningWin();
				}
			}
		}

		bool bSuccess = btl::BladeChangeManager::StartBladeChange(ObjHandle, GetBuddyObjHandle(), btl::BattleGlobal::GetHomuraHikariSlot(), BladeChangeType, false);

		if (bSuccess)
		{
			btl::BattleGlobal::SetAwakening(false);

			BladeTimerMode = btl::BladeTimerMode_None;

			if (IsBattle())
			{
				SetAction(btl::ActionType_BladeChange);
			}
		}

		return bSuccess;
	};

	if (BladeTimerMode == btl::BladeTimerMode_None)
	{
		if (IsPlayer() and ObjId == GfDriverId_Rex)
		{
			if (GfDataObjAcc(ObjHandle).GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_PNEUMA
				and not btl::ChainAttackManager::IsProc(false)
				and not btl::BladeChangeManager::IsRegister(ObjHandle))
			{
				if (not btl::BattleGlobal::IsAlwaysAwakening()
					and (not btl::BattleGlobal::IsAwakening() or btl::BattleGlobal::GetAwakeningElapsed() >= btl::BalanceAccess::GetAwakeningDuration() * 1.5f))
				{
					ExitAwakening();
				}
			}
		}
	}
	else
	{
		bool bAdvanceTimer = bBattleOrGameOver;

		if (BladeTimerMode == btl::BladeTimerMode_ForceHikariEnter)
		{
			if (mm::OneOf(ActionReactionType, btl::ReactionType_Blow, btl::ReactionType_Down, btl::ReactionType_Rising, btl::ReactionType_Smash))
			{
				if (GfDataObjAcc(ObjHandle).GetActiveBladeSlot() != btl::BattleGlobal::GetHomuraSlot())
				{
					BladeTimer = 0.0f;
				}
			}
			else
			{
				BladeTimer = 0.0f;
			}
		}
		else if (BladeTimerMode == btl::BladeTimerMode_Awakening)
		{
			if (btl::BattleGlobal::IsAlwaysAwakening())
			{
				BladeTimer = 999999.0f;
			}
			else
			{
				if (not btl::BattleGlobal::IsAwakening()
					or not btl::BattleGlobal::IsEnableBattle()
					or not btl::CharacterManager::IsExistBattleEnemy()
					or (btl::BattleChallengeManager::IsProc() and btl::BattleChallengeManager::IsResult())
					or btl::BattleGlobal::GetAwakeningElapsed() >= btl::BalanceAccess::GetAwakeningDuration() * 1.5f)
				{
					BladeTimer = 0.0f;
				}
			}
		}

		if (bAdvanceTimer and BladeTimer > DeltaGameTime)
		{
			BladeTimer = BladeTimer - DeltaGameTime;
		}
		else
		{
			if (not btl::ChainAttackManager::IsProc(false))
			{
				if (BladeTimerMode == btl::BladeTimerMode_Awakening)
				{
					if (mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts)
						and not IsDead()
						and not ExitAwakening())
					{
						BladeTimer = 0.01f;
					}
				}
				else
				{
					BladeTimer = 0.0f;
					BladeTimerMode = btl::BladeTimerMode_None;
				}
			}
		}
	}

	if (LandingSeCooldown != 0)
	{
		if (bBattleOrGameOver)
		{
			uint16 Elapsed = mm::Math::Trunc(DeltaRealTime * 60000.0f);

			if (Elapsed < LandingSeCooldown)
			{
				LandingSeCooldown -= Elapsed;
			}
			else
			{
				LandingSeCooldown = 0;
			}
		}
		else
		{
			LandingSeCooldown = 0;
		}
	}

	if (bBattleOrGameOver)
	{
		ElementalComboManager.Update(GetDeltaFrame(false));
	}
	else if (IsBattle())
	{
		ElementalComboManager.UpdateStage(GetDeltaFrame(false));
	}
	else
	{
		ElementalComboManager.Reset(true);
	}

	uint32 HpLimitPct = UINT32_MAX;

	if (bBattleOrGameOver)
	{
		for (uint32 i = 0; i < GfQuestManager::GetReduceHpQuestCount(); ++i)
		{
			if (GfQuestHandle ReduceHpQuestHandle = GfQuestManager::GetReduceHpQuest(i))
			{
				uint32 ReduceHpPct = GfQuestTaskUtil::GetReduceHpLimit(ReduceHpQuestHandle, ObjHandle);

				if (ReduceHpPct != 0)
				{
					HpLimitPct = ReduceHpPct;

					break;
				}
			}
		}
	}
	else if (not IsBattle())
	{
		HpLimitPct = 0;
	}

	if (HpLimitPct != UINT32_MAX)
	{
		SetLimitHp(HpLimitPct);
	}

	if (btl::BattleGlobal::IsEvent())
	{
		for (uint32 i = 0; i < btl::EffectType_COUNT; ++i)
		{
			DeleteEffect((btl::EffectType)i);
		}
	}

	ApplyCharacterCollisionEnable();
}

void btl::Character::ManagerPostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (Flags.Test(btl::CharacterFlag_Stop))
	{
		StopRemaining -= InUpdateInfo.ElapsedRealTime;

		if (StopRemaining <= 0.0f)
		{
			StopEnd();
		}
	}
	else
	{
		if (StopRemaining > 0.0f)
		{
			Flags.Set(btl::CharacterFlag_Stop);
		}
	}

	if (Flags.Test(btl::CharacterFlag_Warp))
	{
		fw::Transform& Transform = GetObj()->GetTransformComponent()->GetRootFrame()->MakeWorldTransform();

		Transform.Position = PendingWarpPosition;

		if (Flags.Test(btl::CharacterFlag_WarpRotation))
		{
			Transform.Rotation = PendingWarpRotation;
		}

		ResetWarp(true);
	}

	if (not IsPlayer())
	{
		if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
		{
			if (Flags.Test(btl::CharacterFlag_EnableGravity))
			{
				ColiObj->SetAdsorption(CollisionAdsorption);
			}
			else
			{
				ColiObj->SetAdsorption(0.0f);
			}
		}
	}

	SetupPosDir();

	if (IsBattle())
	{
		WeaponMountProc();

		if (not IsForward() and IsControlCharacterGroup() and GfGameManager::IsPlayerFinishBattleState())
		{
			if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
			{
				if (not BuddyCharacter->IsBattle())
				{
					Flags.Set(btl::CharacterFlag_ReturnField);
				}
			}
		}
	}
	else
	{
		ClearActionCommands();

		if (IsDriver())
		{
			if (Flags.Test(btl::CharacterFlag_WeaponMotion))
			{
				GfObjUtil::ResetWeaponMotion(ObjHandle);

				Flags.Clear(btl::CharacterFlag_WeaponMotion);
			}

			Flags.Set(btl::CharacterFlag_WeaponMount);

			if (WeaponAlphaResetRemaining >= 0.0f)
			{
				WeaponAlphaResetRemaining -= DeltaRealTime;

				if (WeaponAlphaResetRemaining <= 0.0f)
				{
					AlphaSetRate[btl::AlphaSetType_Weapon] = -1.0f;
					WeaponAlphaResetRemaining = -1.0f;
				}
			}
		}
	}

	if (IsControlCharacter())
	{
		btl::BattleGlobal::SetControlTargetObjHandle(AttackTargetObjHandle ? AttackTargetObjHandle : TargetObjHandle);
	}

	if (IsPlayer() and ObjId == GfDriverId_Rex)
	{
		uint32 ActiveBladeSlot = GfDataObjAcc(ObjHandle).GetActiveBladeSlot();
		GfHomuraMode HomuraMode = GfHomuraMode_Homura;

		if (ActiveBladeSlot != btl::BattleGlobal::GetHomuraSlot())
		{
			if (ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				HomuraMode = GfHomuraMode_Hikari;
			}
			else if (ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_PNEUMA or btl::BattleGlobal::IsPneuma())
			{
				HomuraMode = GfHomuraMode_Pneuma;
			}
			else if (btl::BattleGlobal::IsHikari())
			{
				HomuraMode = GfHomuraMode_Hikari;
			}
		}

		btl::UIManager::SetHomuraMode(HomuraMode);
	}

	bool bPreciseDynamics = Flags.Test(btl::CharacterFlag_PreciseDynamics);

	if (bPreciseDynamics != Flags.Test(btl::CharacterFlag_CachedPreciseDynamics))
	{
		if (GfComDynamics* DynamicsComponent = GetObj()->GetDynamicsComponent())
		{
			DynamicsComponent->SetForcePreciseDynamics(bPreciseDynamics);
		}

		Flags.Set(btl::CharacterFlag_CachedPreciseDynamics, bPreciseDynamics);
	}

	Flags.Clear(btl::CharacterFlag_PreciseDynamics);

	if (Flags.Test(btl::CharacterFlag_BuddyWarp) and not IsBattle())
	{
		Flags.Clear(btl::CharacterFlag_BuddyWarp);
	}

	UpdateCameraFade();
	UpdateEffect();
	UpdateCustomVoiceEndFlag();

	DamageCharacterHandle = btl::CharacterHandle();
}

void btl::Character::BattleEndInitialize()
{
	Flags.Clear(btl::CharacterFlag_SurvivedOnce);
	Flags.Clear(btl::CharacterFlag_AwakeningRescueOnce);
	Flags.Clear(btl::CharacterFlag_AwakeningImmortal);
	Flags.Clear(btl::CharacterFlag_AwakeningHeal);
	Flags.Set(btl::CharacterFlag_NotEnterBattle);
	DriverArtsExecCount = 0;
	CancelComboRemaining = -1.0f;
	PerfectAvoidRemaining = 0.0f;
	InitialReactionRemaining = 0.0f;
	NoDamageRemaining = 0.0f;
	SuperArmorRemaining = 0.0f;
	AttackRandomElapsed = 0.7f;
	NoHealThankRemaining = 0.0f;
	CriticalRateBoost = 0;
	GuardRateBoost = 0;
	CriticalChainCount = 0;
	AvoidCount = 0;
	AttackFlags.Clear(btl::AttackFlag_HitAnyTarget);
	InitialReactionType = btl::ReactionType_None;
	InitialReactionLevel = 0;

	Parameter->BattleEndInitialize();

	if (IsControlCharacter())
	{
		btl::TalkManager::ResetBattleStartAdvantage();
	}

	if (IsPlayer())
	{
		GfObjUtil::SetInvincible(ObjHandle, false, false);
	}
}

void btl::Character::NotifyBattleStart(bool bInFieldReaction)
{
	Parameter->BattleStart();

	Flags.Set(btl::CharacterFlag_Battle);

	if (Flags.Test(btl::CharacterFlag_NotEnterBattle) and not bInFieldReaction)
	{
		btl::ArtsPaletteData& ArtsPalette = GetArtsPalette();

		if (not IsBlade())
		{
			bool bSurpriseRecastRecharge = false;

			if (not IsPlayer()
				and not IsBossOrNamed()
				and not AttackFlags.Test(btl::AttackFlag_EnterBattleDamage)
				and not GfGameInsideBattleLock::IsActive()
				and not btl::BattleChallengeManager::IsProc()
				and not btl::BattleGlobal::IsDifficultyEasy())
			{
				if (btl::Character* TargetCharacter = GetTargetCharacter())
				{
					if (not TargetCharacter->IsBattle())
					{
						bSurpriseRecastRecharge = true;
					}
				}
			}

			for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
			{
				btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

				if (ArtsSlot.IsValid())
				{
					if (SatisfyEnhanceCondition(btl::EnhanceType_DriverArtStartReady + i) > 0.0f)
					{
						ArtsSlot.AddRecast(1.0f, true);
					}
					else
					{
						ArtsSlot.ResetRecast(true);

						if (bSurpriseRecastRecharge)
						{
							float RecastRate = ArtsSlot.GetRecastRate();

							if (RecastRate < 0.8f)
							{
								ArtsSlot.AddRecast(mm::Math::Min(0.8f - RecastRate, 0.5f), true);
							}
						}
					}
				}
			}
		}
		else
		{
			if (not btl::BladeChangeManager::IsRegister(ObjHandle))
			{
				float SupportArtsStartRate = btl::BalanceAccess::GetSupportArtsStartRate();

				for (uint32 i = 0; i < btl::ARTS_SUPPORT_SLOT_MAX; ++i)
				{
					btl::ArtsSlotData& SupportSlot = ArtsPalette.GetSupportSlot(i);

					if (SupportSlot.IsValid())
					{
						SupportSlot.AddRecast(SupportArtsStartRate, true);
					}
				}

				if (not btl::Utility::IsSatisfyCondition(btl::ConditionType_ElementalCombo) and not IsControlCharacterGroup())
				{
					btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(0);

					if (ArtsSlot.IsValid())
					{
						ArtsSlot.AddRecast(0.9f, true);
					}
				}
			}
		}

		if (IsControlCharacter() and btl::BattleGlobal::IsValidAutoMode())
		{
			btl::BattleGlobal::SetPlayerAutoOperate(true);
		}
	}

	if (NaviObj and Flags.Test(btl::CharacterFlag_NaviEnable))
	{
		SetNaviGoal(Position + (Direction * 3.0f));

		NaviObj->SetStartPos(Position);
		NaviObj->SetEndPos(NaviGoalPosition);
		NaviObj->SetActive(true);

		Flags.Clear(btl::CharacterFlag_NaviFail);
	}

	ResetForce();
	StopTurn();

	IKState = btl::CharacterIKState_Off;

	Flags.Clear(btl::CharacterFlag_AttackTargetPlane);
	AnimationMoveDistanceCache.Clear();

	mm::Mem::Zero(EnhanceTimers);

	FinalizeArtsEffect(true);

	CollisionAdsorption = 0.05f;

	if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
	{
		CollisionAdsorption = ColiObj->GetAdsorption();

		if (CollisionAdsorption <= 0.0f)
		{
			CollisionAdsorption = 0.05f;

			ColiObj->SetAdsorption(0.05f);
		}

		ColiObj->SetState(fw::ColiObjState_Slide, true);
	}

	Flags.Set(btl::CharacterFlag_EnableGravity);

	btl::DataManager::InitializeComboRequestUI();

	SetupRescueTarget();
	SetupPickupHealPotion();
	ResetDelayVoice();
	ResetDelayAttack();

	TurnDirection = Direction;
	WeaponAlphaResetRemaining = -1.0f;
	BladeTimerMode = btl::BladeTimerMode_None;
	SpeedXZ = 0.0f;
	WarpElapsed = 0.0f;
	BladeTimer = 0.0f;

	AttackFlags.Clear(btl::AttackFlag_HitAnyTarget);

	Flags.Clear(btl::CharacterFlag_BattleOpening);
	Flags.Clear(btl::CharacterFlag_ReturnField);
	Flags.Clear(btl::CharacterFlag_ExitBattle);
	Flags.Clear(btl::CharacterFlag_ExitBattleForce);
	Flags.Clear(btl::CharacterFlag_PutAwayWeapon);
	Flags.Clear(btl::CharacterFlag_Escape);
	Flags.Clear(btl::CharacterFlag_BackHome);
	Flags.Clear(btl::CharacterFlag_SelfDestruct);
	Flags.Clear(btl::CharacterFlag_FloatLandDead);
	Flags.Clear(btl::CharacterFlag_ForceDeleteEffect);
	Flags.Clear(btl::CharacterFlag_CachedInvincible);
	Flags.Clear(btl::CharacterFlag_Invincible);
	Flags.Clear(btl::CharacterFlag_SufferDamage);
	Flags.Clear(btl::CharacterFlag_ObjDestroyRequest);
	Flags.Clear(btl::CharacterFlag_FallHitDead);
	Flags.Clear(btl::CharacterFlag_KizunaMax);

	Flags.Set(btl::CharacterFlag_FieldReaction, bInFieldReaction);

	PrevKizunaStage = UINT8_MAX;
	bDeadWarp = false;

	if (IsBlade())
	{
		uint32 KizunaLinkId = Parameter->GetKizunaLinkId();
		uint32 KizunaLinkActType = BTL_Bl_KizunaLink_SpActType(KizunaLinkId);
		uint32 KizunaLinkStandDir = BTL_Bl_KizunaLink_StandDir(KizunaLinkId);

		BladeStandAngle = 150;

		if (KizunaLinkActType == 3)
		{
			if (KizunaLinkStandDir == 1)
			{
				BladeStandAngle = 30;
			}
			else if (KizunaLinkStandDir == 3)
			{
				BladeStandAngle = 100;
			}
		}

		WarpDelayElapsed = 0.0f;

		Flags.Clear(btl::CharacterFlag_AwakeningRescueOnce);
	}

	if (GfComSound* SoundComponent = GetObj()->GetSoundComponent())
	{
		SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, Parameter->GetAttribute());
	}

	if (IsPlayer())
	{
		if (IsControlCharacter())
		{
			btl::BattleGlobal::SetExitBattle(false);
		}

		if (ObjId == GfBladeId_Hanabuster)
		{
			InitializeHanaBusterAlpha(false);
		}
		else if (ObjId == GfDriverId_Rex)
		{
			GfDataObjAcc DataAcc(ObjHandle);

			btl::BattleGlobal::SetHikari(DataAcc.GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_HIKARI or GfDataBlade::IsHikariCurrent());
			btl::BattleGlobal::SetPneuma(DataAcc.GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_PNEUMA);

			GfHomuraMode HomuraMode = GfHomuraMode_Homura;

			if (btl::BattleGlobal::IsPneuma())
			{
				HomuraMode = GfHomuraMode_Pneuma;
			}
			else if (btl::BattleGlobal::IsHikari())
			{
				HomuraMode = GfHomuraMode_Hikari;
			}

			btl::UIManager::SetHomuraMode(HomuraMode);
		}

		Flags.Set(btl::CharacterFlag_KizunaLinkEffect, IsDriver());
	}
	else
	{
		LandHeightSpForce = FLT_MAX;

		if (btl::BalanceAccess::IsSpForceLandEnemy(ObjId))
		{
			if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
			{
				LandHeightSpForce = ControlCharacter->GetLandHeight() + FlyHeight - 5.0f;
			}
		}

		if (IsDriver() and mm::OneOf(DriverType, GfDriverType_Unique, GfDriverType_Common))
		{
			GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
			GfObjUtil::ResetWeaponMotion(ObjHandle);
		}

		if (IsDriver() or btl::BalanceAccess::IsSpKizunaLineEnemy(ObjId))
		{
			Flags.Set(btl::CharacterFlag_KizunaLinkEffect, true);
		}

		btl::Utility::RegisterEnemyBook(btl::EnemyBookType_InBattle, ObjHandle, 0);
	}
}

void btl::Character::NotifyBattleEnd()
{
	Parameter->BattleEnd();

	Flags.Clear(btl::CharacterFlag_Battle);

	if (NaviObj)
	{
		NaviObj->SetActive(false);
	}

	if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
	{
		ColiObj->SetState(fw::ColiObjState_Slide, false);
		ColiObj->SetAdsorption(CollisionAdsorption);
	}

	if (IsPlayer())
	{
		if (not IsBlade() and GfMountManager::GetMountType(ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_In)
		{
			GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
			GfObjUtil::ResetWeaponMotion(ObjHandle);

			Flags.Set(btl::CharacterFlag_WeaponMotion);
		}

		if (ObjId == GfBladeId_Hanabuster)
		{
			Flags.Clear(btl::CharacterFlag_ForceAlphaUpdateOnce);

			RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, 0.5f, false);

			Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);

			RegisterAlphaAnimation(btl::AlphaType_SubEx, 1.0f, 0.0f, false);

			Flags.Clear(btl::CharacterFlag_HanaBusterReboot);
		}

		WeaponAlphaResetRemaining = 1.0f;
	}
	else if (not IsDead() and Action == btl::ActionType_Arts and Animation != btl::AnimationType_WeaponInIdle)
	{
		SetAnimationDirect(btl::AnimationType_WeaponInIdle);
	}

	Flags.Clear(btl::CharacterFlag_ExitBattleForce);

	DeleteKizunaLinkEffect(true);
	DeleteEffect(btl::EffectType_KizunaAura);
	SetAction(btl::ActionType_None);
	StopTurn();

	IKState = btl::CharacterIKState_Off;
	Animation = btl::AnimationType_COUNT;
	AnimationName.Clear();

	ResetDelayVoice();
	ResetDelayAttack();

	GfObjUtil::SetLimitHp(ObjHandle, Parameter->GetLimitHp());

	if (BladeTimerMode == btl::BladeTimerMode_Awakening)
	{
		btl::BladeChangeManager::StartBladeChange(ObjHandle, GetBuddyObjHandle(), btl::BattleGlobal::GetHomuraHikariSlot(), btl::BladeChangeType_AwakeningEndReset, false);
	}

	if (IsControlCharacter())
	{
		if (not btl::BattleGlobal::IsBattle())
		{
			btl::TalkManager::ResetBattleStartAdvantage();
		}

		if (not btl::BattleChallengeManager::IsProc())
		{
			btl::BattleGlobal::SetPlayerAutoOperate(false);
		}

		btl::BattleGlobal::ResultOCG();
	}

	FullBurstState = NO_INDEX;
	FullBurstElapsed = 0.0f;
	WarpElapsed = 0.0f;
	BladeTimer = 0.0f;
	BanOperateFlags.Clear();
	BladeTimerMode = btl::BladeTimerMode_None;

	AttackFlags.Clear(btl::AttackFlag_EnterBattleDamage);
	AttackFlags.Clear(btl::AttackFlag_HitAnyTarget);
	AttackFlags.Clear(btl::AttackFlag_WeaponJustDistance);

	bDeadWarp = false;

	Flags.Clear(btl::CharacterFlag_FieldReaction);
	Flags.Clear(btl::CharacterFlag_ForceDeleteEffect);
	Flags.Clear(btl::CharacterFlag_ObjDestroyRequest);
	Flags.Clear(btl::CharacterFlag_EnableRescueTarget);
	Flags.Clear(btl::CharacterFlag_SufferDamage);
	Flags.Clear(btl::CharacterFlag_Invincible);
	Flags.Clear(btl::CharacterFlag_CachedInvincible);

	for (uint32 i = 0; i < btl::AlphaSetType_COUNT; ++i)
	{
		AlphaSetRate[i] = 1.0f;
	}

	for (uint32 i = 0; i < btl::AlphaType_COUNT; ++i)
	{
		AlphaInfos[i] = btl::AlphaInfo();
	}

	ResetHateRingData();
	CancelButtonChallenge();
	StopEnd();
	ReflectAnimationSpeed(true);
}

void btl::Character::NotifySufferDamage(const GfMsgObjNotifyDamage& InMsg)
{
	if (const GfMsgObjDamage* DamageMsg = InMsg.SrcMsg->TryAs<GfMsgObjDamage>())
	{
		if (DamageMsg->bEnterBattle)
		{
			AttackFlags.Set(btl::AttackFlag_EnterBattleDamage);
		}
		else if (IsBattle())
		{
			Flags.Set(btl::CharacterFlag_SufferDamage);
		}

		if (not IsPlayer() and not IsBattle())
		{
			if (InitialReactionType == btl::ReactionType_None
				or IsPriorityReaction(DamageMsg->ReactionType, InitialReactionType)
				or (InitialReactionType == DamageMsg->ReactionType and DamageMsg->ReactionLevel > InitialReactionLevel))
			{
				InitialReactionType = DamageMsg->ReactionType;
				InitialReactionLevel = DamageMsg->ReactionLevel;
				InitialReactionRemaining = 1.0f;
			}
		}

		if (DamageMsg->Type == GfDamageType_FallHit and DamageMsg->HpDamage >= Parameter->GetMaxHp())
		{
			Flags.Set(btl::CharacterFlag_FallHitDead);
		}

		if (Flags.Test(btl::CharacterFlag_AwakeningImmortal) and Parameter->GetHp() == 1)
		{
			Flags.Set(btl::CharacterFlag_AwakeningHeal);
		}
	}
}

void btl::Character::NotifyBuddyFightCombo(btl::FightComboType InFightComboType)
{
	if (CanPlayCustomVoice(btl::CustomVoiceType_FightCombo))
	{
		btl::FightComboType VoiceFightComboType = (btl::FightComboType)GetCustomVoiceParam(btl::CustomVoiceType_FightCombo);

		if (mm::OneOf(VoiceFightComboType, btl::FightComboType_None, InFightComboType))
		{
			PlayCustomVoice(btl::CustomVoiceType_FightCombo);
		}
	}
}

void btl::Character::NotifyBuddySufferFightCombo(btl::FightComboType InFightComboType)
{
	if (CanPlayCustomVoice(btl::CustomVoiceType_SufferFightCombo))
	{
		btl::FightComboType VoiceFightComboType = (btl::FightComboType)GetCustomVoiceParam(btl::CustomVoiceType_SufferFightCombo);

		if (mm::OneOf(VoiceFightComboType, btl::FightComboType_None, InFightComboType))
		{
			PlayCustomVoice(btl::CustomVoiceType_SufferFightCombo);
		}
	}
}

void btl::Character::NotifyBuddyWarp()
{
	if (not IsForward())
	{
		Flags.Set(btl::CharacterFlag_BuddyWarp);
	}
}

void btl::Character::NotifyElementalCombo()
{
	if (not IsForward())
	{
		PlayCustomVoice(btl::CustomVoiceType_ElementalCombo);
	}
}

void btl::Character::NotifySufferElementalCombo()
{
	if (not IsForward())
	{
		PlayCustomVoice(btl::CustomVoiceType_SufferElementalCombo);
	}
}

void btl::Character::NotifyBuffStart(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle)
{
	CreateBuffEffect(InBuffType, true);

	if (GetBuffEffectType(InBuffType) == btl::EffectType_COUNT)
	{
		if (BTL_Buff_SE(InBuffType))
		{
			if (BTL_Buff_Buff(InBuffType))
			{
				PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_Buff, nullptr, true);
			}
			else
			{
				PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_Debuff, nullptr, true);
			}
		}
	}
}

void btl::Character::NotifyElementalAwakeStart()
{
	if (btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_Angry))
	{
		PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_Angry, nullptr, true);
	}

	NotifyTalkTrigger(btl::TalkTriggerType_Angry);
	CreateElementalAwakeEffect();
	UpdateElementalAwakeEffect();
}

void btl::Character::NotifyElementalAwakeEnd()
{
	DeleteEffect(btl::EffectType_ElementalAwake, 5);
}

void btl::Character::NotifyBuffEnd(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle, bool bInExpired)
{
	if (bInExpired and InBuffType == btl::BuffType_Doom and IsForward())
	{
		btl::NotifyDirectDamageData DirectDamageData;

		DirectDamageData.Type = btl::DirectDamageType_Doom;
		DirectDamageData.SourceCharacter = btl::CharacterManager::GetCharacter(InSourceCharacterHandle);

		NotifyDirectDamage(DirectDamageData);
	}

	btl::EffectType EffectType = GetBuffEffectType(InBuffType);

	if (not mm::OneOf(EffectType, btl::EffectType_COUNT, btl::EffectType_BladeSupportArts))
	{
		DeleteEffect(EffectType, 5);
	}
}

void btl::Character::NotifyAngryStart()
{
	if (btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_Angry))
	{
		PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_Angry, nullptr, true);
	}

	NotifyTalkTrigger(btl::TalkTriggerType_Angry);
	CreateAngryEffect();
	UpdateAngryEffect();
}

void btl::Character::NotifyAngryEnd()
{
	DeleteEffect(btl::EffectType_Angry, 5);
}

void btl::Character::NotifyEnemyAngry()
{
	PlayCustomVoice(btl::CustomVoiceType_EnemyAngry);
}

void btl::Character::NotifyGetHateTarget(bool bInNew)
{
	if (IsControlCharacter() and btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_Hate))
	{
		PlaySystemSe(btl::SeType_CommonSystem, btl::CommonSystemSe_Hate, true, false);
	}

	if (not bInNew)
	{
		PlayCustomVoice(btl::CustomVoiceType_GetHateTarget);
	}
}

void btl::Character::NotifyLostHateTarget()
{
	PlayCustomVoice(btl::CustomVoiceType_LostHateTarget);
}

void btl::Character::NotifyHateElse()
{
	SetBladeSupportCondition(btl::BuffType_DrawAggro);
}

void btl::Character::NotifyChangeAttribute(GfObjHandle InObjHandle, GfAttribute InAttribute)
{
	if (mm::OneOf(InObjHandle, TargetObjHandle, AttackTargetObjHandle))
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
		{
			if (not Character->IsDead())
			{
				NotifyTalkTrigger(btl::TalkTriggerType_EnemyAttributeChanged, InAttribute);
			}
		}
	}
}

void btl::Character::NotifyMindEyeEnd(bool bInBlow)
{
	if (bInBlow and not CheckResistReaction(btl::ReactionType_Blow, nullptr, true))
	{
		float BlowStrengthHorz;
		float BlowStrengthVert;

		GetReactionBlowParam(btl::ReactionType_Blow, 1, BlowStrengthHorz, BlowStrengthVert);
		SetBlow(mm::Vec3(-TurnDirection.X, TurnDirection.Y, -TurnDirection.Z), BlowStrengthHorz, BlowStrengthVert);
		SetAction(btl::ActionType_Down, true, BTL_ACTION_PARAM_REACT(btl::ReactionType_Blow, 1));
		NotifyTalkTrigger(btl::TalkTriggerType_MindEyeEnd);
	}

	DeleteEffect(btl::EffectType_MindEye, 5);
}

void btl::Character::NotifyDead(const GfMsgObjNotifyDead& InMsg)
{
	if (IsControlCharacter())
	{
		if (btl::BattleGlobal::IsBattle())
		{
			if (InMsg.Type == GfDeadType_FallHit)
			{
				if (const GfMsgObjDamage* DamageMsg = InMsg.SrcMsg->TryAs<GfMsgObjDamage>())
				{
					if (DamageMsg->HpDamage >= Parameter->GetMaxHp())
					{
						btl::BattleGlobal::SetFallDead();
					}
				}
			}
			else if (InMsg.Type == GfDeadType_FallOut)
			{
				btl::BattleGlobal::SetFallDead();
			}
		}
		else
		{
			btl::DataManager::SetPartyGauge(0, true);
		}
	}

	AttackFlags.Set(btl::AttackFlag_NotifyDead);
}

void btl::Character::NotifyDirectDamage(const btl::NotifyDirectDamageData& InDirectDamageData)
{
	btl::NotifyDamageData DamageData;

	DamageData.SourceCharacter = InDirectDamageData.SourceCharacter;

	if (not IsForward())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->NotifyDirectDamage(InDirectDamageData);
		}

		return;
	}

	btl::DamageResult DamageResult;

	DamageResult.Flags.Set(btl::DamageResultFlag_Spike, InDirectDamageData.bSpike);
	DamageResult.Flags.Set(btl::DamageResultFlag_IgnoreNoDamageTime, InDirectDamageData.bIgnoreNoDamage);
	DamageResult.Flags.Set(btl::DamageResultFlag_IgnoreArmor, InDirectDamageData.bIgnoreArmor);

	bool bEnhance = true;
	bool bChainAttackDamageRate = true;
	bool bKillCustomVoice = false;

	switch (InDirectDamageData.Type)
	{
		case btl::DirectDamageType_ElementalCombo1:
		case btl::DirectDamageType_ElementalCombo2:
		case btl::DirectDamageType_ElementalCombo3:
		{
			bChainAttackDamageRate = false;
			bKillCustomVoice = true;
			DamageResult.DirectType = InDirectDamageData.Type - btl::DirectDamageType_ElementalCombo1 + 1;

			break;
		}
		case btl::DirectDamageType_ElementalComboInterval1:
		case btl::DirectDamageType_ElementalComboInterval2:
		case btl::DirectDamageType_ElementalComboInterval3:
		{
			bChainAttackDamageRate = false;
			DamageResult.DirectType = InDirectDamageData.Type - btl::DirectDamageType_ElementalComboInterval1 + 1;
			DamageResult.Flags.Set(btl::DamageResultFlag_Dot);

			break;
		}
		case btl::DirectDamageType_Revive:
		{
			DamageResult.Flags.Set(btl::DamageResultFlag_Revive);

			SetNoDamageTime(5.0f);

			break;
		}
		case btl::DirectDamageType_BattleEndHeal:
		{
			bEnhance = false;
			DamageResult.Flags.Set(btl::DamageResultFlag_Revive);

			break;
		}
		case btl::DirectDamageType_HealPotion:
		{
			DamageData.bHate = false;
			DamageResult.Flags.Set(btl::DamageResultFlag_HealPotion);

			break;
		}
		case btl::DirectDamageType_Spike:
		{
			bEnhance = false;
			DamageResult.Flags.Set(btl::DamageResultFlag_Spike);

			break;
		}
		case btl::DirectDamageType_DotAoe:
		{
			if (not InDirectDamageData.bHeal)
			{
				DamageResult.Flags.Set(btl::DamageResultFlag_Dot);
			}

			break;
		}
		case btl::DirectDamageType_Doom:
		{
			DamageResult.Flags.Set(btl::DamageResultFlag_Execution);

			break;
		}
		case btl::DirectDamageType_ButtonChallengeGreat:
		case btl::DirectDamageType_ButtonChallengeExcellent:
		case btl::DirectDamageType_ButtonChallengeGood:
		case btl::DirectDamageType_ButtonChallengeAuto:
		{
			bEnhance = false;
			bKillCustomVoice = true;

			DamageData.bNoClearLastDamageCharacter = true;

			if (InDirectDamageData.Type == btl::DirectDamageType_ButtonChallengeExcellent)
			{
				DamageResult.DirectType = 2;
			}
			else
			{
				DamageResult.DirectType = 1;
			}

			break;
		}
		case btl::DirectDamageType_Fall:
		{
			bEnhance = false;

			break;
		}
	}

	float Damage = InDirectDamageData.Damage;

	if (InDirectDamageData.bHeal)
	{
		DamageResult.Flags.Set(btl::DamageResultFlag_Heal);

		if (bEnhance)
		{
			float HealRate = 1.0f;

			HealRate += GetHealTargetEnhanceRate(InDirectDamageData.Type == btl::DirectDamageType_HealPotion);

			if (InDirectDamageData.SourceCharacter)
			{
				HealRate += InDirectDamageData.SourceCharacter->GetHealerEnhanceRate(false);
			}

			Damage *= HealRate;
		}

		if (IsPlayer())
		{
			Damage *= btl::BattleGlobal::GetDifficultyPlayerHpRecoveryRate();
		}
	}
	else
	{
		float ReduceRate = 0.0f;

		if (InDirectDamageData.bSpike)
		{
			ReduceRate += SatisfyEnhanceCondition(btl::EnhanceType_SpikeDamageDown);
		}

		if (bEnhance)
		{
			switch (InDirectDamageData.Type)
			{
				case btl::DirectDamageType_ElementalCombo1:
				case btl::DirectDamageType_ElementalCombo2:
				case btl::DirectDamageType_ElementalCombo3:
				case btl::DirectDamageType_ElementalComboInterval1:
				case btl::DirectDamageType_ElementalComboInterval2:
				case btl::DirectDamageType_ElementalComboInterval3:
					ReduceRate += GetFriendEnhanceRate(btl::EnhanceType_ElementalComboDamageDown);
					break;
			}

			if (bChainAttackDamageRate and not IsPlayer())
			{
				Damage *= btl::ChainAttackManager::GetDamageRate();
			}
		}

		if (ReduceRate > 0.0f)
		{
			Damage -= mm::Math::Trunc(Damage * ReduceRate);
		}
	}

	DamageResult.Damage = mm::Math::Clamp(mm::Math::Trunc(Damage), 1, btl::DAMAGE_MAX);

	NotifyDamage(DamageData, DamageResult, nullptr);

	if (InDirectDamageData.bHeal and InDirectDamageData.Type == btl::DirectDamageType_Hp and InDirectDamageData.SourceCharacter)
	{
		GfObjHandle SourceObjHandle = InDirectDamageData.SourceCharacter->GetObjHandle();

		if (btl::BladeArtsManager::IsRegister(SourceObjHandle) or btl::SpAttackManager::IsRegister(SourceObjHandle))
		{
			AchieveCondition(btl::AchievementType_Recover, DamageResult.Damage);
		}
	}

	if (InDirectDamageData.Type == btl::DirectDamageType_AwakeningHeal)
	{
		Flags.Clear(btl::CharacterFlag_AwakeningImmortal);
		Flags.Set(btl::CharacterFlag_AwakeningHeal);
	}

	if (bKillCustomVoice and DamageResult.bKill and InDirectDamageData.SourceCharacter)
	{
		if (btl::Character* BladeCharacter = InDirectDamageData.SourceCharacter->GetBackwardCharacter())
		{
			BladeCharacter->PlayCustomVoice(btl::CustomVoiceType_BladeArtsKill);
		}
	}
}

static mm::Vec3 GetNextUIPosition(const mm::Vec3& InHitPosition, uint32 InUIIndex)
{
	mm::Vec3 UIPosition = InHitPosition;

	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		mm::Vec3 ViewUp = mm::Mat44::GetUp(CameraManager->GetLayer(0).GetInvViewMatrix());
		mm::Vec2 ScreenBelow;
		mm::Vec2 ScreenAbove;

		if (GfUtil::GetScreenPosition(ScreenBelow, InHitPosition) and GfUtil::GetScreenPosition(ScreenAbove, InHitPosition + ViewUp))
		{
			UIPosition += ViewUp * ((InUIIndex * 25.0f) / (ScreenAbove.Y - ScreenBelow.Y));
		}
	}

	return UIPosition;
}

void btl::Character::NotifyDamage(const btl::NotifyDamageData& InDamageData, btl::DamageResult& InOutResult, const mm::Vec3* InPosition)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return;
	}

	if (not btl::BattleChallengeManager::IsEnableOperate())
	{
		return;
	}

	DecideDamage(InOutResult);

	bool bWasDead = IsDead();
	bool bWasBattle = IsBattle();
	btl::Character* SourceCharacter = InDamageData.SourceCharacter;
	const btl::ArtsData* ArtsData = InDamageData.ArtsData;
	mm::Vec3 HitPosition;

	if (SourceCharacter == this or InOutResult.DirectType)
	{
		HitPosition = GetCenterNodePosition();
	}
	else
	{
		mm::Vec3 StartPosition = mm::Vec3::Zero;
		bool bHitSegment = false;
		bool bStartPosition = false;

		if (InPosition or SourceCharacter)
		{
			if (InPosition)
			{
				StartPosition = *InPosition;
			}
			else
			{
				StartPosition = SourceCharacter->GetCenterPosition();
				StartPosition.Y = mm::Math::Clamp(StartPosition.Y, Position.Y, Position.Y + Parameter->GetCapsuleHeight());
			}

			bStartPosition = true;

			if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
			{
				mm::Vec3 EndPosition = Position;

				EndPosition.Y = mm::Math::Lerp(StartPosition.Y, Position.Y, 0.25f);

				if (btl::Utility::CheckHitSegment(ColliderComponent, StartPosition, EndPosition, &HitPosition))
				{
					float Distance = mm::Vec3::Distance(EndPosition, HitPosition) + 0.15f;
					mm::Vec3 Direction = btl::Utility::Normalized(HitPosition - EndPosition);

					HitPosition = EndPosition + Direction * Distance;
					HitPosition.Y = mm::Math::Min(HitPosition.Y, Position.Y + (Parameter->GetCapsuleHeight() * 0.9f));
					bHitSegment = true;
				}
			}
		}

		if (not bHitSegment)
		{
			if (not btl::Utility::GetNodePosition(ObjHandle, CenterBoneName, HitPosition))
			{
				HitPosition = GetCenterPosition();
				HitPosition.Y = (HitPosition.Y + StartPosition.Y) * 0.5f;
			}

			if (bStartPosition)
			{
				mm::Vec3 Direction;

				if (btl::Utility::CalcDirectionXZ(HitPosition, StartPosition, Direction))
				{
					float Distance = mm::Math::Min(mm::Vec3::DistanceXZ(HitPosition, StartPosition) * 0.65f, Parameter->GetRadius() * 0.7f);

					HitPosition.X += Direction.X * Distance;
					HitPosition.Z += Direction.Z * Distance;
				}
			}
		}
	}

	if (InDamageData.HitPositionRandomness > 0.0f)
	{
		mm::Mat44 InvViewMatrix = fw::CameraManager::Get().GetLayer(0).GetInvViewMatrix();
		mm::Vec3 CameraSide = mm::Mat44::GetSide(InvViewMatrix);
		mm::Vec3 CameraUp = mm::Mat44::GetUp(InvViewMatrix);
		mm::Vec3 PositionStart = HitPosition;
		mm::Vec3 PositionEnd = HitPosition + CameraSide + CameraUp;
		mm::Vec2 ScreenPositionStart;
		mm::Vec2 ScreenPositionEnd;

		if (GfUtil::GetScreenPosition(ScreenPositionStart, PositionStart) and GfUtil::GetScreenPosition(ScreenPositionEnd, PositionEnd))
		{
			mm::Vec2 ScreenDirection = ScreenPositionEnd - ScreenPositionStart;
			float RandomMin = InDamageData.HitPositionRandomness * 0.5f;
			float RandomMax = mm::Math::Min(InDamageData.HitPositionRandomness * 1.5f, 1.0f);
			float RandomSide = mm::ThreadRand::Float(RandomMin, RandomMax);
			float RandomUp = mm::ThreadRand::Float(RandomMin, RandomMax);
			bool bRandomFlipSide = mm::ThreadRand::Bool();
			bool bRandomFlipUp = mm::ThreadRand::Bool();
			float UpDistance = 0.0f;
			float SideDistance = 0.0f;

			if (not mm::Math::IsNearlyZero(ScreenDirection.X))
			{
				if (bRandomFlipSide)
				{
					RandomSide = -RandomSide;
				}

				SideDistance = (70.0f / ScreenDirection.X) * RandomSide;
			}

			if (not mm::Math::IsNearlyZero(ScreenDirection.Y))
			{
				if (bRandomFlipUp)
				{
					RandomUp = -RandomUp;
				}

				UpDistance = (50.0f / ScreenDirection.Y) * RandomUp;
			}

			HitPosition += (CameraSide * SideDistance) + (CameraUp * UpDistance);
		}
	}

	uint32 UIIndex = 0;

	if (InOutResult.Flags.Test(btl::DamageResultFlag_Miss))
	{
		GfMenuObjDamageOpenParams OpenParams;

		if (InOutResult.Flags.Test(btl::DamageResultFlag_PerfectAvoid))
		{
			OpenParams.Type = GfMenuObjDamageType_Evade;
		}
		else
		{
			OpenParams.Type = GfMenuObjDamageType_Miss;
		}

		OpenParams.Value = 0;
		OpenParams.Position = HitPosition;
		OpenParams.AttackerType = btl::Utility::GetDamageAttackerType(ObjHandle, SourceCharacter ? SourceCharacter->ObjHandle : GfObjHandle(), false);

		GfMenuObjDamage::Open(OpenParams);

		if (SourceCharacter and InDamageData.ArtsData)
		{
			SatisfyEnhanceCondition(btl::EnhanceType_CounterPhysical, 0, 0.0f, SourceCharacter);
		}

		SatisfyEnhanceCondition(btl::EnhanceType_EvadeDamageUp);
		SatisfyEnhanceCondition(btl::EnhanceType_EvadeAreaDamage);
		SatisfyEnhanceCondition(btl::EnhanceType_EvadeHealChance);
		SatisfyEnhanceCondition(btl::EnhanceType_EvadeArtsRecastUp);

		if (InOutResult.Flags.Test(btl::DamageResultFlag_Avoid))
		{
			FluctuateKizuna(btl::KizunaFluctuateType_Avoid, 1.0f);
			AchieveCondition(btl::AchievementType_Avoid);

			if (AvoidCount != UINT8_MAX)
			{
				AvoidCount++;

				bool bBuddyTalk = false;

				if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
				{
					if (BuddyCharacter->CanPlayCustomVoice(btl::CustomVoiceType_Avoid))
					{
						if (BuddyCharacter->GetCustomVoiceParam(btl::CustomVoiceType_Avoid) <= AvoidCount)
						{
							bBuddyTalk = BuddyCharacter->PlayCustomVoice(btl::CustomVoiceType_Avoid);
						}
					}
				}

				if (not bBuddyTalk and IsPlayer() and AvoidCount >= btl::BalanceAccess::GetAvoidPartyTalkCount())
				{
					mm::InlineVector<btl::CharacterHandle, btl::CHARACTER_MAX> FriendHandles;

					if (btl::CharacterManager::GetCharacterList(
						FriendHandles,
						ObjHandle,
						btl::CharacterListMode_Friend,
						btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead) > 0)
					{
						btl::TalkManager::NotifyTrigger(FriendHandles.Rand(), btl::TalkTriggerType_Avoid, Handle.Index);
					}
				}
			}
		}

		if (not IsBattle())
		{
			GfMsgObjDamage DamageMsg;

			DamageMsg.Type = GfDamageType_Battle;
			DamageMsg.Position = &HitPosition;

			if (SourceCharacter)
			{
				DamageMsg.SrcObjHandle = SourceCharacter->ObjHandle;
			}

			DamageMsg.bArt = ArtsData and ArtsData->IsArt();
			DamageMsg.bEnterBattle = true;

			GfObj* SourceObj = SourceCharacter ? SourceCharacter->GetObj() : GetObj();

			GetObj()->ReceiveMessage(SourceObj, DamageMsg);
		}
	}
	else
	{
		uint32 Damage = InOutResult.Damage;
		uint32 DamageWithArmor = InOutResult.Damage + InOutResult.ArmorDamage;
		uint32 DamageWithOverkill = InOutResult.Damage + InOutResult.OverkillDamage;
		uint32 DamageRaw = InOutResult.Damage + InOutResult.ArmorDamage + InOutResult.OverkillDamage;
		bool bDamageArt = false;
		bool bAllDamageSoakByArmor = InOutResult.ArmorDamage != 0 and InOutResult.Damage == 0;

		if (not bAllDamageSoakByArmor)
		{
			if (ArtsData)
			{
				if (ArtsData->GetTimingDamageRate(InDamageData.ArtsTimingIndex))
				{
					switch (ArtsData->GetArtsType())
					{
						case GfArtsType_Physical:
						case GfArtsType_Ether:
						case GfArtsType_Heal:
							bDamageArt = true;
							break;
					}
				}
			}
			else
			{
				bDamageArt = true;
			}
		}

		if (InDamageData.DebuffType != btl::BuffType_None and (not bDamageArt or Damage != 0))
		{
			if (InDamageData.bDebuffResist)
			{
				mm::Vec3 UIPosition = GetNextUIPosition(HitPosition, ++UIIndex);

				btl::UIManager::DispBuffUI(UIPosition, InDamageData.DebuffType, true);
			}
			else
			{
				float Value = 1.0f;
				btl::CharacterHandle SourceCharacterHandle;

				if (mm::OneOf(InDamageData.DebuffType, btl::BuffType_Taunt, btl::BuffType_Doom))
				{
					btl::Character* ForwardCharacter = SourceCharacter ? SourceCharacter->GetForwardCharacter() : nullptr;

					if (ForwardCharacter)
					{
						SourceCharacterHandle = ForwardCharacter->GetHandle();
					}
					else
					{
						Value = -1.0f;
					}
				}

				if (Value > 0.0f)
				{
					mm::Vec3 UIPosition = GetNextUIPosition(HitPosition, ++UIIndex);

					SetBuff(InDamageData.DebuffType, SourceCharacterHandle, &UIPosition, Value, InDamageData.DebuffDurationRate);
				}
			}
		}

		btl::ReactionType HitReactionType = btl::ReactionType_None;
		uint32 HitReactionLevel = 0;

		if (InDamageData.FightComboType != btl::FightComboType_None and Damage != 0)
		{
			btl::CharacterHandle AttackerHandler;

			if (SourceCharacter)
			{
				AttackerHandler = SourceCharacter->Handle;
			}

			mm::Vec3 UIPosition = GetNextUIPosition(HitPosition, ++UIIndex);

			SetFightCombo(InDamageData.FightComboType, AttackerHandler, false, InDamageData.ReactionResistType, &UIPosition, InDamageData.AttackHandle);

			if (InDamageData.ReactionResistType == btl::ReactionResistType_None)
			{
				btl::ReactionType FightComboReactionType = (btl::ReactionType)BTL_FightCombo_Reaction(InDamageData.FightComboType);
				uint32 FightComboReactionLevel = BTL_FightCombo_ReactionLv(InDamageData.FightComboType);

				if (FightComboReactionType != btl::ReactionType_None
					and FightComboReactionLevel != 0
					and IsPriorityReaction(FightComboReactionType, ActionReactionType))
				{
					HitReactionType = FightComboReactionType;
					HitReactionLevel = FightComboReactionLevel;
				}
			}
		}

		if (InDamageData.ArtsSlot and ArtsData)
		{
			btl::ReactionType ArtsReactionType = btl::ReactionType_None;
			uint32 ArtsReactionLevel = 0;
			btl::ArtsTimingEffectType TimingEffectType = ArtsData->GetTimingEffect(InDamageData.ArtsTimingIndex);

			if (mm::Math::IsWithin(TimingEffectType, btl::ArtsTimingEffectType_KnockbackLvl1, btl::ArtsTimingEffectType_KnockbackLvl5))
			{
				ArtsReactionType = btl::ReactionType_Knockback;
				ArtsReactionLevel = TimingEffectType - btl::ArtsTimingEffectType_KnockbackLvl1 + 1;
			}
			else if (mm::Math::IsWithin(TimingEffectType, btl::ArtsTimingEffectType_BlowLvl1, btl::ArtsTimingEffectType_BlowLvl5))
			{
				ArtsReactionType = btl::ReactionType_Blow;
				ArtsReactionLevel = TimingEffectType - btl::ArtsTimingEffectType_BlowLvl1 + 1;
			}

			if (ArtsReactionType != btl::ReactionType_None and IsPriorityReaction(ArtsReactionType, HitReactionType != btl::ReactionType_None ? HitReactionType : ActionReactionType))
			{
				btl::ReactionResistType ResistType = btl::ReactionResistType_None;

				if (not bWasBattle)
				{
					ResistType = CheckResistReaction(ArtsReactionType, SourceCharacter, true);
				}

				if (ResistType != btl::ReactionResistType_None)
				{
					mm::Vec3 UIPosition = GetNextUIPosition(HitPosition, ++UIIndex);

					DispReactionUI(ArtsReactionType, ResistType, &UIPosition);
				}
				else
				{
					HitReactionType = ArtsReactionType;
					HitReactionLevel = ArtsReactionLevel;
				}
			}
		}

		if (InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
		{
			if (not InOutResult.Flags.Test(btl::DamageResultFlag_HealPotion)
				and NoHealThankRemaining == 0.0f
				and Parameter->GetHpRate() <= 0.3f
				and SourceCharacter
				and SourceCharacter != this)
			{
				NotifyTalkTrigger(btl::TalkTriggerType_PraiseHeal);

				NoHealThankRemaining = 10.0f;
			}

			uint32 PrevHp = Parameter->GetHp();

			GfMsgObjHealHp HealHpMsg;

			HealHpMsg.Type = GfHealType_Rate;
			HealHpMsg.HpHeal = Damage;
			HealHpMsg.Position = &HitPosition;
			HealHpMsg.bRevive = InOutResult.Flags.Test(btl::DamageResultFlag_Revive);
			HealHpMsg.bCritical = InOutResult.Flags.Test(btl::DamageResultFlag_Critical);

			if (SourceCharacter)
			{
				HealHpMsg.SrcObjHandle = SourceCharacter->ObjHandle;
			}

			GfObj* SourceObj = SourceCharacter ? SourceCharacter->GetObj() : GetObj();

			GetObj()->ReceiveMessage(SourceObj, HealHpMsg);

			DamageRaw = Parameter->GetHp() - PrevHp;
		}
		else
		{
			if (SourceCharacter)
			{
				DamageCharacterHandle = SourceCharacter->Handle;
			}
			else if (not InDamageData.bNoClearLastDamageCharacter)
			{
				DamageCharacterHandle = btl::CharacterHandle();
			}

			GfMsgObjDamage DamageMsg;

			DamageMsg.Type = GfDamageType_Battle;
			DamageMsg.HpDamage = Damage;
			DamageMsg.DisplayDamage = DamageWithOverkill;
			DamageMsg.Attribute = InOutResult.Attribute;
			DamageMsg.bDispUI = bDamageArt;
			DamageMsg.Position = &HitPosition;

			if (SourceCharacter)
			{
				DamageMsg.SrcObjHandle = SourceCharacter->ObjHandle;
			}

			DamageMsg.ReactionType = HitReactionType;
			DamageMsg.ReactionLevel = HitReactionLevel;
			DamageMsg.DirectType = InOutResult.DirectType;
			DamageMsg.bArt = ArtsData and ArtsData->IsArt();
			DamageMsg.bEnterBattle = true;
			DamageMsg.bNoDamage = InOutResult.Flags.Test(btl::DamageResultFlag_NoDamage);

			if (btl::ChainAttackManager::IsProc(true) and ObjHandle == btl::ChainAttackManager::GetTargetObjHandle())
			{
				DamageMsg.bChainAttackTarget = true;
			}

			if (not InOutResult.Flags.Test(btl::DamageResultFlag_Execution))
			{
				DamageMsg.bCritical = InOutResult.Flags.Test(btl::DamageResultFlag_Critical);
				DamageMsg.bGuard = InOutResult.Flags.Test(btl::DamageResultFlag_Guard);
				DamageMsg.bEnhance = InOutResult.Flags.Test(btl::DamageResultFlag_Enhance);
				DamageMsg.bSpike = InOutResult.Flags.Test(btl::DamageResultFlag_Spike);
				DamageMsg.bDot = InOutResult.Flags.Test(btl::DamageResultFlag_Dot);
			}

			if (InOutResult.Flags.Test(btl::DamageResultFlag_IgnoreNoDamageTime))
			{
				UpdateInvincible(true);
			}
			else
			{
				UpdateInvincible(false);
			}

			GfObj* SourceObj = SourceCharacter ? SourceCharacter->GetObj() : GetObj();

			GetObj()->ReceiveMessage(SourceObj, DamageMsg);

			if (InOutResult.Flags.Test(btl::DamageResultFlag_IgnoreNoDamageTime))
			{
				UpdateInvincible(false);
			}

			if (not IsBattle())
			{
				GfObjUtil::SetInvincible(ObjHandle, Flags.Test(btl::CharacterFlag_Invincible), false);
			}

			if (InDamageData.AttackHandle)
			{
				GfObjHandle DamageTargetObjHandle;

				if (ArtsData and ArtsData->GetRangeType() != btl::ArtsRangeType_None and not ArtsData->GetBulletId())
				{
					DamageTargetObjHandle = ObjHandle;
				}

				btl::BattleGlobal::AddAttackDamage(InDamageData.AttackHandle, DamageTargetObjHandle, DamageRaw, false);
			}

			if (not IsPlayer())
			{
				if (btl::ChainAttackManager::IsProc(true))
				{
					btl::ChainAttackManager::AddTotalDamage(DamageWithArmor);

					if (ObjHandle == btl::ChainAttackManager::GetTargetObjHandle() and IsDead(false, true))
					{
						btl::ChainAttackManager::AddOverkillDamage(DamageWithOverkill);

						SetKillerCharacter(DamageCharacterHandle, ArtsData, InOutResult.Attribute);
					}
				}

				if (btl::BattleGlobal::IsOCG() and SourceCharacter and SourceCharacter->IsPlayer())
				{
					btl::BattleGlobal::AddOCGCount(ArtsData);
					btl::BattleGlobal::AddOCGDamage(SourceCharacter->GetGroupIndex(), DamageWithArmor);
				}
			}

			if (DamageWithOverkill != 0)
			{
				SetBladeSupportCondition(btl::BuffType_AbsorbDamage);
				NotifyTalkTrigger(btl::TalkTriggerType_SufferDamage, DamageWithOverkill);
			}
		}

		bool bPlayEffects = false;

		if (InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
		{
			if (not btl::SpAttackManager::IsRegister(ObjHandle)
				and not (btl::BladeArtsManager::IsRegister(ObjHandle) and btl::BattleGlobal::IsElementalComboDirector()))
			{
				if (not AttackFlags.Test(btl::AttackFlag_HealEffect))
				{
					if (GfComEffectCaster* EffectCasterComponent = GetObj()->GetEffectCasterComponent())
					{
						GfComEffectCasterEffectParams EffectParams;

						EffectParams.Name = "cmn_000_007";
						EffectParams.Scale = Parameter->GetScale();

						EffectCasterComponent->StartEffect(EffectParams, CenterBoneName);

						AttackFlags.Set(btl::AttackFlag_HealEffect);
					}
				}

				bPlayEffects = true;
			}
		}
		else if ((bAllDamageSoakByArmor or bDamageArt)
			and not InOutResult.Flags.Test(btl::DamageResultFlag_Party)
			and SourceCharacter
			and SourceCharacter != this
			and not InOutResult.Flags.Test(btl::DamageResultFlag_Dot))
		{
			if (ArtsData)
			{
				if (mm::OneOf(ArtsData->GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
				{
					SetOneShotRimBloom(InOutResult.Attribute);
				}

				if (InDamageData.bHitEffect or bAllDamageSoakByArmor)
				{
					if (GfComEffectCaster* EffectCasterComponent = SourceCharacter->GetEffectCasterComponent())
					{
						GfMsgFxHit HitMsg;

						HitMsg.Position = HitPosition;
						HitMsg.DamageIndex = ArtsData->GetTimingDamageIndex(InDamageData.ArtsTimingIndex);
						HitMsg.EffectId = ArtsData->GetHitEffectId();
						HitMsg.EffectType = InOutResult.HitEffectType;
						HitMsg.Attribute = InOutResult.Attribute;
						HitMsg.bArt = not InDamageData.bNormalAttack;
						HitMsg.bAbsorb = bAllDamageSoakByArmor or InOutResult.Flags.Test(btl::DamageResultFlag_Absorb);

						EffectCasterComponent->ReceiveMessage(GetObj(), HitMsg);
					}

					bPlayEffects = true;
				}
			}
		}

		if (bDamageArt)
		{
			bPlayEffects = true;
		}

		if (bPlayEffects)
		{
			bool bBladeGuard = false;

			if (InOutResult.Flags.Test(btl::DamageResultFlag_Guard))
			{
				if (IsPlayer() or IsDriver())
				{
					bBladeGuard = true;

					DeleteEffect(btl::EffectType_BladeGuard);

					EffectHandles[btl::EffectType_BladeGuard] = fw::EffectManager::Get().Create("cmn_000_008");

					UpdateBladeGuardEffect(&HitPosition);
				}

				AchieveCondition(btl::AchievementType_Guard);
			}

			if (bAllDamageSoakByArmor or InOutResult.Flags.Test(btl::DamageResultFlag_Absorb))
			{
				if (btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_Absorb))
				{
					PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_Absorb, nullptr, true);
				}
			}
			else if (DamageRaw == 0)
			{
				if (btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_NoDamage))
				{
					PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_NoDamage, nullptr, true);
				}
			}
			else if (InOutResult.Flags.Test(btl::DamageResultFlag_Guard))
			{
				if (btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_Guard))
				{
					PlaySe(btl::SeType_CommonSystem, bBladeGuard ? btl::CommonSystemSe_BladeGuard : btl::CommonSystemSe_Guard, &HitPosition, true);
				}
			}
			else if (btl::BattleGlobal::IsPlayAttackSe(InDamageData.AttackHandle))
			{
				if (not InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
				{
					if (ArtsData)
					{
						if (ArtsData->GetBulletId())
						{
							btl::SeType BulletSeType = btl::SeType_None;
							uint32 BulletSeIndex = 0;

							if (uint32 BulletEffectId = ArtsData->GetBulletEffectId())
							{
								uint32 BulletSePack = BTL_BulletEffect_ImpSePack(BulletEffectId);

								BulletSeType = GetSeType(BulletSePack, InOutResult.Attribute);
								BulletSeIndex = BTL_BulletEffect_ImpSeSlot(BulletEffectId);
							}

							if (BulletSeType != btl::SeType_None and BulletSeIndex != 0)
							{
								NextSeAttribute = InOutResult.Attribute;

								PlaySe(BulletSeType, BulletSeIndex, &HitPosition, true);
							}
							else
							{
								PlayHitBulletSe(InOutResult.Attribute, &HitPosition);
							}
						}
						else
						{
							if (ArtsData->GetType() == btl::ArtsDataType_Enemy)
							{
								PlaySe(btl::SeType_CommonSystem, ArtsData->GetEnemySeIndex(), &HitPosition, true);
							}
							else
							{
								PlayHitSe(InOutResult.HitEffectType, not InDamageData.bNormalAttack, &HitPosition);
							}

							if (ArtsData->IsAttributeSe())
							{
								PlayHitAttributeSe(InOutResult.Attribute, &HitPosition);
							}
						}
					}
					else
					{
						PlayHitSe(InOutResult.HitEffectType, not InDamageData.bNormalAttack, &HitPosition);
					}
				}

				btl::BattleGlobal::EndAttackSe(InDamageData.AttackHandle);
			}

			if (IsDead())
			{
				SetKillerCharacter(DamageCharacterHandle, ArtsData, InOutResult.Attribute);
				DeadProc();

				if (not bWasDead and Parameter->GetHp() == 0)
				{
					InOutResult.bKill = true;

					if (SourceCharacter and SourceCharacter->IsPlayer() != IsPlayer())
					{
						SourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_KillHeal, SourceCharacter->Parameter->GetMaxHp());

						float HealRate = SourceCharacter->GetFriendEnhanceRate(btl::EnhanceType_KillHealParty);

						if (HealRate > 0.0f)
						{
							SourceCharacter->HealFriendHpRate(mm::Math::FNext(HealRate), btl::DirectDamageType_Hp, SourceCharacter);
						}
					}
				}
			}
			else
			{
				if (bWasBattle and HitReactionType != btl::ReactionType_None)
				{
					bool bCanPrevent = mm::OneOf(HitReactionType, btl::ReactionType_Blow, btl::ReactionType_Knockback);

					SetReaction(HitReactionType, HitReactionLevel, SourceCharacter, bCanPrevent, nullptr, nullptr, true);
				}

				if (SourceCharacter
					and InDamageData.AttackPosition == btl::AttackPosition_Back
					and IsPlayer() != SourceCharacter->IsPlayer())
				{
					if (btl::Character* BackAttackerCharacter = SourceCharacter->GetForwardCharacter())
					{
						BackAttackerCharacterHandle = BackAttackerCharacter->Handle;
						BackAttackerRemaining = 30.0f;
					}
				}

				if (InOutResult.Flags.Test(btl::DamageResultFlag_Critical))
				{
					if (CriticalRateBoost != UINT8_MAX)
					{
						CriticalRateBoost++;
					}

					if (GuardRateBoost != UINT8_MAX)
					{
						GuardRateBoost++;
					}
				}

				if (InOutResult.Flags.Test(btl::DamageResultFlag_Guard))
				{
					FluctuateKizuna(btl::KizunaFluctuateType_Guard, 1.0f);
				}

				if (InOutResult.Flags.Test(btl::DamageResultFlag_WeakAttribute))
				{
					FluctuateKizuna(btl::KizunaFluctuateType_SufferWeakAttribute, InDamageData.HitWeightRate);
				}

				if (InOutResult.Flags.Test(btl::DamageResultFlag_Critical))
				{
					FluctuateKizuna(btl::KizunaFluctuateType_SufferCritical, 1.0f);
				}

				if (InDamageData.FightComboType != btl::FightComboType_None and InDamageData.ReactionResistType == btl::ReactionResistType_None)
				{
					FluctuateKizuna(btl::KizunaFluctuateType_SufferFightCombo, 1.0f);
				}

				if (IsBuff(btl::BuffType_GuardRecovery))
				{
					uint32 GuardArtsSlotIndex = mm::Math::Trunc(Parameter->GetBuffEffect(btl::BuffType_GuardRecovery));
					btl::ArtsPaletteData& ArtsPalette = Parameter->GetArtsPalette();

					for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
					{
						if (i == GuardArtsSlotIndex)
						{
							continue;
						}

						btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

						if (not ArtsSlot.IsValid())
						{
							break;
						}

						if (mm::OneOf(ArtsSlot.GetArtsDataType(), btl::ArtsDataType_Driver, btl::ArtsDataType_Enemy))
						{
							ArtsSlot.AddRecast(InDamageData.HitWeightRate, false);
						}
					}
				}
			}
		}

		if (InDamageData.bHate and SourceCharacter and SourceCharacter->IsPlayer())
		{
			float HateEnhanceRate = 1.0f + SourceCharacter->GetHateEnhanceRate(ArtsData);
			float HateRate = 1.0f;

			if (not InOutResult.Flags.Test(btl::DamageResultFlag_Heal)
				and InDamageData.AttackPosition == btl::AttackPosition_Back
				and SourceCharacter->IsBuff(btl::BuffType_BackAttackUp))
			{
				HateRate = 0.5f;
			}

			if (InDamageData.CriticalChainCount > 1 and not btl::BattleGlobal::IsDifficultyEasy())
			{
				HateRate *= mm::Math::Min(((InDamageData.CriticalChainCount - 1) * 0.025f) + 1.0f, 1.212f);
			}

			HateRate *= SourceCharacter->Parameter->GetMindEyeHateRate();

			if (IsPlayer())
			{
				if (DamageRaw > 0 and InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
				{
					FluctuateHate(btl::HateFluctuateType_PlayerHeal, SourceCharacter, HateEnhanceRate, DamageRaw);
				}
			}
			else
			{
				if (bDamageArt
					and DamageRaw > 0
					and not InOutResult.Flags.Test(btl::DamageResultFlag_Heal)
					and not InOutResult.Flags.Test(btl::DamageResultFlag_Dot))
				{
					FluctuateHate(btl::HateFluctuateType_Damage, SourceCharacter, HateRate * HateEnhanceRate, DamageRaw);
				}
			}

			if (ArtsData)
			{
				int32 Hate = 0;

				if (uint32 SourceClassId = SourceCharacter->GetParameter()->GetClassId())
				{
					if (ArtsData->IsArt())
					{
						Hate += BTL_Class_ArtsHate(SourceClassId);
					}
					else
					{
						Hate += BTL_Class_AutoHate(SourceClassId);
					}
				}

				GfDataObjAcc SourceDataAcc(SourceCharacter->GetObjHandle());

				if (ArtsData->IsArt())
				{
					Hate += SourceDataAcc.GetArtsHate();
				}
				else
				{
					Hate += SourceDataAcc.GetAutoHate();
				}

				Hate += ArtsData->GetHate();

				if (Hate != 0)
				{
					HateRate *= HateEnhanceRate * (Hate / 100.0f) * InDamageData.HitWeightRate;

					if (HateRate > 0.0f)
					{
						FluctuateHate(IsPlayer() ? btl::HateFluctuateType_PlayerArts : btl::HateFluctuateType_Arts, SourceCharacter, HateRate, SourceCharacter->GetLevel());
					}
				}
			}
		}

		if (bDamageArt and not InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
		{
			if (SourceCharacter and ArtsData and IsPlayer() != SourceCharacter->IsPlayer())
			{
				SatisfyEnhanceCondition(btl::EnhanceType_EtherCounter, 0, 0.0f, SourceCharacter);
				SatisfyEnhanceCondition(btl::EnhanceType_PartyHitAffinityUp);

				AvoidCount = 0;
			}

			if (DamageWithOverkill != 0)
			{
				AttackFlags.Set(btl::AttackFlag_EnterBattleDamage);
				AttackFlags.Set(btl::AttackFlag_EnterBattleNow);

				if (not HasActionCommand(btl::ActionCommandType_SufferDamage))
				{
					if (btl::ActionCommand* ActionCommand = GetFreeActionCommand())
					{
						InitializeSufferDamageCommand(*ActionCommand);
					}
				}
			}

			if (Damage != 0 and IsPlayer() and ObjId == GfDriverId_Rex)
			{
				GfDataObjAcc DataAcc(ObjHandle);

				if (DataAcc.GetActiveBladeSlot() == btl::BattleGlobal::GetHomuraSlot()
					and btl::Utility::IsSatisfyCondition(btl::ConditionType_Hikari)
					and mm::Math::FDiv(Damage, Parameter->GetMaxHp()) >= 0.25f
					and mm::ThreadRand::Float() <= 0.3f
					and mm::OneOf(ActionReactionType, btl::ReactionType_Blow, btl::ReactionType_Down, btl::ReactionType_Rising, btl::ReactionType_Smash)
					and Action == btl::ActionType_Down
					and ActionState < 150)
				{
					StartBladeTimer(btl::BladeTimerMode_ForceHikariEnter);
				}
			}
		}
	}

	if (not InOutResult.Flags.Test(btl::DamageResultFlag_Miss) and not InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
	{
		if (SourceCharacter and ArtsData and IsPlayer() != SourceCharacter->IsPlayer())
		{
			SatisfyEnhanceCondition(btl::EnhanceType_ReceiveHitHealChance);

			if (IsAwakening())
			{
				SatisfyEnhanceCondition(btl::EnhanceType_AwakeningDriver, 0, 0.0f, SourceCharacter);
			}
		}
	}

	if (InOutResult.bSurviveOnce)
	{
		SetNoDamageTime(5.0f);
	}
}

void btl::Character::DecideDamage(btl::DamageResult& InOutResult)
{
	uint32 Damage = InOutResult.Damage;
	uint32 ArmorDamage = 0;
	uint32 OverkillDamage = 0;

	if (InOutResult.Flags.Test(btl::DamageResultFlag_Heal))
	{
		if (IsBuff(btl::BuffType_NullifyHeal))
		{
			Damage = 0;
		}
	}
	else
	{
		uint32 Hp = Parameter->GetHp();

		if (not InOutResult.Flags.Test(btl::DamageResultFlag_Miss))
		{
			if (IsNoDamage(InOutResult.Flags.Test(btl::DamageResultFlag_IgnoreNoDamageTime)) or Parameter->GetArtsEffect() == btl::ArtsEffectType_NoDamageGuard)
			{
				if (Parameter->GetArtsEffect() == btl::ArtsEffectType_DamageAbsorb)
				{
					Parameter->AddAbsorbDamage(Damage);

					btl::UIManager::DispSystemMessage(this, btl::UISystemMessageType_AbsorbDamage, true);
				}

				Damage = 0;

				InOutResult.Flags.Set(btl::DamageResultFlag_NoDamage);
			}
			else if (InOutResult.Flags.Test(btl::DamageResultFlag_Execution))
			{
				Damage = Hp;
			}
			else if (not InOutResult.Flags.Test(btl::DamageResultFlag_IgnoreArmor))
			{
				uint32 DamageArmor = Parameter->CalcDamageArmor(Damage);

				if (DamageArmor < Damage)
				{
					ArmorDamage = Damage - DamageArmor;
				}

				Damage = DamageArmor;
			}
		}

		uint32 LimitHp = Parameter->GetLimitHp();

		if (LimitHp + Damage >= Hp)
		{
			uint32 ImmortalHp = IsImmortal(true, &InOutResult.bSurviveOnce) ? 1 : 0;
			uint32 HpDamageMax = Hp - ImmortalHp - LimitHp;

			OverkillDamage = Damage - HpDamageMax;

			if (ImmortalHp + LimitHp != 0)
			{
				Damage = HpDamageMax;
			}
		}
	}

	InOutResult.Damage = Damage;
	InOutResult.ArmorDamage = ArmorDamage;
	InOutResult.OverkillDamage = OverkillDamage;
}

void btl::Character::SetNoDamageTime(float InDuration)
{
	NoDamageRemaining = mm::Math::Max(NoDamageRemaining, InDuration);
}

bool btl::Character::IsNoDamage(bool bInIgnoreNoDamageTime) const
{
	if (not bInIgnoreNoDamageTime and NoDamageRemaining > 0.0f)
	{
		return true;
	}

	if (Parameter->GetArtsEffect() == btl::ArtsEffectType_NoDamage)
	{
		return true;
	}

	if (Parameter->GetArtsEffect() == btl::ArtsEffectType_DamageAbsorb)
	{
		return true;
	}

	if (Parameter->IsInvalidTarget())
	{
		return true;
	}

	if (btl::BattleChallengeManager::IsResult())
	{
		return true;
	}

	if (IsPlayer())
	{
		if (btl::Utility::IsCameraProc())
		{
			return true;
		}

		if (btl::ChainAttackManager::IsProc(false))
		{
			return true;
		}
	}
	else
	{
		if (btl::BattleGlobal::IsGameOver())
		{
			return true;
		}
	}

	return false;
}

void btl::Character::SetPerfectAvoidTime(float InDuration)
{
	PerfectAvoidRemaining = mm::Math::Max(PerfectAvoidRemaining, InDuration);
}

bool btl::Character::IsPerfectAvoid() const
{
	if (PerfectAvoidRemaining > 0.0f)
	{
		return true;
	}

	if (mm::OneOf(Parameter->GetArtsEffect(), btl::ArtsEffectType_Avoid, btl::ArtsEffectType_Blow, btl::ArtsEffectType_Rising))
	{
		return true;
	}

	return false;
}

bool btl::Character::IsImmortal(bool bInEnableSurviveOnce, bool* bOutSurviveOnce)
{
	if (bOutSurviveOnce)
	{
		*bOutSurviveOnce = false;
	}

	if (IsInvalidDead(false))
	{
		return true;
	}

	if (btl::SpAttackManager::IsRegister(ObjHandle))
	{
		return true;
	}

	if (IsPlayer())
	{
		if (Flags.Test(btl::CharacterFlag_AwakeningImmortal))
		{
			return true;
		}

		if (btl::BattleGlobal::IsAlwaysAwakening())
		{
			return true;
		}

		if (not Flags.Test(btl::CharacterFlag_AwakeningRescueOnce) and IsAwakening())
		{
			Flags.Set(btl::CharacterFlag_AwakeningRescueOnce);
			Flags.Set(btl::CharacterFlag_AwakeningImmortal);

			return true;
		}
	}
	else
	{
		if (btl::ChainAttackManager::IsProc(false)
			and ObjHandle == btl::ChainAttackManager::GetTargetObjHandle()
			and not btl::ChainAttackManager::IsProc(true))
		{
			return true;
		}
	}

	if (bInEnableSurviveOnce)
	{
		if (not Flags.Test(btl::CharacterFlag_SurvivedOnce))
		{
			if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_SurviveOncePerBattle))
			{
				if (bOutSurviveOnce)
				{
					*bOutSurviveOnce = true;
				}

				Flags.Set(btl::CharacterFlag_SurvivedOnce);

				return true;
			}
		}
	}

	return false;
}

btl::DamageResult btl::Character::CalcDamage(GfObjHandle InHitObjHandle, btl::AttackPosition InAttackPosition, const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::AttackHandle InAttackHandle, uint32 InHitTargetCount, bool bInLastDamageTiming)
{
	btl::DamageResult Result;
	btl::Character* HitCharacter = btl::CharacterManager::GetCharacter(InHitObjHandle);
	btl::CharacterParameter* HitParameter = HitCharacter->Parameter;
	btl::FightComboType HitFightComboType = HitCharacter->GetFightComboType();
	btl::ReactionType HitReactionType = HitCharacter->GetReactionType();
	bool bAwakening = IsAwakening();
	bool bAwakeningParty = IsAwakeningParty();
	bool bHitAwakeningParty = HitCharacter->IsAwakeningParty();
	bool bJustDistance = btl::BattleGlobal::IsJustDistanceAttack(InAttackHandle);
	btl::ArtsDataType ArtsDataType = InArtsData.GetType();
	GfArtsType ArtsType = InArtsData.GetArtsType();
	uint32 ArtsLevel = InArtsSlot.GetLevel();

	Result.Flags.Set(btl::DamageResultFlag_Party, mm::OneOf(InArtsData.GetTargetType(), btl::ArtsTargetType_Forward, btl::ArtsTargetType_None, btl::ArtsTargetType_Party));

	if (mm::OneOf(ArtsType, GfArtsType_Physical, GfArtsType_Ether))
	{
		btl::FutureViewResult FutureViewResult = btl::BattleGlobal::GetAttackFutureViewResult(InAttackHandle);
		bool bChainAttack = btl::ChainAttackManager::IsProc(true);
		bool bCanHit = true;

		if (FutureViewResult == btl::FutureViewResult_Prevent)
		{
			bCanHit = false;
		}
		else if (FutureViewResult == btl::FutureViewResult_None)
		{
			if (IsPlayer())
			{
				if (not HitCharacter->IsBattle() and GfObjUtil::TestInvincible(InHitObjHandle))
				{
					bCanHit = false;
				}
			}
			else
			{
				btl::ElementalEffectType ElementalEffectType = btl::DataManager::GetElementalEffectType();

				if ((ElementalEffectType == btl::ElementalEffectType_SealBackAttack and InArtsData.IsBackAttack())
					or (ElementalEffectType == btl::ElementalEffectType_SealSelfDestruct and InArtsData.IsSelfDestruct()))
				{
					bCanHit = false;

					DispElementalEffectUI(ElementalEffectType);
				}
			}
		}

		bool bHit = false;

		if (bCanHit)
		{
			if (mm::OneOf(HitFightComboType, btl::FightComboType_Break, btl::FightComboType_Down))
			{
				bHit = true;
			}
			else if (bInLastDamageTiming and btl::BattleGlobal::IsPermitArtsAttack(InAttackHandle))
			{
				bHit = true;
			}
			else if (bChainAttack and IsPlayer() and btl::BattleGlobal::IsChainAttackDamage(InAttackHandle))
			{
				bHit = true;
			}
			else if (FutureViewResult == btl::FutureViewResult_Ensure)
			{
				bHit = true;
			}
			else if (HitCharacter->IsPerfectAvoid())
			{
				Result.Flags.Set(btl::DamageResultFlag_PerfectAvoid);
			}
			else if (HitCharacter->CheckRandSatisfyEnhanceCondition(btl::EnhanceType_PerfectHitEvadeChance))
			{
				Result.Flags.Set(btl::DamageResultFlag_Avoid);
			}
			else if (InArtsData.IsShoot() and HitCharacter->CheckRandSatisfyEnhanceCondition(btl::EnhanceType_RangedAttackEvadeChance))
			{
				Result.Flags.Set(btl::DamageResultFlag_Avoid);
			}
			else if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_PerfectHitEvadeChance))
			{
				bHit = true;
			}
			else
			{
				float Accuracy;

				if (InAttackPosition == btl::AttackPosition_Front)
				{
					Accuracy = 1.0f;
				}
				else if (InAttackPosition == btl::AttackPosition_Back)
				{
					Accuracy = 1.25f;
				}
				else if (IsPlayer() or btl::BattleGlobal::IsDifficultyEasy())
				{
					Accuracy = 1.1f;
				}
				else
				{
					Accuracy = 1.15f;
				}

				Accuracy *= Parameter->GetDexterity();

				if (IsPlayer())
				{
					uint32 Level = GetLevel();
					uint32 HitLevel = HitCharacter->GetLevel();

					if (Level > HitLevel)
					{
						uint32 RevId = mm::Math::Clamp(Level - HitLevel, BTL_Lv_Rev->GetFirstRowId(), BTL_Lv_Rev->GetLastRowId());

						Accuracy *= BTL_Lv_Rev_HitRevLow(RevId) / 100.0f;
					}
				}

				if (IsForward() and IsBuff(btl::BuffType_AccuracyUp))
				{
					Accuracy *= 1.0f + (GetBuffEffect(btl::BuffType_AccuracyUp) / 100.0f);
				}

				Accuracy *= 1.0f + InArtsData.GetHitRev() / 100.0f;

				if (IsAlwaysHikari())
				{
					Accuracy *= btl::BalanceAccess::GetAlwaysHikaryAccuracyAvoidRate();
				}

				float Avoid = HitParameter->GetAgility();

				if (HitCharacter->IsDriver() and HitCharacter->IsAlwaysHikari())
				{
					Avoid *= btl::BalanceAccess::GetAlwaysHikaryAccuracyAvoidRate();
				}

				float HitRate = 1.0f;

				if (Avoid > 0.0f)
				{
					HitRate = (Accuracy / Avoid) * btl::BalanceAccess::GetHitRate();
				}

				HitRate += GetHitEnhanceRate();
				HitRate -= HitCharacter->GetAvoidEnhanceRate();

				if (bAwakeningParty)
				{
					HitRate = mm::Math::Min((HitRate + 1.0f) * 0.5f, HitRate * 1.5f);
				}

				if (bHitAwakeningParty)
				{
					HitRate = mm::Math::Max((HitRate * 1.5f) - 0.5f, HitRate * 0.5f);
				}

				if (AttackFlags.Test(btl::AttackFlag_OldBullet))
				{
					HitRate *= 0.4f;
				}

				if (bChainAttack and not btl::BattleGlobal::IsChainAttackDamage(InAttackHandle))
				{
					if (btl::BattleGlobal::IsDifficultyEasyOrNormal())
					{
						HitRate *= 0.75f;
					}
					else
					{
						HitRate *= 0.3f;
					}
				}

				float HitRateMin = 0.0f;
				float HitRateMax = btl::BalanceAccess::GetHitRateMax();

				if (not IsPlayer())
				{
					if (btl::BattleGlobal::IsDifficultyEasyOrNormal())
					{
						HitRateMin = 0.015f;
					}
					else
					{
						if (HitFightComboType == btl::FightComboType_Break)
						{
							HitRateMin = 0.05f;
						}
						else
						{
							HitRateMin = 1.0f - HitRateMax;
						}

						if (HitReactionType == btl::ReactionType_Knockback)
						{
							HitRateMin = 0.03f;
						}
						else if (HitReactionType == btl::ReactionType_Blow)
						{
							HitRateMin = 0.05f;
						}
					}

					if (HitCharacter->IsPlayer())
					{
						float EnemyPower = btl::BattleGlobal::GetDifficultyEnemyPower();

						if (not HitParameter->IsBattle())
						{
							HitRate = mm::Math::Max(HitRate + (EnemyPower * 0.05f), HitRate * ((EnemyPower * 0.2f) + 1.0f));
						}

						HitRate += HitCharacter->AvoidCount * (EnemyPower * 0.000785f);
					}
				}

				HitRate = mm::Math::Clamp(HitRate, HitRateMin, HitRateMax);
				bHit = HitRate >= mm::ThreadRand::Float();

				if (not bHit)
				{
					SetBladeSupportCondition(btl::BuffType_AccuracyUp);

					Result.Flags.Set(btl::DamageResultFlag_Avoid);
				}
				else if (HitParameter->UsePerfectAvoid())
				{
					bHit = false;

					Result.Flags.Set(btl::DamageResultFlag_Avoid);
					Result.Flags.Set(btl::DamageResultFlag_PerfectAvoid);
				}
			}
		}

		Result.Flags.Set(btl::DamageResultFlag_Miss, not bHit);

		if (bHit)
		{
			GfAttribute ArtsAttribute = GetArtsAttribute(InArtsData, InAttackHandle);
			float Damage;

			if (ArtsType == GfArtsType_Physical)
			{
				Damage = Parameter->GetStrength();
			}
			else
			{
				Damage = Parameter->GetEther();
			}

			uint32 FutureViewSeed = 0;

			if (FutureViewResult == btl::FutureViewResult_Ensure)
			{
				FutureViewSeed = InAttackHandle.Value;
			}

			float WeaponAttack = GetWeaponAttack(bJustDistance, false, FutureViewSeed);

			if (IsPlayer())
			{
				Damage += WeaponAttack;
			}
			else
			{
				Damage *= WeaponAttack;
			}

			Damage *= InArtsData.GetDamage(ArtsLevel) / 100.0f;
			Damage *= InArtsSlot.GetDamageRate();

			if (SatisfyEnhanceCondition(btl::EnhanceType_PierceArtsDamageUp) <= 0.0f)
			{
				float PierceRate = 0.0f;

				if (InArtsData.IsPierce())
				{
					PierceRate = 1.0f;
				}

				PierceRate += SatisfyEnhanceCondition(btl::EnhanceType_Pierce);
				PierceRate -= HitCharacter->SatisfyEnhanceCondition(btl::EnhanceType_PierceResist);

				bool bPierce = false;

				if (PierceRate > 0.0f and (FutureViewResult == btl::FutureViewResult_Ensure or PierceRate >= mm::ThreadRand::Float()))
				{
					bPierce = true;
				}

				if (not bPierce)
				{
					int32 Armor;

					if (HitCharacter->IsPlayer())
					{
						if (ArtsType == GfArtsType_Physical)
						{
							Armor = HitParameter->GetPhysicalArmor();
						}
						else
						{
							Armor = HitParameter->GetEtherArmor();
						}
					}
					else
					{
						if (ArtsType == GfArtsType_Physical)
						{
							Armor = HitParameter->GetPhysicalResistance();
						}
						else
						{
							Armor = HitParameter->GetEtherResistance();
						}
					}

					float Defense = Armor / 100.0f;

					Defense += HitCharacter->SatisfyEnhanceCondition(btl::EnhanceType_DefenseUp);

					if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_FlipEnemyDefense))
					{
						Defense = -Defense;
					}

					btl::BuffType DefenseDownBuffType;

					if (ArtsType == GfArtsType_Physical)
					{
						DefenseDownBuffType = btl::BuffType_PhysicalDefenseDown;
					}
					else
					{
						DefenseDownBuffType = btl::BuffType_EtherDefenseDown;
					}

					if (Defense > 0.0f and HitCharacter->IsBuff(DefenseDownBuffType))
					{
						Defense = mm::Math::Max(Defense - (HitCharacter->GetBuffEffect(DefenseDownBuffType) / 100.0f), 0.0f);
					}

					Damage = Damage * mm::Math::Max(1.0f - Defense, 0.0f);
				}
			}

			if (uint32 HitEffectId = InArtsData.GetHitEffectId())
			{
				Result.HitEffectType = BTL_HitEffect_type(HitEffectId, InTimingIndex);
			}

			if (Result.HitEffectType == 0)
			{
				Result.HitEffectType = Parameter->GetWeaponEffectType();
			}

			btl::ArtsEffectType HitArtsEffect = HitParameter->GetArtsEffect();

			if (ArtsType != GfArtsType_Physical)
			{
				if (btl::DataManager::IsSpecialEffect(IsPlayer() ? btl::SpecialEffectType_EtherAffinityPlayer : btl::SpecialEffectType_EtherAffinityEnemy))
				{
					Damage *= 5.0f;
				}

				if (btl::DataManager::IsSpecialEffect(HitCharacter->IsPlayer() ? btl::SpecialEffectType_EtherAffinityPlayer : btl::SpecialEffectType_EtherAffinityEnemy))
				{
					Damage /= 5.0f;
				}

				if (HitArtsEffect == btl::ArtsEffectType_EtherResist)
				{
					Damage /= 2.0f;
				}
			}

			bool bEnhanceUI = false;

			Damage *= btl::BattleGlobal::GetAttackDamageRate(InAttackHandle, bEnhanceUI);

			uint32 DamageMin = 1;
			bool bGuard = false;
			bool bAbsorb = false;

			if (FutureViewResult != btl::FutureViewResult_Ensure)
			{
				bool bNoDamageGuard = false;

				if (HitArtsEffect == btl::ArtsEffectType_Guard)
				{
					bGuard = true;
				}
				else if (HitArtsEffect == btl::ArtsEffectType_NoDamageGuard)
				{
					bGuard = true;
					bNoDamageGuard = true;
				}
				else if (HitCharacter->IsEnableGuard(InAttackPosition) and not HitCharacter->IsNoDamage(false))
				{
					float GuardRate = HitCharacter->GetGuardRate();

					if (GuardRate > 0.0f)
					{
						if (AttackFlags.Test(btl::AttackFlag_OldBullet))
						{
							GuardRate = mm::Math::Max(GuardRate * 1.25f, GuardRate + 0.2f);
						}

						bool bGuardBoostUsed = false;

						if (not HitCharacter->IsPlayer() and HitCharacter->GuardRateBoost > 0 and not btl::BattleGlobal::IsDifficultyEasy())
						{
							static constexpr btl::EnhanceType GuardBoostEnhanceTypes[] =
							{
								btl::EnhanceType_CriticalDamageAbsorb,
								btl::EnhanceType_CriticalArtsSpAttackRecharge,
								btl::EnhanceType_CriticalAccumDamageUp,
							};

							for (uint32 i = 0; i < mm::CountOf(GuardBoostEnhanceTypes); ++i)
							{
								if (CheckEnhance(GuardBoostEnhanceTypes[i], nullptr, false))
								{
									bGuardBoostUsed = true;

									break;
								}
							}

							if (bGuardBoostUsed)
							{
								GuardRate += (mm::Math::Sqr((GuardRateBoost / 255.0f) + 1.0f) - 1.0f) / 30.0f;
							}
						}

						bGuard = GuardRate >= mm::ThreadRand::Float();

						if (bGuard)
						{
							if (HitCharacter->IsDriver())
							{
								if (btl::Character* HitBladeCharacter = HitCharacter->GetBuddyCharacter())
								{
									btl::ActionCommand* Command = HitBladeCharacter->GetUniqueActionCommand(btl::ActionCommandType_BladeGuard);

									HitBladeCharacter->InitializeBladeGuardCommand(*Command);
									HitBladeCharacter->NotifyTalkTrigger(HitBladeCharacter->IsPlayer() ? btl::TalkTriggerType_BladeGuard : btl::TalkTriggerType_EnemyBladeGuard);
								}
							}

							if (bGuardBoostUsed)
							{
								GuardRateBoost /= 2;
							}
						}
					}
				}

				if (bGuard)
				{
					if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_GuardBreak))
					{
						bGuard = false;
					}
					else
					{
						if (bNoDamageGuard)
						{
							Damage = 0.0f;
							DamageMin = 0;
						}
						else
						{
							float GuardDamageRate = HitCharacter->GetGuardDamageRate(ArtsAttribute);

							if (GuardDamageRate > 0.0f)
							{
								Damage *= GuardDamageRate;
							}
							else if (GuardDamageRate < 0.0f)
							{
								Damage *= -GuardDamageRate;
								bAbsorb = true;
							}
							else
							{
								Damage = 0.0f;
								DamageMin = 0;
							}
						}
					}
				}
			}

			Result.Flags.Set(btl::DamageResultFlag_Guard, bGuard);
			Result.Attribute = ArtsAttribute;

			float AttributeDamageRate = 1.0f;

			if (GfAttribute TargetAttribute = HitParameter->GetAttribute())
			{
				if ((bAwakening and InArtsData.IsArt())
					or ArtsAttribute == btl::Utility::GetAntiAttribute(TargetAttribute))
				{
					AttributeDamageRate = btl::BalanceAccess::GetWeakAttributeDamageRate();
					AttributeDamageRate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDamageUpOnWeakAttribute);
					AttributeDamageRate += SatisfyEnhanceCondition(btl::EnhanceType_WeakAttributeDamageUp);
					AttributeDamageRate += HitCharacter->SatisfyEnhanceCondition(btl::EnhanceType_WeakAttributeDamageTakenUp);

					Result.Flags.Set(btl::DamageResultFlag_WeakAttribute);
				}
				else if (TargetAttribute == ArtsAttribute)
				{
					AttributeDamageRate = btl::BalanceAccess::GetSameAttributeDamageRate();
				}
			}

			Damage *= AttributeDamageRate;

			if (not bAwakening and HitParameter->GetResistantAttributeBitmap().Test(ArtsAttribute))
			{
				Damage *= btl::BalanceAccess::GetResistantAttributeDamageRate();
			}

			if (not mm::OneOf(HitFightComboType, btl::FightComboType_None, btl::FightComboType_Smash))
			{
				Damage *= HitParameter->GetFightCombo().DamageBonus / 100.0f;
			}

			if (uint32 ClassId = Parameter->GetClassId())
			{
				if (uint32 DamageUp = BTL_Class_DamageUP(ClassId))
				{
					Damage *= 1.0f + (DamageUp / 100.0f);
				}
			}

			if (uint32 HitClassId = HitParameter->GetClassId())
			{
				if (uint32 DamageDown = BTL_Class_DamageDown(HitClassId))
				{
					Damage *= mm::Math::Max(1.0f - (DamageDown / 100.0f), 0.0f);
				}
			}

			bool bDamageEnhanceUI;

			Damage *= GetDamageEnhanceRate(HitCharacter, InArtsSlot, InArtsData, ArtsAttribute, InAttackPosition, bDamageEnhanceUI);

			bEnhanceUI = bEnhanceUI or bDamageEnhanceUI;

			Damage *= HitCharacter->GetDefenseEnhanceRate(ArtsAttribute, ArtsType == GfArtsType_Physical);

			if (btl::GroupData* Group = GetGroup())
			{
				Damage *= Group->GetMapAttackRev();
			}

			if (btl::GroupData* HitGroup = HitCharacter->GetGroup())
			{
				Damage *= HitGroup->GetMapDefenseRev();
			}

			if (not HitCharacter->IsBattle())
			{
				if (InAttackPosition == btl::AttackPosition_Back
					and (not AttackFlags.Test(btl::AttackFlag_HitAnyTarget) or (not IsPlayer() and not btl::BattleGlobal::IsDifficultyEasy())))
				{
					float SurpriseDamageRate = 1.5f;

					btl::EnhanceEffect EnhanceEffect;

					if (SatisfyEnhanceCondition(EnhanceEffect, btl::EnhanceType_SurpriseAttackDamageUp))
					{
						SurpriseDamageRate += EnhanceEffect.Rate;

						if (not AttackFlags.Test(btl::AttackFlag_HitAnyTarget))
						{
							bEnhanceUI |= EnhanceEffect.bUI;
						}
					}

					Damage *= SurpriseDamageRate;
				}
				else if (HitCharacter->IsPlayer())
				{
					Damage *= 1.25f;
				}
			}

			if (HitCharacter->IsPlayer() and Parameter->IsEnableLevelDiffDamage())
			{
				uint32 Level = GetLevel();
				uint32 HitLevel = HitCharacter->GetLevel();

				if (Level > HitLevel)
				{
					uint32 RevId = mm::Math::Clamp(Level - HitLevel, BTL_Lv_Rev->GetFirstRowId(), BTL_Lv_Rev->GetLastRowId());

					Damage *= BTL_Lv_Rev_DamageRevHigh(RevId) / 100.0f;
				}
				else if (Level < HitLevel)
				{
					uint32 RevId = mm::Math::Clamp(HitLevel - Level, BTL_Lv_Rev->GetFirstRowId(), BTL_Lv_Rev->GetLastRowId());

					Damage *= BTL_Lv_Rev_DamageRevLow(RevId) / 100.0f;
				}
			}

			uint32 KizunaStage = GetKizunaStage();

			if (ArtsDataType == btl::ArtsDataType_Driver)
			{
				if (KizunaStage == 0)
				{
					Damage *= 0.5f;
				}
			}
			else if (ArtsDataType == btl::ArtsDataType_Blade)
			{
				uint32 KizunaId = btl::Utility::KizunaStageToId(KizunaStage);

				Damage *= BTL_Kizuna_BArtsDamageRev(KizunaId) / 100.0f;
			}

			uint32 HitKizunaStage = HitCharacter->GetKizunaStage();

			if (HitKizunaStage == 0)
			{
				Damage *= 1.5f;
			}

			if (mm::OneOf(ArtsDataType, btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
			{
				if (uint32 TrustRank = GetTrustRank())
				{
					Damage *= FLD_IdeaTable_BladeArtsRev(TrustRank) / 100.0f;
				}
			}

			if (IsPlayer() and ArtsAttribute != GfAttribute_None)
			{
				if (uint32 IdeaLevel = Parameter->GetIdeaLevel(GfDataIdea::GetAttributeIdea(ArtsAttribute)))
				{
					if (uint32 DamageRev = BLD_Idea_AtrDamRev(IdeaLevel))
					{
						Damage *= DamageRev / 100.0f;
					}
				}
			}

			if (bChainAttack and not HitCharacter->IsPlayer())
			{
				float ChainAttackDamageRate = btl::ChainAttackManager::GetDamageRate();

				if (not btl::BattleGlobal::IsChainAttackDamage(InAttackHandle))
				{
					ChainAttackDamageRate = mm::Math::Max(ChainAttackDamageRate * 0.8f, 1.0f);
				}

				Damage *= ChainAttackDamageRate;
			}

			float HitWeightRate = InArtsData.GetTimingHitWeightRate(InTimingIndex);
			uint32 DamageAdd = 0;

			if (HitWeightRate > 0.0f)
			{
				if (Parameter->GetArtsEffect() == btl::ArtsEffectType_DamageRelease)
				{
					if (uint32 AbsorbDamage = Parameter->GetAbsorbDamage())
					{
						float ReleaseDamage = AbsorbDamage * HitWeightRate;
						float ReleaseDamageFrac = mm::Math::Frac(ReleaseDamage);

						DamageAdd = mm::Math::Trunc(ReleaseDamage);

						if (ReleaseDamageFrac > 0.0f and mm::ThreadRand::Float() <= ReleaseDamageFrac)
						{
							DamageAdd++;
						}
					}
				}
			}
			else
			{
				DamageMin = 0;
			}

			Damage *= HitWeightRate;

			if (not bGuard)
			{
				bool bCritical = false;

				if (bAwakeningParty)
				{
					bCritical = true;
				}
				else if (FutureViewResult == btl::FutureViewResult_Ensure)
				{
					mm::Rand Rand;

					Rand.Seed(btl::BattleGlobal::GetFutureViewRandomSeed(InAttackHandle.Value, InAttackHandle.Value % 21));

					bCritical = mm::Bit::Test(Rand.UInt(UINT32_MAX), InTimingIndex);
				}
				else
				{
					float CriticalRate = GetCriticalRate(InArtsData, KizunaStage);

					bCritical = CriticalRate >= mm::ThreadRand::Float();
				}

				if (bCritical)
				{
					float CriticalDamageRate = GetCriticalDamageRate(false);

					Damage *= CriticalDamageRate;

					Result.Flags.Set(btl::DamageResultFlag_Critical);

					if (CriticalChainCount != UINT8_MAX)
					{
						CriticalChainCount++;
					}

					if (CriticalRateBoost > 10)
					{
						if (CriticalRateBoost < 100)
						{
							CriticalRateBoost /= 4;
						}
						else
						{
							CriticalRateBoost -= 100;
						}
					}
					else
					{
						CriticalRateBoost = 0;
					}
				}
				else
				{
					if (not AttackFlags.Test(btl::AttackFlag_OldBullet))
					{
						if (CriticalChainCount > 10)
						{
							CriticalChainCount = mm::Math::Min(CriticalChainCount - 10, CriticalChainCount / 2);
						}
						else
						{
							CriticalChainCount = 0;
						}
					}

					if (InArtsData.IsAutoAttack())
					{
						SetBladeSupportCondition(btl::BuffType_CriticalUp);
					}
				}
			}

			Damage *= Parameter->GetElementalAwakeAttackRate();
			Damage *= Parameter->GetMindEyeAttackRate();

			if (not IsPlayer())
			{
				Damage *= btl::BattleGlobal::GetDifficultyEnemyPower();
			}

			if (ArtsType == GfArtsType_Physical)
			{
				Damage *= 1.0f + HitCharacter->SatisfyEnhanceCondition(btl::EnhanceType_PhysicalArtsDamageUp);
			}
			else
			{
				Damage *= 1.0f - HitCharacter->SatisfyEnhanceCondition(btl::EnhanceType_EtherArtsDamageDown);
				Damage *= 1.0f + HitCharacter->SatisfyEnhanceCondition(btl::EnhanceType_EtherArtsDamageUp);
			}

			Result.Damage = mm::Math::Clamp(mm::Math::Trunc(Damage) + DamageAdd, DamageMin, btl::DAMAGE_MAX);

			if (bAbsorb or (HitArtsEffect == btl::ArtsEffectType_Absorb and Result.Damage > 0))
			{
				bEnhanceUI = false;

				Result.Flags.Set(btl::DamageResultFlag_Absorb);
				Result.Flags.Set(btl::DamageResultFlag_Heal);
			}
			else
			{
				bool bExecution = false;

				if (not HitCharacter->IsBossOrNamed() and not btl::BattleChallengeManager::IsProc())
				{
					uint32 HitFamily = HitParameter->GetFamily();

					if (HitFamily != UINT8_MAX and CheckRandSatisfyEnhanceCondition(btl::EnhanceType_FamilyExecution + HitFamily))
					{
						bExecution = true;
					}
					else if (mm::OneOf(ArtsDataType, btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
					{
						float ExecutionRate = 0.0f;
						uint32 HpLevel = 9 - mm::Math::Min(mm::Math::Trunc(HitParameter->GetHpRate() * 10.0f), 9);
						uint32 ExecutionNameId = 0;
						bool bExecutionBuff = false;

						for (uint32 i = 0; i <= HpLevel; ++i)
						{
							btl::EnhanceEffect EnhanceEffect;

							if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_HpLessEqualExecution + i))
							{
								ExecutionRate += EnhanceEffect.Rate;

								if (EnhanceEffect.NameId)
								{
									ExecutionNameId = EnhanceEffect.NameId;
									bExecutionBuff = EnhanceEffect.bBuff;
								}
							}
						}

						bExecution = ExecutionRate > 0.0f and ExecutionRate >= mm::ThreadRand::Float();

						if (bExecution and ExecutionNameId)
						{
							DispEnhanceNameDirect(ExecutionNameId, bExecutionBuff);
						}
					}

					if (not bExecution)
					{
						bExecution = CheckRandSatisfyEnhanceCondition(btl::EnhanceType_Execution);
					}
				}

				Result.Flags.Set(btl::DamageResultFlag_Execution, bExecution);
			}

			Result.Flags.Set(btl::DamageResultFlag_Enhance, bEnhanceUI);
		}
		else
		{
			if (not AttackFlags.Test(btl::AttackFlag_OldBullet))
			{
				CriticalChainCount = 0;
			}
		}
	}
	else if (ArtsType == GfArtsType_Heal)
	{
		float Heal = GetWeaponAttack(bJustDistance, false);

		Heal += Parameter->GetEther();
		Heal *= InArtsData.GetDamage(ArtsLevel) / 100.0f;
		Heal *= InArtsSlot.GetDamageRate();

		Heal *= 1.0f + GetHealerEnhanceRate(InArtsData.IsArt()) + HitCharacter->GetHealTargetEnhanceRate(false);

		if (HitCharacter->IsPlayer())
		{
			Heal *= btl::BattleGlobal::GetDifficultyPlayerHpRecoveryRate();
		}

		Heal += mm::ThreadRand::Float((Heal / 25.0f) + 2.0f);

		bool bCritical = false;

		if (bAwakeningParty)
		{
			bCritical = true;
		}
		else
		{
			float CriticalRate = GetCriticalRate(InArtsData) * 0.5f;

			bCritical = CriticalRate >= mm::ThreadRand::Float();
		}

		if (bCritical)
		{
			float CriticalDamageRate = GetCriticalDamageRate(true);

			Heal *= CriticalDamageRate;

			Result.Flags.Set(btl::DamageResultFlag_Critical);

			if (CriticalChainCount != UINT8_MAX)
			{
				CriticalChainCount++;
			}

			if (CriticalRateBoost > 10)
			{
				if (CriticalRateBoost < 100)
				{
					CriticalRateBoost /= 4;
				}
				else
				{
					CriticalRateBoost -= 100;
				}
			}
			else
			{
				CriticalRateBoost = 0;
			}
		}
		else
		{
			CriticalChainCount = 0;
		}

		Result.Flags.Set(btl::DamageResultFlag_Heal);
		Result.Damage = mm::Math::Clamp(mm::Math::Trunc(Heal), 1, btl::DAMAGE_MAX);
	}
	else if (ArtsType == GfArtsType_Eat)
	{
		Result.Flags.Set(btl::DamageResultFlag_Execution);
	}

	if (InHitTargetCount > 1 and Result.Damage != 0 and SatisfyEnhanceCondition(btl::EnhanceType_MultiHitDamageSplit) > 0.0f)
	{
		Result.Damage = mm::Math::Max(Result.Damage / InHitTargetCount, 1);
	}

	if (not btl::BattleGlobal::IsBattle())
	{
		Result.Flags.Set(btl::DamageResultFlag_NotBattle);
	}

	return Result;
}

void btl::Character::UpdateInvincible(bool bInIgnoreNoDamageTime)
{
	if (not IsForward())
	{
		return;
	}

	if (not IsPlayer() and not IsBattle())
	{
		if (not Flags.Test(btl::CharacterFlag_CachedInvincible))
		{
			Flags.Set(btl::CharacterFlag_Invincible, GfObjUtil::TestInvincible(ObjHandle));
			Flags.Set(btl::CharacterFlag_CachedInvincible);
		}

		if (Flags.Test(btl::CharacterFlag_Invincible))
		{
			GfObjUtil::SetInvincible(ObjHandle, true, false);

			return;
		}
	}

	if (Flags.Test(btl::CharacterFlag_ReturnField))
	{
		GfObjUtil::SetInvincible(ObjHandle, false, false);
	}
	else
	{
		bool bNoDamage = IsNoDamage(bInIgnoreNoDamageTime);

		GfObjUtil::SetInvincible(ObjHandle, bNoDamage, bNoDamage);

		if (bNoDamage)
		{
			return;
		}
	}

	uint32 LimitHp = Parameter->GetLimitHp();
	uint32 ImmortalHp = IsImmortal(false, nullptr) ? 1 : 0;

	GfObjUtil::SetLimitHp(ObjHandle, ImmortalHp + LimitHp);
}

void btl::Character::UpdateTarget()
{
	Flags.Clear(btl::CharacterFlag_TargetChange);

	GfTargetProperty* TargetProperty = GetObj()->GetPropertyComponent()->GetTargetProperty();

	if (not TargetProperty)
	{
		return;
	}

	GfObjHandle PrevTargetObjHandle = TargetObjHandle;

	if (IsControlCharacter())
	{
		TargetObjHandle = TargetProperty->ObjHandle;

		if (not IsBattle() and btl::BattleGlobal::IsBattleStartNow())
		{
			if (btl::Character* EnemyCharacter = btl::CharacterManager::GetBattleEnemyCharacter(true, true))
			{
				if (GfComBehaviorPc* BehaviorPcComponent = GetObj()->GetBehaviorPcComponent())
				{
					BehaviorPcComponent->SetTarget(EnemyCharacter->ObjHandle);

					TargetObjHandle = EnemyCharacter->ObjHandle;
				}
			}
		}

		if (btl::BattleGlobal::IsPlayerAutoOperate())
		{
			btl::Character* AutoOperateTargetCharacter = btl::CharacterManager::GetCharacter(AutoOperateTargetObjHandle);

			if (AutoOperateTargetCharacter and not AutoOperateTargetCharacter->IsDead())
			{
				TargetObjHandle = AutoOperateTargetObjHandle;
			}
			else
			{
				AutoOperateTargetObjHandle = TargetObjHandle;
			}
		}
		else
		{
			AutoOperateTargetObjHandle = GfObjHandle();
		}
	}
	else
	{
		if (IsForward())
		{
			if (IsPlayer())
			{
				bool bCopyLeader = true;

				if (IsBattle()
					and btl::BattleGlobal::IsBattle()
					and not btl::BattleGlobal::IsRally()
					and not btl::ChainAttackManager::IsProc(true)
					and not IsWarp()
					and not btl::BattleGlobal::IsPlayerAutoOperate())
				{
					btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(TargetObjHandle);

					if (btl::BattleGlobal::IsBattleStartNow())
					{
						if (not TargetCharacter or not TargetCharacter->IsBattle())
						{
							if (btl::Character* EnemyCharacter = btl::CharacterManager::GetBattleEnemyCharacter(true, true))
							{
								TargetObjHandle = EnemyCharacter->GetObjHandle();
							}
						}

						bCopyLeader = false;
					}
					else if (TargetCharacter
						and not TargetCharacter->IsDead()
						and (TargetCharacter->IsBattle() or not btl::BattleGlobal::IsMainTarget() or TargetObjHandle == btl::BattleGlobal::GetMainTargetObjHandle()))
					{
						bCopyLeader = false;
					}
				}

				if (bCopyLeader)
				{
					if (GfObj* PartyLeaderObj = GfObjUtil::GetObj(btl::BattleGlobal::GetPartyLeaderObjHandle()))
					{
						if (GfObjHandle PartyLeaderTargetObjHandle = PartyLeaderObj->GetPropertyComponent()->GetTargetProperty()->ObjHandle)
						{
							if (GfObjUtil::GetType(PartyLeaderTargetObjHandle) == GfObjType_Enemy)
							{
								TargetObjHandle = PartyLeaderTargetObjHandle;
							}
						}
					}
				}
			}
			else
			{
				if (GfObjHandle HateObjHandle = btl::HateRingManager::GetHateTargetObjHandle(Handle))
				{
					TargetObjHandle = HateObjHandle;
				}
				else
				{
					TargetObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();

					if (Parameter->IsInvalidTarget())
					{
						btl::CharacterManager::ForEachCharacter(
							ObjHandle,
							btl::CharacterListMode_Friend,
							btl::CharacterListSkipFlag_Blade | btl::CharacterListSkipFlag_Self,
							[&](btl::Character* IterCharacter)
						{
							if (IterCharacter->Flags.Test(btl::CharacterFlag_KizunaLinkEffect))
							{
								Flags.Set(btl::CharacterFlag_DeadVanish, IterCharacter->Flags.Test(btl::CharacterFlag_DeadVanish));
								Flags.Set(btl::CharacterFlag_DeadAction, IterCharacter->Flags.Test(btl::CharacterFlag_DeadAction));

								if (IterCharacter->TargetObjHandle)
								{
									TargetObjHandle = IterCharacter->TargetObjHandle;

									return true;
								}
							}

							return false;
						});
					}
				}
			}
		}
		else
		{
			if (AttackTargetObjHandle)
			{
				TargetObjHandle = AttackTargetObjHandle;
			}
			else if (Parameter->IsDummyBuddy())
			{
				TargetObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();
			}
			else
			{
				TargetObjHandle = GetBuddyObjHandle();
			}
		}
	}

	if (IsBattle())
	{
		if (btl::ChainAttackManager::IsProc(true) and IsPlayer() and IsForward())
		{
			TargetObjHandle = btl::ChainAttackManager::GetTargetObjHandle();
		}
		else if (not IsBlade() and IsBuff(btl::BuffType_Taunt))
		{
			btl::Character* TauntCharacter = btl::CharacterManager::GetCharacter(Parameter->GetBuffSourceCharacterHandle(btl::BuffType_Taunt));

			if (TauntCharacter
				and TauntCharacter->IsBattle()
				and not TauntCharacter->IsDead()
				and TauntCharacter->GetObjHandle())
			{
				TargetObjHandle = TauntCharacter->GetObjHandle();

				if (IsControlCharacter())
				{
					btl::BattleGlobal::SetTargetLock();
				}
			}
			else
			{
				Parameter->ClearBuff(btl::BuffType_Taunt, false, true);
			}
		}

		if (AttackTargetObjHandle and not GfObjUtil::GetObj(AttackTargetObjHandle))
		{
			AttackTargetObjHandle = GfObjHandle();
		}
	}

	if (not GfObjUtil::GetObj(TargetObjHandle))
	{
		TargetObjHandle = GfObjHandle();
	}

	if (IsBattle())
	{
		Flags.Set(btl::CharacterFlag_TargetChange, TargetObjHandle != PrevTargetObjHandle);
	}

	if (IsControlCharacter())
	{
		btl::BattleGlobal::SetControlTargetObjHandle(AttackTargetObjHandle ? AttackTargetObjHandle : TargetObjHandle);
	}
}

void btl::Character::UpdateAttackTimers()
{
	float DeltaTime = GetDeltaTime(true, true);

	if (NoDamageRemaining > 0.0f)
	{
		NoDamageRemaining = mm::Math::Max(NoDamageRemaining - DeltaTime, 0.0f);
	}

	if (SuperArmorRemaining > 0.0f)
	{
		SuperArmorRemaining = mm::Math::Max(SuperArmorRemaining - DeltaTime, 0.0f);
	}

	if (PerfectAvoidRemaining > 0.0f)
	{
		PerfectAvoidRemaining = mm::Math::Max(PerfectAvoidRemaining - DeltaTime, 0.0f);
	}

	if (InitialReactionRemaining > 0.0f)
	{
		InitialReactionRemaining = mm::Math::Max(InitialReactionRemaining - DeltaTime, 0.0f);

		if (InitialReactionRemaining == 0.0f)
		{
			InitialReactionType = btl::ReactionType_None;
			InitialReactionLevel = 0;
		}
	}

	AttackRandomElapsed += DeltaTime;

	if (NoHealThankRemaining > 0.0f)
	{
		NoHealThankRemaining = mm::Math::Max(NoHealThankRemaining - DeltaTime, 0.0f);
	}

	if (CancelComboRemaining > 0.0f)
	{
		CancelComboRemaining -= DeltaRealTime;
	}
}

void btl::Character::SetLimitHp(uint32 InLimitPct)
{
	if (InLimitPct == 0)
	{
		if (IsPlayer())
		{
			Flags.Clear(btl::CharacterFlag_DeadVanish);
		}
		else if (Parameter->IsLimitHp())
		{
			GfDataObjAcc DataAcc(ObjHandle);
			const GfEnemyData* EnemyData = DataAcc.GetEnemyData();

			Flags.Set(btl::CharacterFlag_DeadVanish, not RSC_En_NoVanish(EnemyData->ResourceId));
		}

		Flags.Set(btl::CharacterFlag_DeadAction);
	}

	if (IsForward())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->Flags.Set(btl::CharacterFlag_DeadVanish, Flags.Test(btl::CharacterFlag_DeadVanish));
			BuddyCharacter->Flags.Set(btl::CharacterFlag_DeadAction, Flags.Test(btl::CharacterFlag_DeadAction));
		}
	}

	Parameter->SetLimitHp(InLimitPct);
}

void btl::Character::SetAIId(int32 InId)
{
	AIId = InId;
}

void btl::Character::SetupRescueTarget()
{
	bool bEnable = false;

	if (IsPlayer() and IsForward())
	{
		if (IsControlCharacter())
		{
			bEnable = not IsDead();
		}
		else
		{
			bEnable = true;
		}
	}

	Flags.Set(btl::CharacterFlag_EnableRescueTarget, bEnable);
}

void btl::Character::SetupPickupHealPotion()
{
	bool bEnable = false;

	if (IsPlayer() and IsForward())
	{
		if (uint32 ClassId = Parameter->GetClassId())
		{
			if (BTL_Class_Pot(ClassId))
			{
				bEnable = true;
			}
		}
	}

	Flags.Set(btl::CharacterFlag_EnablePickupHealPotion, bEnable);
}

void btl::Character::SetupPosDir()
{
	LandHeightCached = FLT_MAX;

	btl::Utility::GetObjectPosition(ObjHandle, Position);
	btl::Utility::GetObjectDirection(ObjHandle, Direction, true);
}

bool btl::Character::SetWarp(const mm::Vec3& InPosition, bool bInCameraDir, float InDistance)
{
	btl::CheckPositionParams Params;

	Params.StartPosition = InPosition;
	Params.EndPosition = InPosition;
	Params.LandDistanceMax = 1.5f;
	Params.RangeMin = 0.5f;
	Params.DistanceStep = 0.5f;
	Params.DistanceStepCount = 8;
	Params.AngleStepCount = 10;
	Params.DistanceStart = InDistance;
	Params.bTestStart = false;
	Params.bValidLandPosition = true;
	Params.bEndHeight = false;

	if (bInCameraDir)
	{
		mm::Vec3 CameraPosition = fw::CameraManager::Get().GetLayer(0).GetPosition();
		mm::Vec3 CameraDirection;

		if (btl::Utility::CalcDirectionXZ(InPosition, CameraPosition, CameraDirection))
		{
			if (IsPlayer())
			{
				mm::Vec3 Axis = btl::Utility::GetCrossDirection(CameraDirection, true);
				float Angle = GetGroupIndex() == 1 ? 25.0f : -25.0f;

				btl::Utility::TurnDirectionAngle(CameraDirection, Axis, mm::Math::DegToRad(Angle), true);
			}

			Params.Direction = CameraDirection;
			Params.bDepthFirstSearch = true;
		}
	}

	bool bFloating = Flags.Test(btl::CharacterFlag_Floating);

	if (IsBlade() and ObjId == GfBladeId_Pneuma)
	{
		Flags.Clear(btl::CharacterFlag_Floating);
	}

	bool bValid = CheckValidPosition(Params);

	Flags.Set(btl::CharacterFlag_Floating, bFloating);

	if (bValid)
	{
		SetWarpDirect(Params.ValidPosition);
	}

	return bValid;
}

void btl::Character::SetWarpDirect(const mm::Vec3& InPosition)
{
	SetWarpPosition(InPosition, true);

	btl::Character* FaceCharacter = IsForward() ? GetTargetCharacter() : GetBuddyCharacter();

	if (FaceCharacter)
	{
		SetWarpDirection(btl::Utility::GetDirectionXZ(InPosition, FaceCharacter->Position));
	}

	WarpElapsed = 0.0f;
	WarpStuckElapsed = 0.0f;
	Flags.Clear(btl::CharacterFlag_BuddyWarp);
	bWarpForce = false;
	BladeStandAdjustRejudgeRemaining = 0.0f;
	BladeStandAdjustFrameElapsed = 0.0f;
	BladeStandAdjustSkipRemaining = 0.0f;
	BladeStandSideMemory = 0.0f;
}

void btl::Character::SetWarpPosition(const mm::Vec3& InPosition, bool bInBattleWarp)
{
	PendingWarpPosition = InPosition;

	ResetForce();

	Flags.Set(btl::CharacterFlag_Warp);
	Flags.Set(btl::CharacterFlag_WarpBattle, bInBattleWarp);

	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		BuddyCharacter->NotifyBuddyWarp();
	}
}

void btl::Character::SetWarpPositionBuddy()
{
	mm::Vec3 Position;

	if (btl::Utility::GetObjectPosition(GetBuddyObjHandle(), Position))
	{
		SetWarpPosition(Position, true);
	}
}

void btl::Character::SetWarpDirection(const mm::Vec3& InDirection)
{
	PendingWarpRotation = mm::Quat::NormalNormal(mm::Vec3::UnitZ, InDirection);

	Flags.Set(btl::CharacterFlag_WarpRotation);
}

void btl::Character::SetWarpDirectionBuddy()
{
	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		SetWarpDirection(BuddyCharacter->TurnDirection);
	}
}

void btl::Character::SetWarpDirectionFaceBuddy()
{
	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		SetWarpDirection(btl::Utility::NormalizedXZ(BuddyCharacter->Position - Position));
	}
}

void btl::Character::ResetWarp(bool bInSyncDirection)
{
	if (Flags.Test(btl::CharacterFlag_WarpRotation) and bInSyncDirection)
	{
		Direction = btl::Utility::GetPostureDirection(PendingWarpRotation);

		TurnToDirection(Direction, true, false);
	}

	LinearVelocity = mm::Vec3::Zero;

	ResetForce();

	WarpElapsed = 0.0f;
	WarpStuckElapsed = 0.0f;

	Flags.Clear(btl::CharacterFlag_Warp);
	Flags.Clear(btl::CharacterFlag_WarpBattle);
	Flags.Clear(btl::CharacterFlag_WarpRotation);
	Flags.Clear(btl::CharacterFlag_BuddyWarp);

	bWarpForce = false;
}

bool btl::Character::CheckWarp(btl::ActionType InAction, mm::Vec3& OutPosition, bool& bOutCameraDir)
{
	if (not IsPlayer())
	{
		if (IsForward()
			or (Flags.Test(btl::CharacterFlag_FloatEnable) and Flags.Test(btl::CharacterFlag_Floating))
			or Flags.Test(btl::CharacterFlag_FlyEnable))
		{
			return false;
		}
	}

	if (btl::BladeChangeManager::IsRegister(ObjHandle)
		or btl::BladeArtsManager::IsRegister(ObjHandle)
		or btl::SpAttackManager::IsRegister(ObjHandle)
		or btl::ChainAttackManager::IsProc(false)
		or btl::BattleGlobal::IsFutureView())
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_PutOutWeapon, btl::ActionType_Dead)
		or (InAction == btl::ActionType_Dead and ActionState < 100))
	{
		return false;
	}

	btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

	if (not ControlCharacter)
	{
		return false;
	}

	btl::Character* WarpCharacter;
	float VerticalDistance;

	if (IsForward())
	{
		if (not IsLanding()
			or ControlCharacter->IsDead()
			or (IsDead() and btl::BattleGlobal::IsGameOver()))
		{
			return false;
		}

		WarpCharacter = ControlCharacter;

		if (IsDead())
		{
			VerticalDistance = btl::BalanceAccess::GetWarpVerticalDistanceDead();
		}
		else if (InAction == btl::ActionType_PutOutWeapon)
		{
			VerticalDistance = btl::BalanceAccess::GetWarpVerticalDistanceDrawWeapon();
		}
		else
		{
			VerticalDistance = btl::BalanceAccess::GetWarpVerticalDistanceBattle();
		}
	}
	else
	{
		WarpCharacter = GetBuddyCharacter();

		if (Parameter->IsDummyBuddy()
			or not WarpCharacter
			or (WarpCharacter->IsBattle() and not WarpCharacter->IsLanding()))
		{
			return false;
		}

		if (InAction == btl::ActionType_PutOutWeapon)
		{
			VerticalDistance = btl::BalanceAccess::GetWarpVerticalDistanceDrawWeapon();
		}
		else
		{
			VerticalDistance = btl::BalanceAccess::GetWarpVerticalDistanceBattle();
		}
	}

	mm::Vec3 CheckPos = WarpCharacter->IsWarp() ? WarpCharacter->PendingWarpPosition : WarpCharacter->Position;
	bool bBattleAir = WarpCharacter->IsBattle() and not WarpCharacter->IsLanding();

	if (bBattleAir)
	{
		CheckPos.Y = GetPositionLandHeight(CheckPos, 0.5f, -1.0f, false);
	}

	bool bInvalidWarp = btl::BattleGlobal::IsInvalidWarp();
	bool bWarpNow = bWarpForce
		or (not bInvalidWarp and WarpElapsed >= btl::BalanceAccess::GetWarpTimeout())
		or (not IsForward() and Flags.Test(btl::CharacterFlag_BuddyWarp))
		or (Flags.Test(btl::CharacterFlag_ModifyMoveLanding) and IsBlade() and ObjId == GfBladeId_Pneuma);

	if (not bWarpNow and WarpStuckElapsed < btl::BalanceAccess::GetWarpStuckThreshold())
	{
		bool bHorizontalWarp = false;

		if (InAction == btl::ActionType_PutOutWeapon)
		{
			if (IsForward())
			{
				if (btl::Character* TargetCharacter = ControlCharacter->GetTargetCharacter())
				{
					if (mm::Vec3::DistanceSqr(TargetCharacter->Position, Position) <= mm::Vec3::DistanceSqr(TargetCharacter->Position, ControlCharacter->Position))
					{
						return false;
					}
				}
			}

			if (not bInvalidWarp and mm::Vec3::DistanceXZ(Position, CheckPos) > btl::BalanceAccess::GetWarpHorizontalDistanceDrawWeapon())
			{
				bHorizontalWarp = true;
			}
		}

		if (not bHorizontalWarp)
		{
			if (bBattleAir)
			{
				if (WarpCharacter->Position.Y - WarpCharacter->GetLandHeight() >= 5.0f
					or (WarpCharacter->FallStartHeight > -FLT_MAX and (WarpCharacter->FallStartHeight - WarpCharacter->Position.Y) >= Parameter->GetCapsuleHeight() * 2.5f))
				{
					return false;
				}
			}

			if (mm::Math::Abs(CheckPos.Y - Position.Y) < VerticalDistance)
			{
				return false;
			}
		}
	}

	OutPosition = CheckPos;
	bOutCameraDir = WarpCharacter->IsControlCharacter();

	if (bWarpNow)
	{
		WarpDelayElapsed = 10.0f;
	}

	return true;
}

void btl::Character::ModifyDirection()
{
	if (IsTurn())
	{
		TurnAnimProc();
	}
	else if (Flags.Test(btl::CharacterFlag_TurnNoAnim))
	{
		bool bDone = true;
		float Angle = btl::Utility::CalcAngle(Direction, TurnDirection, true);
		float AngleAbs = mm::Math::Abs(Angle);

		if (AngleAbs > mm::Math::DegToRad(0.05f))
		{
			float TargetAngle;

			if (Flags.Test(btl::CharacterFlag_TurnInstant))
			{
				TargetAngle = AngleAbs;
			}
			else
			{
				TargetAngle = mm::Math::Clamp(AngleAbs * mm::Math::RateAlpha(1.0f / 3.0f, GetDeltaRealFrame()) / GetDeltaRealFrame(), TurnAngleMin, TurnAngleMax);
				bDone = false;
			}

			AngularVelocity = mm::Math::Min(TargetAngle * GetDeltaFrame(true), AngleAbs);

			if (Angle < 0.0f)
			{
				AngularVelocity = -AngularVelocity;
			}
		}

		Flags.Set(btl::CharacterFlag_TurnNoAnim, not bDone);
		Flags.Clear(btl::CharacterFlag_TurnInstant);
	}
	else
	{
		TurnDirection = Direction;

		if (GfComAsm* AsmComponent = GetAsmComponent())
		{
			LocomotionRotation = AsmComponent->GetLocomotionTransform().Rotation;

			Flags.Set(btl::CharacterFlag_AnimationLocomotionRotation);
		}
	}
}

void btl::Character::ReflectAnimationSpeed(bool bInReset)
{
	float Speed;

	if (bInReset)
	{
		AnimationSpeed = 1.0f;

		Speed = 1.0f;
	}
	else if (IsStop())
	{
		Speed = 0.0f;
	}
	else
	{
		Speed = AnimationSpeed * TimeScale;
	}

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		AsmComponent->SetSpeed(Speed);
	}

	if (Flags.Test(btl::CharacterFlag_WeaponMount))
	{
		if (GfAppendHandles* AppendHandles = GetWeaponAppendHandles())
		{
			for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
			{
				if (GfObj* WeaponObj = GfObjUtil::GetObj(AppendHandles->GetObjHandle(i)))
				{
					GfMsgObjSetAsmPlaybackSpeed* SetAsmPlaybackSpeedMsg = fw::MessageManager::CreateMessage<GfMsgObjSetAsmPlaybackSpeed>(MM_TAG_CALL());

					SetAsmPlaybackSpeedMsg->Speed = Speed;

					fw::MessageManager::Get().Push(GetObj(), WeaponObj, SetAsmPlaybackSpeedMsg, 0.0f);
				}
			}
		}
	}
}

void btl::Character::CheckWeaponDistance(GfObjHandle InTargetObjHandle)
{
	bool bJustDistance = false;

	if (InTargetObjHandle and IsBattle())
	{
		if (uint8 JustRangeMax = Parameter->GetWeaponJustRangeMax())
		{
			btl::Character* Character = this;

			if (not IsForward() and not Parameter->IsDummyBuddy())
			{
				Character = GetBuddyCharacter();
			}

			if (Character)
			{
				if (btl::Utility::CheckInRange(Character->Position, InTargetObjHandle, JustRangeMax, false))
				{
					if (uint8 JustRangeMin = Parameter->GetWeaponJustRangeMin())
					{
						bJustDistance = not btl::Utility::CheckInRange(Character->Position, InTargetObjHandle, JustRangeMin, false);
					}
					else
					{
						bJustDistance = true;
					}
				}
			}
		}
	}

	AttackFlags.Set(btl::AttackFlag_WeaponJustDistance, bJustDistance);
}

bool btl::Character::CheckBattleOpening()
{
	if (bBattleStartOneTimeCheck)
	{
		bBattleStartOneTimeCheck = false;

		return true;
	}
	else
	{
		return false;
	}
}

bool btl::Character::CheckAttackTiming(uint32 InStartIndex, uint32 InEndIndex)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	const btl::ArtsData& ArtsData = GetAttackArtsData();

	if (IsAnimationLoopEnd())
	{
		AttackArtsTimingBitmap.Clear();
		AttackArtsTimingIndex = 0;
	}

	uint32 TimingCount = ArtsData.GetTimingCount();

	if (AttackArtsTimingIndex >= TimingCount)
	{
		return false;
	}

	if (InStartIndex == 0)
	{
		InStartIndex = AttackArtsTimingIndex;
	}

	if (InEndIndex == NO_INDEX)
	{
		InEndIndex = TimingCount - 1;
	}

	float AnimationFrame = GetAnimationFrame();

	bool bSpecialHitFrame = false;

	if (InStartIndex == 0)
	{
		bSpecialHitFrame = AnimSpecialProcType == btl::AnimSpecialProcType_BallThrow and AnimSpecialProcStartFrame >= 1;
	}

	bool bAnyTiming = false;

	for (uint32 i = InStartIndex; i <= InEndIndex; ++i)
	{
		if (not AttackArtsTimingBitmap.Test(i))
		{
			uint32 HitFrame = ArtsData.GetTimingHitFrame(i);

			if (i == 0 and bSpecialHitFrame)
			{
				HitFrame = AnimSpecialProcStartFrame;
			}

			if (HitFrame == btl::ARTS_HIT_FRAME_INVALID or HitFrame > AnimationFrame)
			{
				break;
			}

			AttackTimingProc(GetAttackArtsSlot(), ArtsData, i, HitFrame);

			AttackArtsTimingBitmap.Set(i);
			AttackArtsTimingIndex++;

			bAnyTiming = true;
		}
	}

	return bAnyTiming;
}

btl::AttackPosition btl::Character::CheckAttackPosition(GfObjHandle InTargetObjHandle, bool bInAllowArtsEffect, bool* bOutNoTarget)
{
	if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(InTargetObjHandle))
	{
		if (bOutNoTarget)
		{
			*bOutNoTarget = false;
		}

		if (bInAllowArtsEffect and TargetCharacter->Parameter->GetArtsEffect() == btl::ArtsEffectType_AlwaysBackAttack)
		{
			return btl::AttackPosition_Back;
		}

		mm::Vec3 DirectionToTarget = btl::Utility::NormalizedXZ(Position - TargetCharacter->Position);
		float Angle = btl::Utility::CalcAngle(TargetCharacter->Direction, DirectionToTarget, true);
		float AngleAbs = mm::Math::Abs(Angle);
		float HalfFrontAngle = TargetCharacter->Parameter->GetFrontAngle() * 0.5f;

		if (AngleAbs <= HalfFrontAngle)
		{
			return btl::AttackPosition_Front;
		}
		else if (AngleAbs >= (MM_PI - HalfFrontAngle))
		{
			return btl::AttackPosition_Back;
		}
		else if (Angle >= 0.0f)
		{
			return btl::AttackPosition_Left;
		}
		else
		{
			return btl::AttackPosition_Right;
		}
	}
	else
	{
		if (bOutNoTarget)
		{
			*bOutNoTarget = true;
		}

		return btl::AttackPosition_Front;
	}
}

void btl::Character::CheckHitTarget(mm::InlineVector<GfObjHandle, btl::HIT_TARGET_MAX>& OutHitTargetObjHandles, const btl::ArtsData& InArtsData, GfObjHandle InTargetObjHandle, btl::AttackHandle InAttackHandle, const mm::Vec3* InPosition, const mm::Vec3* InDirection, bool bInBulletMulti)
{
	if (InArtsData.GetArtsType() == GfArtsType_Eat)
	{
		OutHitTargetObjHandles.Add(InTargetObjHandle);

		return;
	}

	btl::ArtsRangeType RangeType = btl::ArtsRangeType_None;
	btl::ArtsTargetType TargetType = InArtsData.GetTargetType();
	float Radius = 0.0f;
	float Length = 0.0f;

	if (btl::BattleGlobal::IsValidAttackRange(InAttackHandle))
	{
		if (not InArtsData.GetBulletId()
			or AttackFlags.Test(btl::AttackFlag_Bullet)
			or btl::BattleGlobal::IsShootBulletAttack(InAttackHandle))
		{
			if (not InArtsData.GetBulletId()
				or not InArtsData.IsBulletMulti()
				or bInBulletMulti)
			{
				float Scale = Parameter->GetScale();

				Scale *= 1.0f + Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyAttackRangeDamageUp);

				Radius = InArtsData.GetRadius() * Scale;
				Length = InArtsData.GetLength() * Scale;
				RangeType = InArtsData.GetRangeType();
			}
		}
	}

	switch (TargetType)
	{
		case btl::ArtsTargetType::ArtsTargetType_Range:
		case btl::ArtsTargetType::ArtsTargetType_RangeBattle:
		case btl::ArtsTargetType::ArtsTargetType_RangeBattleNoMain:
		{
			if (InTargetObjHandle and TargetType != btl::ArtsTargetType::ArtsTargetType_RangeBattleNoMain)
			{
				if (InArtsData.IsNoTarget())
				{
					if (InArtsData.GetBulletId() and InArtsData.IsBulletMulti() and not bInBulletMulti)
					{
						OutHitTargetObjHandles.Add(InTargetObjHandle);
					}
				}
				else
				{
					OutHitTargetObjHandles.Add(InTargetObjHandle);
				}
			}

			if (RangeType)
			{
				mm::Vec3 RangePosition;

				if (InPosition)
				{
					RangePosition = *InPosition;
				}
				else if (RangeType == btl::ArtsRangeType_TargetCircle)
				{
					if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(InTargetObjHandle))
					{
						RangePosition = TargetCharacter->Position;
					}
					else
					{
						RangePosition = Position;
					}
				}
				else
				{
					RangePosition = Position;
				}

				mm::Vec3 TestPosition1;
				mm::Vec3 TestPosition2;
				mm::Vec3 TestDirection;
				float TestRadius;
				bool bTestCapsule;

				if (mm::OneOf(RangeType, btl::ArtsRangeType_Circle, btl::ArtsRangeType_TargetCircle))
				{
					if (Radius <= 0.0f)
					{
						Radius = 0.5f;
					}

					TestPosition1 = RangePosition;
					TestRadius = Radius;
					bTestCapsule = false;
				}
				else
				{
					if (Radius <= 0.0f)
					{
						Radius = 0.5f;
					}

					if (Length <= 0.0f)
					{
						Length = 0.5f;
					}

					if (RangeType == btl::ArtsRangeType_UpDown)
					{
						TestDirection = mm::Vec3::UnitY;
						Length *= 0.5f;
					}
					else
					{
						if (InDirection)
						{
							TestDirection = btl::Utility::NormalizedXZ(*InDirection);
						}
						else
						{
							TestDirection = TurnDirection;
						}

						if (RangeType == btl::ArtsRangeType_Back)
						{
							TestDirection.X = -TestDirection.X;
							TestDirection.Z = -TestDirection.Z;
						}
					}

					mm::Vec3 TestVector = TestDirection * Length;

					if (mm::OneOf(RangeType, btl::ArtsRangeType_FrontBack, btl::ArtsRangeType_UpDown))
					{
						TestPosition1 = RangePosition - TestVector;
					}
					else
					{
						TestPosition1 = RangePosition;
					}

					TestPosition2 = RangePosition + TestVector;
					TestRadius = Radius;
					bTestCapsule = true;
				}

				btl::CharacterListMode CharacterListMode = IsPlayer() ? btl::CharacterListMode_Enemy : btl::CharacterListMode_Player;
				btl::CharacterListSkipFlags CharacterSkipFlags = btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Self;

				if (mm::OneOf(TargetType, btl::ArtsTargetType::ArtsTargetType_RangeBattle, btl::ArtsTargetType::ArtsTargetType_RangeBattleNoMain))
				{
					CharacterSkipFlags |= btl::CharacterListSkipFlag_NotBattle;
				}

				btl::CharacterManager::ForEachCharacter(
					InTargetObjHandle,
					CharacterListMode,
					CharacterSkipFlags,
					[&](btl::Character* IterCharacter)
				{
					if (IterCharacter->GetParameter()->IsInvalidTarget())
					{
						return false;
					}

					mm::Vec3 IterCapsuleBottom = IterCharacter->GetPosition();
					mm::Vec3 IterCapsuleTop = IterCapsuleBottom + mm::Vec3(0.0f, IterCharacter->GetParameter()->GetCapsuleHeight(), 0.0f);
					float IterCapsuleRadius = IterCharacter->GetParameter()->GetRadius() * 0.8f;

					if (bTestCapsule)
					{
						if (not mm::Math::TestCapsuleCapsule(IterCapsuleBottom, IterCapsuleTop, IterCapsuleRadius, TestPosition1, TestPosition2, TestRadius))
						{
							return false;
						}

						mm::Vec3 AngleCheckPosition = IterCapsuleBottom;
						float AngleCheckRadius = IterCharacter->GetParameter()->GetRadius() * 0.7f;

						for (uint32 i = 0; i < 2; ++i)
						{
							mm::Vec3 AngleCheckDirection1;
							mm::Vec3 AngleCheckDirection2;

							if (i == 0)
							{
								AngleCheckDirection1 = TestDirection;
								AngleCheckDirection2 = AngleCheckPosition + (AngleCheckDirection1 * AngleCheckRadius) - TestPosition1;
							}
							else
							{
								AngleCheckDirection1 = -TestDirection;
								AngleCheckDirection2 = AngleCheckPosition + (AngleCheckDirection1 * AngleCheckRadius) - TestPosition2;
							}

							btl::Utility::Normalize(AngleCheckDirection2);

							if (btl::Utility::CalcAngle(AngleCheckDirection1, AngleCheckDirection2, false) < MM_HALF_PI)
							{
								return false;
							}
						}
					}
					else
					{
						if (not mm::Math::TestCapsuleSphere(IterCapsuleBottom, IterCapsuleTop, IterCapsuleRadius, TestPosition1, TestRadius))
						{
							return false;
						}
					}

					OutHitTargetObjHandles.Add(IterCharacter->GetObjHandle());

					return OutHitTargetObjHandles.IsFull();
				});
			}

			break;
		}
		case btl::ArtsTargetType_Forward:
		{
			GfObjHandle ForwardObjHandle = IsForward() ? ObjHandle : GetBuddyObjHandle();

			if (ForwardObjHandle)
			{
				OutHitTargetObjHandles.Add(ForwardObjHandle);
			}

			break;
		}
		case btl::ArtsTargetType_Party:
		{
			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				if (IterCharacter->IsPlayer() or not IterCharacter->IsBattle())
				{
					if (not OutHitTargetObjHandles.IsFull())
					{
						OutHitTargetObjHandles.Add(IterCharacter->ObjHandle);
					}
				}

				return false;
			});

			break;
		}
	}
}

bool btl::Character::IsInAttackRange(uint32 InSlotIndex, float* OutRange)
{
	if (OutRange)
	{
		*OutRange = 0.0f;
	}

	btl::Character* TargetCharacter = GetTargetCharacter();

	if (not TargetCharacter)
	{
		return false;
	}

	if (TargetCharacter->IsDead())
	{
		return false;
	}

	if (InSlotIndex == NO_INDEX)
	{
		if (Action == btl::ActionType_Attack and bCancelComboEnable and AutoAttackIndex < btl::AUTO_ATTACK_MAX - 1)
		{
			InSlotIndex = AutoAttackIndex + 1;
		}
		else
		{
			InSlotIndex = 0;
		}
	}

	const btl::ArtsData& ArtsData = GetArtsSlotData(InSlotIndex, true);

	if (not ArtsData.IsValid())
	{
		return false;
	}

	float Distance = GetArtsAttackDistance(ArtsData);

	if (OutRange)
	{
		*OutRange = Distance;
	}

	return btl::Utility::CheckInRange(Position, TargetCharacter, Distance, IsOverlapVert(TargetCharacter));
}

bool btl::Character::IsOverlapVert(btl::Character* InCharacter) const
{
	float Bottom1 = Position.Y;
	float Top1 = Bottom1 + Parameter->GetCapsuleHeight();
	float Bottom2 = InCharacter->Position.Y;
	float Top2 = Bottom2 + InCharacter->Parameter->GetCapsuleHeight();

	if (mm::Math::IsWithin(Bottom1, Bottom2, Top2))
	{
		return true;
	}

	if (mm::Math::IsWithin(Top2, Bottom1, Top1))
	{
		return true;
	}

	if (mm::Math::IsWithin(Bottom2, Bottom1, Top1))
	{
		return true;
	}

	if (mm::Math::IsWithin(Top1, Bottom2, Top2))
	{
		return true;
	}

	return false;
}

void btl::Character::LandingProc(bool bInAllowBounce, bool bInAlwaysBounce)
{
	if (StrikeMass > 0.0f)
	{
		float FallDistance = FallStartHeight - Position.Y;
		float StrikeForce = StrikeMass * FallDistance;

		if (FallDistance > 0.0f and StrikeForce >= 1.0f)
		{
			if (uint32 StrikeDamage = mm::Math::Trunc(StrikeForce * 0.2f * Parameter->GetMaxHp()))
			{
				btl::NotifyDirectDamageData DirectDamageData;

				DirectDamageData.Type = btl::DirectDamageType_Strike;
				DirectDamageData.Damage = StrikeDamage;

				NotifyDirectDamage(DirectDamageData);
			}
		}

		FallStartHeight = -FLT_MAX;
	}

	if (LandingSeCooldown == 0 and ExternalForce.Y < -2.0f and BounceCount < BounceMax)
	{
		bool bPlaySe = false;

		switch (Animation)
		{
			case btl::AnimationType_DownStart:
			case btl::AnimationType_DownFall:
			case btl::AnimationType_Bounce:
			case btl::AnimationType_Down:
			case btl::AnimationType_Rise:
				bPlaySe = true;
				break;
		}

		if (bPlaySe)
		{
			uint32 SeIndex = 0;

			switch (Parameter->GetSize())
			{
				case GfCharSize_S:
					SeIndex = btl::CommonSystemSe_LandingS;
					break;
				case GfCharSize_M:
					SeIndex = btl::CommonSystemSe_LandingM;
					break;
				case GfCharSize_L:
					SeIndex = btl::CommonSystemSe_LandingL;
					break;
				case GfCharSize_LL:
					SeIndex = btl::CommonSystemSe_LandingLL;
					break;
				default:
					break;
			}

			if (SeIndex != 0)
			{
				if (btl::Utility::IsInWater(Position, 5.0f))
				{
					SeIndex++;
				}

				PlaySe(btl::SeType_CommonSystem, SeIndex, nullptr, false);
			}

			LandingSeCooldown = 20000;
		}
	}

	if (ExternalForce.X != 0.0f)
	{
		if (mm::Math::Abs(ExternalForce.X * 0.7f) <= 0.001f)
		{
			ExternalForce.X = 0.0f;
		}
		else
		{
			ExternalForce.X = ExternalForce.X * 0.7f;
		}
	}

	if (ExternalForce.Z != 0.0f)
	{
		if (mm::Math::Abs(ExternalForce.Z * 0.7f) <= 0.001f)
		{
			ExternalForce.Z = 0.0f;
		}
		else
		{
			ExternalForce.Z = ExternalForce.Z * 0.7f;
		}
	}

	bool bBounce = false;

	if (bInAllowBounce)
	{
		if (bInAlwaysBounce)
		{
			bBounce = true;
		}
		else
		{
			if (not Flags.Test(btl::CharacterFlag_Floating) and not btl::Utility::IsInWater(Position, 5.0f))
			{
				switch (Animation)
				{
					case btl::AnimationType_DownFall:
					case btl::AnimationType_Bounce:
					case btl::AnimationType_Down:
						bBounce = true;
						break;
				}
			}
		}
	}

	if (bBounce)
	{
		float BounceSpeed = 0.0f;

		if (LandHeightSpForce == FLT_MAX and BounceCount < BounceMax)
		{
			BounceCount++;

			BounceSpeed = BounceForce * mm::Math::Abs(ExternalForce.Y);
		}

		if (BounceSpeed > 1.0f)
		{
			float BlowStrengthHorz;
			float BlowStrengthVert;

			GetReactionBlowParam(btl::ReactionType_Blow, IsDead() ? 3 : 5, BlowStrengthHorz, BlowStrengthVert);

			ExternalForce.Y = mm::Math::Min(BounceSpeed, BlowStrengthVert);
		}
		else
		{
			ExternalForce.Y = 0.0f;
		}

		GravityStrength = 1.0f;
		Flags.Set(btl::CharacterFlag_Bounce);
	}
	else
	{
		ExternalForce = mm::Vec3::Zero;
	}

	StrikeDamageProc();

	if (ExternalForce.Y == 0.0f)
	{
		GravityStrength = 1.0f;
	}

	BounceForce = btl::DEFAULT_BOUNCE_FORCE;
}

void btl::Character::StrikeDamageProc()
{
	const btl::FightComboData& FightCombo = Parameter->GetFightCombo();

	if (FightCombo.Type != btl::FightComboType_Smash)
	{
		return;
	}

	if (FightCombo.AttackHandle)
	{
		uint32 AttackDamage = btl::BattleGlobal::GetAttackDamage(FightCombo.AttackHandle);
		btl::Character* AttackerCharacter = btl::CharacterManager::GetCharacter(FightCombo.AttackerHandle);
		btl::NotifyDirectDamageData DirectDamageData;

		DirectDamageData.Type = btl::DirectDamageType_Strike;
		DirectDamageData.Damage = mm::Math::Max(mm::Math::Round(AttackDamage * (FightCombo.DamageBonus / 100.0f)), 1);
		DirectDamageData.SourceCharacter = AttackerCharacter;

		NotifyDirectDamage(DirectDamageData);

		if (AttackerCharacter)
		{
			AttackerCharacter->NotifyTalkTrigger(btl::TalkTriggerType_Praise);
		}
	}

	DropHealPotion(btl::DropHealPotionType_Strike);
	DropItem(btl::DropItemType_Strike);

	Parameter->ClearFightCombo();

	if (not IsPlayer())
	{
		btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_Attack, 1, 0);
	}
}

float btl::Character::GetPositionLandHeight(const mm::Vec3& InPosition, float InRange, float InFallbackRange, bool bInValid)
{
	float LandHeight;

	if (GetFightComboType() == btl::FightComboType_Smash or Flags.Test(btl::CharacterFlag_FlyEnable))
	{
		float WaterHeight = btl::Utility::GetLandHeight(InPosition, InRange, true, bInValid) - 0.05f;
		float GroundHeight = btl::Utility::GetLandHeight(InPosition, InRange, false, bInValid);

		LandHeight = mm::Math::Max(GroundHeight, WaterHeight);
	}
	else if ((IsBlade() and btl::BladeArtsManager::IsRegister(ObjHandle))
		or btl::SpAttackManager::IsRegister(ObjHandle)
		or (IsBlade() and ObjId == GfBladeId_Pneuma))
	{
		float WaterHeight = btl::Utility::GetLandHeight(InPosition, InRange, true, bInValid) - Parameter->GetChestHeight();
		float GroundHeight = btl::Utility::GetLandHeight(InPosition, InRange, false, bInValid);

		LandHeight = mm::Math::Max(GroundHeight, WaterHeight);
	}
	else if (Flags.Test(btl::CharacterFlag_Floating))
	{
		float WaterHeight = btl::Utility::GetLandHeight(InPosition + mm::Vec3(0.0f, Parameter->GetChestHeight(), 0.0f), InRange, true, bInValid);
		mm::Vec3 FloatPosition = mm::Vec3(InPosition.X, WaterHeight - Parameter->GetChestHeight(), InPosition.Z);
		float GroundHeight = btl::Utility::GetLandHeight(FloatPosition, InRange, false, bInValid);

		if (FloatPosition.Y >= GroundHeight)
		{
			LandHeight = FloatPosition.Y;
		}
		else
		{
			LandHeight = InPosition.Y - btl::INVALID_POSITION;
		}
	}
	else
	{
		LandHeight = btl::Utility::GetLandHeight(InPosition, InRange, false, bInValid);
	}

	if (InFallbackRange >= 0.0f and not btl::Utility::IsValidLandHeight(InPosition, LandHeight))
	{
		LandHeight = GetPositionLandHeight(InPosition, InFallbackRange, -1.0f, bInValid);
	}

	if (LandHeightSpForce != FLT_MAX)
	{
		LandHeight = mm::Math::Max(LandHeight, LandHeightSpForce);
	}
	else if (IsInvalidDead(true))
	{
		if (const GfEnvKillInfo* KillInfo = GetEnvironmentSensor().GetKillInfo())
		{
			LandHeight = mm::Math::Max(LandHeight, KillInfo->Position.Y + 1.5f);
		}
	}

	return LandHeight;
}

float btl::Character::GetLandHeight()
{
	if (LandHeightCached != FLT_MAX)
	{
		return LandHeightCached;
	}

	bool bFly = GetFightComboType() == btl::FightComboType_Smash or Flags.Test(btl::CharacterFlag_FlyEnable);
	bool bSpAttack = (IsBlade() and btl::BladeArtsManager::IsRegister(ObjHandle)) or btl::SpAttackManager::IsRegister(ObjHandle);
	const GfEnvSensor& EnvSensor = GetEnvironmentSensor();
	float GroundHeight;
	float WaterHeight;
	float LandHeight;

	if (bFly or bSpAttack or (IsBlade() and ObjId == GfBladeId_Pneuma))
	{
		if (const GfEnvGroundInfo* GroundInfo = EnvSensor.GetGroundInfo())
		{
			GroundHeight = GroundInfo->Position.Y;
		}
		else
		{
			GroundHeight = btl::Utility::GetLandHeight(Position, 0.5f, false, false);
		}

		if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
		{
			WaterHeight = WaterInfo->Height;
		}
		else
		{
			float Range = Parameter->GetCapsuleHeight() + 1.0f;

			if (bSpAttack)
			{
				Range += mm::Math::Max(ActionStartPosition.Y - Position.Y, 0.0f);
			}

			WaterHeight = btl::Utility::GetLandHeight(Position, Range, true, false);
		}

		if (bFly)
		{
			WaterHeight -= 0.05f;
		}
		else
		{
			WaterHeight -= Parameter->GetChestHeight();
		}

		LandHeight = mm::Math::Max(GroundHeight, WaterHeight);
	}
	else
	{
		if (Flags.Test(btl::CharacterFlag_Floating))
		{
			if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
			{
				LandHeight = WaterInfo->Height;
			}
			else
			{
				float Range = Parameter->GetCapsuleHeight() + 1.0f;

				LandHeight = btl::Utility::GetLandHeight(Position, Range, true, false);
			}

			LandHeight -= Parameter->GetChestHeight();

			if (const GfEnvGroundInfo* GroundInfo = EnvSensor.GetGroundInfo())
			{
				LandHeight = mm::Math::Max(LandHeight, GroundInfo->Position.Y);
			}
		}
		else
		{
			if (const GfEnvGroundInfo* GroundInfo = EnvSensor.GetGroundInfo())
			{
				LandHeight = GroundInfo->Position.Y;

				if (const GfEnvKillInfo* KillInfo = EnvSensor.GetKillInfo())
				{
					if (LandHeight == KillInfo->Position.Y)
					{
						LandHeight = btl::Utility::GetLandHeight(Position, 0.5f, false, false);
					}
				}
			}
			else
			{
				LandHeight = btl::Utility::GetLandHeight(Position, 0.5f, false, false);
			}
		}
	}

	if (LandHeightMin != FLT_MAX)
	{
		LandHeight = mm::Math::Max(LandHeight, LandHeightMin);
	}

	LandHeightCached = LandHeight;

	return LandHeight;
}

float btl::Character::GetFallStartHeight()
{
	return FallStartHeight;
}

bool btl::Character::CheckValidPosition(btl::CheckPositionParams& InParams)
{
	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();

	if (not ColliderComponent)
	{
		return false;
	}

	fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

	if (not ColiObj)
	{
		return false;
	}

	bool bCollisionChar = ColiObj->TestState(fw::ColiObjState_CollisionChar);

	if (bCollisionChar)
	{
		ColiObj->SetState(fw::ColiObjState_CollisionChar, false);
	}

	MM_SCOPE_EXIT([&]()
	{
		if (bCollisionChar)
		{
			ColiObj->SetState(fw::ColiObjState_CollisionChar, true);
		}
	});

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams LineQueryParams;

	LineQueryParams.Type = fw::ColiQueryType_Check;
	LineQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	LineQueryParams.MaterialFlags = fw::ColiMaterialFlag_Climb | fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Move | fw::ColiMaterialFlag_Ladder | fw::ColiMaterialFlag_Solid;

	fw::ColiQueryParams CapsuleQueryParams;

	CapsuleQueryParams.Type = fw::ColiQueryType_Check;
	CapsuleQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar;
	CapsuleQueryParams.MaterialFlags = ~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Obstacle);

	float TestHeight = InParams.bEndHeight ? InParams.EndPosition.Y : InParams.StartPosition.Y;
	float TestHeightOffset = Parameter->GetCapsuleHeight();
	float FloatHeight = Parameter->GetChestHeight() - 0.05f;
	mm::Vec3 LineTestEnd = InParams.EndPosition + mm::Vec3(0.0f, TestHeightOffset, 0.0f);
	float CapsuleRadius = Parameter->GetRadius() + mm::Math::Min(Parameter->GetRadius() * 0.3f, 0.5f);
	float CapsuleHeightOffset = (CapsuleRadius * 1.5f) + 0.01f;
	bool bInsideBattleLock = false;

	if (GfGameInsideBattleLock::IsActive())
	{
		bInsideBattleLock = Flags.Test(btl::CharacterFlag_InsideBattleLock);
	}

	auto TestQuery = [&](const mm::Vec3& InPosition, float InRange) -> bool
	{
		mm::Vec3 TestPosition = InPosition;
		float Range = mm::Math::Max(InRange, InParams.RangeMin);
		float LandHeight = GetPositionLandHeight(TestPosition, Range, -1.0f, InParams.bValidLandPosition);

		if (not btl::Utility::IsValidLandHeight(TestPosition, LandHeight))
		{
			return false;
		}

		if (mm::Math::Abs(TestHeight - LandHeight) >= InParams.LandDistanceMax)
		{
			return false;
		}

		mm::Vec3 LineTestStart = TestPosition;

		LineTestStart.Y = LandHeight + TestHeightOffset;

		if (fw::ColiQuery::TestLineChar(QueryResult, LineTestStart, LineTestEnd, LineQueryParams))
		{
			return false;
		}

		mm::Vec3 CapsuleTestStart = TestPosition;

		CapsuleTestStart.Y = LandHeight + CapsuleHeightOffset;

		mm::Vec3 CapsuleTestEnd = TestPosition;

		CapsuleTestEnd.Y = LandHeight + TestHeightOffset + CapsuleHeightOffset;

		if (fw::ColiQuery::TestCapsuleChar(QueryResult, CapsuleTestStart, CapsuleTestEnd, CapsuleRadius, CapsuleQueryParams))
		{
			return false;
		}

		if (not Flags.Test(btl::CharacterFlag_Floating))
		{
			if (LandHeight <= (btl::Utility::GetLandHeight(TestPosition, (Range + TestHeightOffset) + 3.0f, true, false) - FloatHeight))
			{
				return false;
			}
		}

		if (bInsideBattleLock)
		{
			TestPosition.Y = LandHeight;

			if (not GfGameInsideBattleLock::IsInside(TestPosition))
			{
				return false;
			}
		}

		InParams.ValidPosition = TestPosition;
		InParams.ValidPosition.Y = LandHeight;

		return true;
	};

	if (InParams.bTestStart)
	{
		if (TestQuery(InParams.StartPosition, 0.0f))
		{
			return true;
		}
	}

	float AngleStep;

	if (InParams.AngleStepCount > 0)
	{
		AngleStep = mm::Math::DegToRad(360.0f / InParams.AngleStepCount);
	}
	else
	{
		AngleStep = 0.0f;
	}

	if (InParams.bDepthFirstSearch)
	{
		mm::Vec3 SideDirection = btl::Utility::GetCrossDirection(InParams.Direction, true);
		float TestAngle = 0.0f;

		for (uint32 i = 0; i < InParams.AngleStepCount; ++i)
		{
			mm::Vec3 TestDirection = InParams.Direction;

			if (i != 0)
			{
				float SideAngle;

				if (mm::Math::Odd(i))
				{
					SideAngle = TestAngle;
				}
				else
				{
					SideAngle = -TestAngle;
				}

				btl::Utility::TurnDirectionAngle(TestDirection, SideDirection, SideAngle, true);
			}

			float TestDistance = InParams.DistanceStart;

			for (uint32 j = 0; j < InParams.DistanceStepCount; ++j)
			{
				mm::Vec3 TestPosition = InParams.StartPosition + TestDirection * TestDistance;

				if (TestQuery(TestPosition, TestDistance))
				{
					return true;
				}

				TestDistance += InParams.DistanceStep;
			}

			if (mm::Math::Even(i))
			{
				TestAngle += AngleStep;
			}
		}
	}
	else
	{
		float TestDistance = InParams.DistanceStart;

		for (uint32 i = 0; i < InParams.DistanceStepCount; ++i)
		{
			float TestAngle = 0.0f;

			for (uint32 j = 0; j < InParams.AngleStepCount; ++j)
			{
				mm::Vec2 Rotation = mm::Vec2::RotateCW(mm::Vec2::UnitX, TestAngle);
				mm::Vec3 TestPosition = InParams.StartPosition + mm::Vec3(Rotation.X, 0.0f, Rotation.Y) * TestDistance;

				if (TestQuery(TestPosition, TestDistance))
				{
					return true;
				}

				TestAngle += AngleStep;
			}

			TestDistance += InParams.DistanceStep;
		}
	}

	return false;
}

float btl::Character::GetArtsAttackDistance(const btl::ArtsData& InArtsData) const
{
	float Distance = InArtsData.GetDistance();

	if (InArtsData.GetWeaponTypeId() == GfWeaponTypeId_EtherCannon)
	{
		Distance += GetEnhanceRate(btl::EnhanceType_EtherCannonRangeUp, nullptr, false);
	}

	return Distance * Parameter->GetScale();
}

uint32 btl::Character::IsActBladeArts(uint32 InSlotIndex, bool bInChainAttack)
{
	if (btl::Utility::IsDummyBlade(ObjHandle))
	{
		return NO_INDEX;
	}

	if (not IsBattle())
	{
		return NO_INDEX;
	}

	if (not bInChainAttack and IsControlCharacter() and btl::UIManager::IsRescueUI())
	{
		return NO_INDEX;
	}

	if (not IsForward() and not GetBuddyCharacter())
	{
		return NO_INDEX;
	}

	if (ActionReactionType != btl::ReactionType_None)
	{
		return NO_INDEX;
	}

	if (btl::SpAttackManager::IsRegister(ObjHandle) or btl::SpAttackManager::IsRegister(GetBuddyObjHandle()))
	{
		return NO_INDEX;
	}

	if (btl::BladeArtsManager::IsRegister(ObjHandle) or btl::BladeArtsManager::IsRegister(GetBuddyObjHandle()))
	{
		return NO_INDEX;
	}

	if (btl::BladeChangeManager::IsRegister(GetBuddyObjHandle())
		and (BladeActionType == btl::BladeActionType_Change or not btl::BladeChangeManager::IsReceiveLater(ObjHandle)))
	{
		return NO_INDEX;
	}

	if (IsAction(btl::ActionType_MindEye) or IsAction(btl::ActionType_OCG))
	{
		return NO_INDEX;
	}

	if (IsRescue())
	{
		return NO_INDEX;
	}

	if (IsPlayer())
	{
		if (GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent())
		{
			if (PropertyComponent->IsOnSlide())
			{
				return NO_INDEX;
			}
		}
	}

	if (InSlotIndex == NO_INDEX)
	{
		for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
		{
			const btl::ArtsSlotData& ArtsSlot = GetArtsSlot(i);

			if (ArtsSlot.IsValid() and (bInChainAttack or ArtsSlot.IsRecastReady()))
			{
				InSlotIndex = i;
			}
			else
			{
				break;
			}
		}
	}

	if (InSlotIndex == NO_INDEX)
	{
		return NO_INDEX;
	}

	if (IsBuff(btl::BuffType_ShackleDriver))
	{
		return NO_INDEX;
	}

	if (IsBuff(btl::BuffType_ShackleBlade))
	{
		return NO_INDEX;
	}

	if (IsHanaBusterReboot())
	{
		return NO_INDEX;
	}

	btl::ArtsDisableReasons ArtsDisableReason = IsEnableArts(InSlotIndex, true, TargetObjHandle);

	if (btl::ChainAttackManager::IsFullBurst())
	{
		ArtsDisableReason.Clear(btl::ArtsDisableReason_RecastNotReady);
		ArtsDisableReason.Clear(btl::ArtsDisableReason_OutOfRange);
	}

	if (bInChainAttack)
	{
		ArtsDisableReason.Clear(btl::ArtsDisableReason_RecastNotReady);
		ArtsDisableReason.Clear(btl::ArtsDisableReason_OutOfRange);
		ArtsDisableReason.Clear(btl::ArtsDisableReason_TargetDead);
	}

	if (ArtsDisableReason)
	{
		return NO_INDEX;
	}

	return InSlotIndex;
}

btl::ArtsDisableReasons btl::Character::IsEnableArts(uint32 InSlotIndex, bool bInIgnorePermit, GfObjHandle InTargetObjHandle)
{
	btl::ArtsDisableReasons Result;
	bool bNeedArtsPermit = false;
	bool bArtsPermit = false;

	if (not bInIgnorePermit and IsPlayer() and IsBlade())
	{
		if (btl::GroupData* Group = GetGroup())
		{
			if (Group->IsNeedArtsPermit())
			{
				bNeedArtsPermit = true;

				if (ObjHandle == btl::BattleGlobal::GetPartyLeaderObjHandle() or GetBuddyObjHandle() == btl::BattleGlobal::GetPartyLeaderObjHandle())
				{
					bArtsPermit = not Group->IsArtsPermit();
				}
				else
				{
					bArtsPermit = Group->IsArtsPermit();
				}
			}
		}
	}

	if (ActionReactionType != btl::ReactionType_None)
	{
		Result.Set(btl::ArtsDisableReason_Reaction);
	}

	if (IsShackle())
	{
		Result.Set(btl::ArtsDisableReason_Shackle);
	}

	bool bValidState = false;

	switch (Action)
	{
		case btl::ActionType_Idle:
		case btl::ActionType_Move:
		case btl::ActionType_KizunaMax:
		case btl::ActionType_Support:
		case btl::ActionType_BladeGuard:
		{
			bValidState = true;

			break;
		}
		case btl::ActionType_PutOutWeapon:
		{
			if (IsPlayer() and bCancelComboEnable)
			{
				bValidState = true;
			}

			break;
		}
		case btl::ActionType_Attack:
		{
			if (not IsPlayer())
			{
				bValidState = true;
			}
			else if (bCancelComboEnable)
			{
				bValidState = true;
			}
			else if (not btl::BattleGlobal::IsPlayerAutoOperate() and IsControlCharacter())
			{
				bValidState = true;
			}

			break;
		}
		case btl::ActionType_Arts:
		{
			if (ActionFlags.Test(btl::ActionFlag_PermitArts))
			{
				break;
			}

			if (bInIgnorePermit)
			{
				bValidState = true;
			}
			else if (bCancelComboEnable and AttackFlags.Test(btl::AttackFlag_ArtsCancelCombo))
			{
				bValidState = true;
			}
			else if (bArtsPermit and not IsControlCharacter())
			{
				bValidState = true;
			}
			else
			{
				Result.Set(btl::ArtsDisableReason_PartyArtsBusy);
			}

			break;
		}
		case btl::ActionType_BladeChange:
		{
			if (IsBlade())
			{
				if (bCancelComboEnable)
				{
					bValidState = true;
				}
			}
			else  if (btl::Character* BladeCharacter = GetBuddyCharacterNoDummy())
			{
				if (BladeCharacter->Action == btl::ActionType_BladeChange)
				{
					if (bCancelComboEnable)
					{
						bValidState = true;
					}
				}
				else
				{
					if (BladeCharacter->BladeActionType != btl::BladeActionType_Change)
					{
						bValidState = true;
					}
				}
			}

			break;
		}
	}

	if (not bValidState)
	{
		Result.Set(btl::ArtsDisableReason_InvalidState);
	}

	if (bValidState)
	{
		const btl::ArtsSlotData& ArtsSlot = GetArtsSlot(InSlotIndex);

		if (not ArtsSlot.IsValid())
		{
			return btl::ArtsDisableReason_InvalidArt;
		}

		const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

		if (Action == btl::ActionType_PutOutWeapon and not ArtsData.IsArt())
		{
			Result.Set(btl::ArtsDisableReason_InvalidState);

			return Result;
		}

		GfObjHandle ArtsTargetObjHandle = InTargetObjHandle;

		if (InTargetObjHandle)
		{
			ArtsTargetObjHandle = InTargetObjHandle;
		}
		else
		{
			if (ArtsData.GetArtsType() == GfArtsType_Eat)
			{
				float EatRange = GetArtsAttackDistance(ArtsData);

				ArtsTargetObjHandle = btl::AIUtility::GetCharacterObjHandle(btl::AIUtility::GetEatTargetCharacterId(ObjHandle, EatRange));
			}
			else
			{
				ArtsTargetObjHandle = TargetObjHandle;
			}

			if (not ArtsTargetObjHandle)
			{
				return btl::ArtsDisableReason_InvalidTarget;
			}
		}

		if (AttackTargetObjHandle and ArtsTargetObjHandle != AttackTargetObjHandle)
		{
			return btl::ArtsDisableReason_AttackTargetMismatch;
		}

		btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(ArtsTargetObjHandle);

		if (not TargetCharacter)
		{
			return btl::ArtsDisableReason_InvalidTarget;
		}

		if (TargetCharacter->IsDead())
		{
			return btl::ArtsDisableReason_TargetDead;
		}

		if (bNeedArtsPermit and not bArtsPermit)
		{
			Result.Set(btl::ArtsDisableReason_NoPermit);
		}

		if (not ArtsSlot.IsRecastReady())
		{
			Result.Set(btl::ArtsDisableReason_RecastNotReady);
		}

		if (ArtsData.GetTargetType() != btl::ArtsTargetType_Forward and not ArtsData.IsNoTarget() and not btl::ChainAttackManager::IsProc(false))
		{
			float AttackDistance = GetArtsAttackDistance(ArtsData);
			mm::Vec3 AttackPosition;

			if (IsForward() or not btl::Utility::GetObjectPosition(GetBuddyObjHandle(), AttackPosition))
			{
				AttackPosition = Position;
			}

			if (not btl::Utility::CheckInRange(AttackPosition, ArtsTargetObjHandle, AttackDistance, IsOverlapVert(TargetCharacter)))
			{
				Result.Set(btl::ArtsDisableReason_OutOfRange);
			}
		}

		if (not IsEnableArtsHeight(ArtsData.GetType() == btl::ArtsDataType_SpAttack))
		{
			Result.Set(btl::ArtsDisableReason_InvalidHeight);
		}
	}

	return Result;
}

bool btl::Character::IsEnableArtsHeight(bool bInCheckBuddy)
{
	mm::InlineVector<btl::Character*, 2> Characters;

	Characters.Add(this);

	if (bInCheckBuddy)
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			Characters.Add(BuddyCharacter);
		}
	}

	for (btl::Character* Character : Characters)
	{
		if (not Character->Flags.Test(btl::CharacterFlag_Landing) and not Character->Flags.Test(btl::CharacterFlag_Flying))
		{
			float LandHeight = Character->GetLandHeight();

			if ((Character->Position.Y - 3.0f) > LandHeight)
			{
				return false;
			}

			if (const GfEnvWaterInfo* WaterInfo = Character->GetEnvironmentSensor().GetWaterInfo())
			{
				if (WaterInfo->Height > LandHeight and (WaterInfo->Height - Character->Parameter->GetChestHeight()) >= LandHeight)
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool btl::Character::IsEnableRecastSpAttack()
{
	if (not IsBlade())
	{
		return false;
	}

	btl::ArtsSlotData& ArtsSlot = GetArtsSlot(btl::ARTS_SLOT_BLADE_SP_ATTACK);

	if (not ArtsSlot.IsValid())
	{
		return false;
	}

	if (ArtsSlot.IsRecastLock())
	{
		return false;
	}

	if (IsPlayer() and not IsControlCharacterGroup())
	{
		return false;
	}

	if (btl::BladeChangeManager::IsRegister(ObjHandle))
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(true))
	{
		return false;
	}

	if (ObjId == GfBladeId_Pneuma)
	{
		if (not btl::Utility::IsSatisfyCondition(btl::ConditionType_PneumaSpAttack))
		{
			return false;
		}
	}
	else if (ObjId == GfBladeId_Hikari)
	{
		if (not btl::BattleGlobal::IsHikariSpAttackEnable() and not IsControlCharacterGroup())
		{
			return false;
		}
	}

	if (not IsKizunaMax())
	{
		return false;
	}

	if (not IsKizunaLink())
	{
		return false;
	}

	return true;
}

bool btl::Character::CheckInvalidBladeArts()
{
	if (ObjId != GfBladeId_Hikari)
	{
		return false;
	}

	btl::GroupData* Group = GetGroup();

	if (not Group
		or Group->GetArtsSlotIndex() != btl::ARTS_SLOT_BLADE_SP_ATTACK
		or btl::BattleGlobal::IsHikariSpAttackEnable()
		or not IsControlCharacterGroup())
	{
		return false;
	}

	btl::ArtsSlotData& ArtsSlot = GetArtsSlot(btl::ARTS_SLOT_BLADE_SP_ATTACK);

	if (not ArtsSlot.IsValid())
	{
		return false;
	}

	ArtsSlot.ResetRecast(false);

	NotifyTalkTrigger(btl::TalkTriggerType_InvalidArts);

	return true;
}

bool btl::Character::StartArts(uint32 InSlotIndex, bool bInRangeMove, bool bInAI)
{
	btl::ArtsDisableReasons ArtsDisableReason = IsEnableArts(InSlotIndex, false, GfObjHandle());

	if (bInAI)
	{
		ArtsDisableReason.Clear(btl::ArtsDisableReason_RecastNotReady);
		ArtsDisableReason.Clear(btl::ArtsDisableReason_OutOfRange);
		ArtsDisableReason.Clear(btl::ArtsDisableReason_AttackTargetMismatch);
		ArtsDisableReason.Clear(btl::ArtsDisableReason_NoPermit);

		if (ArtsDisableReason)
		{
			return false;
		}
	}
	else
	{
		if (bInRangeMove and ArtsDisableReason.Test(btl::ArtsDisableReason_OutOfRange))
		{
			mm::Vec3 TargetDirection;

			if (GetTargetDirection(TargetDirection, true, true))
			{
				if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
				{
					InitializeMoveDirRateCommand(*Command, TargetDirection, 1.0f, false);

					const btl::ArtsData& ArtsData = GetArtsSlotData(InSlotIndex);
					float Distance = GetArtsAttackDistance(ArtsData);

					btl::AIMoveGoalParams MoveGoalParams;

					MoveGoalParams.ActionType = btl::ActionType_Arts;
					MoveGoalParams.ActionParam = InSlotIndex;
					MoveGoalParams.ObjHandle = TargetObjHandle;
					MoveGoalParams.Direction = mm::Vec3::UnitZ;
					MoveGoalParams.Range = Distance;
					MoveGoalParams.Duration = 3.5f;
					MoveGoalParams.bLockTarget = true;

					SetAIMoveGoal(MoveGoalParams);

					return true;
				}
			}
		}

		if (ArtsDisableReason)
		{
			return false;
		}
	}

	SetAction(btl::ActionType_Arts, true, InSlotIndex);

	return true;
}

bool btl::Character::StartBladeArts(uint32 InSlotIndex, bool bInChainAttack, bool bInChainAttackBladeChange)
{
	if (not IsDriver())
	{
		return false;
	}

	if (not bInChainAttackBladeChange and ActionFlags.Test(btl::ActionFlag_PermitArts))
	{
		return false;
	}

	if (not IsBattle())
	{
		return false;
	}

	if (InSlotIndex == NO_INDEX)
	{
		if (btl::GroupData* Group = GetGroup())
		{
			InSlotIndex = Group->GetArtsSlotIndex();
		}

		if (InSlotIndex == NO_INDEX)
		{
			return false;
		}
	}

	GfObjHandle BladeObjHandle = GetBuddyObjHandle();

	if (btl::Utility::IsDummyBlade(BladeObjHandle))
	{
		return false;
	}

	if (InSlotIndex == btl::ARTS_SLOT_BLADE_SP_ATTACK)
	{
		const btl::ArtsData& ArtsData = GetArtsSlotData(btl::ARTS_SLOT_BLADE_SP_ATTACK);

		if (not btl::SpAttackManager::Register(ObjHandle, BladeObjHandle, TargetObjHandle, ArtsData.IsSpAttackActMirror()))
		{
			return false;
		}
	}
	else
	{
		if (not btl::BladeArtsManager::Register(ObjHandle, BladeObjHandle, TargetObjHandle, InSlotIndex, bInChainAttack, bInChainAttackBladeChange))
		{
			return false;
		}
	}

	if (not btl::ChainAttackManager::IsProc(true))
	{
		if (CancelComboRemaining > 0.0f)
		{
			SuccessCancelCombo(btl::BladeArtsRecastType_CancelBladeArts, false);
		}
	}

	return true;
}

bool btl::Character::StartBladeSupport(uint32 InSlotIndex)
{
	if (IsForward()
		or not IsBattle()
		or btl::Utility::IsDummyBlade(ObjHandle)
		or not mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Move))
	{
		return false;
	}

	SetAction(btl::ActionType_Support, false, InSlotIndex);

	return true;
}

void btl::Character::StartBladeTimer(btl::BladeTimerMode InMode)
{
	if (InMode < BladeTimerMode)
	{
		return;
	}

	switch (InMode)
	{
		case btl::BladeTimerMode_ForceHikariEnter:
			BladeTimer = 5.0f;
			break;
		case btl::BladeTimerMode_ForceHikariStay:
			BladeTimer = btl::BalanceAccess::GetForceHikariDuration();
			break;
		case btl::BladeTimerMode_Awakening:
			BladeTimer = btl::BalanceAccess::GetAwakeningDuration();
			break;
		default:
			BladeTimer = 0.0f;
			break;
	}

	BladeTimerMode = InMode;
}

void btl::Character::EndBladeTimer(btl::BladeTimerMode InMode)
{
	if (InMode == BladeTimerMode)
	{
		BladeTimer = 0.0f;
		BladeTimerMode = btl::BladeTimerMode_None;
	}
}

void btl::Character::SetBladeSupportCondition(btl::BuffType InBuffType)
{
	if (not IsForward())
	{
		return;
	}

	if (not Flags.Test(btl::CharacterFlag_BattleOpening))
	{
		return;
	}

	if (Parameter->IsDummyBuddy())
	{
		return;
	}

	if (IsBuff(btl::BuffType_ShackleBlade))
	{
		return;
	}

	btl::Character* BladeCharacter = GetBuddyCharacter();

	if (not BladeCharacter)
	{
		return;
	}

	if (BladeCharacter->IsHanaBusterReboot())
	{
		return;
	}

	uint32 SupportIndex = InBuffType - 1;

	if (BladeCharacter->BladeSupportInterval[SupportIndex] > 0.0f)
	{
		return;
	}

	if (BladeCharacter->BladeSupportBitmap.Test(SupportIndex))
	{
		return;
	}

	if (not IsBuff(InBuffType))
	{
		BladeCharacter->BladeSupportBitmap.Set(SupportIndex);
		BladeCharacter->BladeSupportInterval[SupportIndex] = ml::FrameToTime(BTL_Buff_Interval(InBuffType));
	}
}

bool btl::Character::GetBladeMovePos(mm::Vec3& OutPosition, btl::Character* InDriverCharacter, const mm::Vec3* InDriverToTargetDirection, bool bInSideMemory)
{
	btl::Character* DriverCharacter = InDriverCharacter;

	if (not DriverCharacter and not IsForward())
	{
		DriverCharacter = GetBuddyCharacter();
	}

	if (not DriverCharacter)
	{
		return false;
	}

	mm::Vec3 EndPosition;

	if (DriverCharacter->IsWarp())
	{
		EndPosition = DriverCharacter->PendingWarpPosition;
	}
	else
	{
		EndPosition = DriverCharacter->Position;
	}

	mm::Vec3 DriverToTargetDirection;

	if (InDriverToTargetDirection)
	{
		DriverToTargetDirection = *InDriverToTargetDirection;
	}
	else
	{
		btl::Character* DriverTargetCharacter = DriverCharacter->GetTargetCharacter();

		if (not DriverTargetCharacter)
		{
			return false;
		}

		if (not btl::Utility::CalcDirectionXZ(EndPosition, DriverTargetCharacter->Position, DriverToTargetDirection))
		{
			DriverToTargetDirection = mm::Vec3::UnitZ;
		}
	}

	uint32 KizunaLinkId = Parameter->GetKizunaLinkId();
	float KizunaEndRange = BTL_Bl_KizunaLink_AppEndNum(KizunaLinkId) / 100.0f;
	float Range = KizunaEndRange + (Parameter->GetKizunaLinkRangeAdd() * 0.75f);

	if (Parameter->IsDummyBuddy())
	{
		Range += 2.5f;
	}

	float TestRange = Parameter->GetRadius() + DriverCharacter->Parameter->GetRadius() + mm::Math::Max(Range * 0.8f, Range - 1.0f);
	float StandAngle = mm::Math::DegToRad(BladeStandAngle);

	mm::Vec3 StartPosition;

	if (bInSideMemory and BladeStandSideMemory != 0.0f)
	{
		mm::Vec3 SideDirection = btl::Utility::GetCrossDirection(DriverToTargetDirection, BladeStandSideMemory < 0.0f);
		mm::Vec3 TestDirection = btl::Utility::GetTurnDirectionAngle(DriverToTargetDirection, SideDirection, StandAngle, true);

		StartPosition = EndPosition + TestDirection * TestRange;
	}
	else
	{
		mm::Vec3 SideDirectionCW = btl::Utility::GetCrossDirection(DriverToTargetDirection, true);
		mm::Vec3 SideDirectionCCW = btl::Utility::GetCrossDirection(DriverToTargetDirection, false);
		mm::Vec3 TestDirectionCW = btl::Utility::GetTurnDirectionAngle(DriverToTargetDirection, SideDirectionCW, StandAngle, true);
		mm::Vec3 TestDirectionCCW = btl::Utility::GetTurnDirectionAngle(DriverToTargetDirection, SideDirectionCCW, StandAngle, true);
		mm::Vec3 StartPositionCW = EndPosition + TestDirectionCW * TestRange;
		mm::Vec3 StartPositionCCW = EndPosition + TestDirectionCCW * TestRange;

		if (BladeStandSide == 0)
		{
			float DistanceCW = mm::Vec3::DistanceXZ(StartPositionCW, Position);
			float DistanceCCW = mm::Vec3::DistanceXZ(StartPositionCCW, Position);

			if (DistanceCW <= DistanceCCW)
			{
				StartPosition = StartPositionCW;

				BladeStandSideMemory = -0.2f;
			}
			else
			{
				StartPosition = StartPositionCCW;

				BladeStandSideMemory = 0.2f;
			}
		}
		else if (BladeStandSide == 1)
		{
			StartPosition = StartPositionCW;

			BladeStandSideMemory = -0.2f;
		}
		else
		{
			StartPosition = StartPositionCCW;

			BladeStandSideMemory = 0.2f;
		}
	}

	btl::CheckPositionParams CheckPositionParams;

	CheckPositionParams.StartPosition = StartPosition;
	CheckPositionParams.StartPosition.Y = mm::Math::Max(Position.Y, EndPosition.Y);
	CheckPositionParams.EndPosition = EndPosition;
	CheckPositionParams.LandDistanceMax = mm::Math::Max(mm::Vec3::DistanceXZ(CheckPositionParams.StartPosition, CheckPositionParams.EndPosition) * 1.15f, 1.5f);

	if (IsLanding())
	{
		CheckPositionParams.RangeMin = 0.75f;
	}
	else
	{
		CheckPositionParams.RangeMin = 2.0f;
	}

	if (IsPlayer())
	{
		CheckPositionParams.AngleStepCount = 6;
		CheckPositionParams.DistanceStepCount = 4;
		CheckPositionParams.DistanceStart = 0.25;
		CheckPositionParams.DistanceStep = 0.25f;
	}
	else
	{
		CheckPositionParams.AngleStepCount = 3;
		CheckPositionParams.DistanceStepCount = 3;
		CheckPositionParams.DistanceStart = 0.25;
		CheckPositionParams.DistanceStep = 0.35f;
	}

	CheckPositionParams.bTestStart = true;
	CheckPositionParams.bValidLandPosition = true;

	if (not CheckValidPosition(CheckPositionParams))
	{
		return false;
	}

	OutPosition = CheckPositionParams.ValidPosition;

	return true;
}

void btl::Character::SetBladeArtsRecastByLevel(uint32 InLevel, bool bInReset)
{
	if (not IsBlade() or not IsBattle())
	{
		return;
	}

	btl::GroupData* Group = GetGroup();

	if (not Group)
	{
		return;
	}

	if (InLevel > 0 and not btl::Utility::IsTrinityBlade(ObjHandle) and not Group->IsDummy())
	{
		btl::KizunaGaugeData& KizunaGauge = Group->GetBlade().GetKizunaGauge();

		if (KizunaGauge.GetKizunaStage() == 0)
		{
			KizunaGauge.SetStage(1, 0.5f);

			if (KizunaGauge.GetKizunaStage() == 0)
			{
				return;
			}
		}
	}

	uint32 ArtsSlotIndex = Group->GetArtsSlotIndex();
	uint32 CurLevel = 0;

	if (ArtsSlotIndex != NO_INDEX)
	{
		CurLevel = ArtsSlotIndex < btl::REGULAR_ARTS_SLOT_MAX ? (ArtsSlotIndex + 1) : (btl::REGULAR_ARTS_SLOT_MAX + 1);
	}

	btl::ArtsPaletteData& ArtsPalette = Parameter->GetArtsPalette();

	if (InLevel <= CurLevel)
	{
		if (bInReset and InLevel <= btl::REGULAR_ARTS_SLOT_MAX)
		{
			btl::ArtsSlotData& SpAttackSlot = ArtsPalette.GetSlot(btl::ARTS_SLOT_BLADE_SP_ATTACK);

			if (SpAttackSlot.GetArtsId() and SpAttackSlot.GetRecastRate() > 0.0f)
			{
				SpAttackSlot.ResetRecast(false);
			}

			for (uint32 i = InLevel; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
			{
				btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

				if (ArtsSlot.GetArtsId())
				{
					if (ArtsSlot.GetRecastRate() <= 0.0f)
					{
						break;
					}

					ArtsSlot.ResetRecast(false);
				}
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < InLevel; ++i)
		{
			uint32 SlotIndex = i;

			if (i >= btl::REGULAR_ARTS_SLOT_MAX)
			{
				if (not IsEnableRecastSpAttack())
				{
					btl::ArtsSlotData& SpAttackSlot = ArtsPalette.GetSlot(btl::ARTS_SLOT_BLADE_SP_ATTACK);

					if (SpAttackSlot.GetArtsId())
					{
						SpAttackSlot.ResetRecast(false);
					}

					continue;
				}

				SlotIndex = btl::ARTS_SLOT_BLADE_SP_ATTACK;
			}

			btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(SlotIndex);

			if (ArtsSlot.GetArtsId() and ArtsSlot.GetRecastRate() < 1.0f)
			{
				ArtsSlot.AddRecast(1.0f, true);
			}
		}
	}
}

void btl::Character::HealDirect(uint32 InHp, btl::DirectDamageType InType, btl::Character* InSourceCharacter)
{
	btl::NotifyDirectDamageData DirectDamageData;

	DirectDamageData.Type = InType;
	DirectDamageData.Damage = InHp;
	DirectDamageData.SourceCharacter = InSourceCharacter;
	DirectDamageData.bHeal = true;

	NotifyDirectDamage(DirectDamageData);
}

void btl::Character::HealHpRate(float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter)
{
	HealByRate(Parameter->GetMaxHp(), InRate, InType, InSourceCharacter);
}

void btl::Character::HealFriendHpRate(float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter)
{
	btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
		[&](btl::Character* IterCharacter)
	{
		IterCharacter->HealHpRate(InRate, InType, InSourceCharacter);

		return false;
	});
}

void btl::Character::HealByRate(uint32 InMaxHp, float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter)
{
	uint32 Hp = mm::Math::Trunc(InMaxHp * InRate);

	if (mm::Math::Frac(InMaxHp * InRate) > 0.998f)
	{
		Hp++;
	}

	Hp = mm::Math::Max(Hp, 1);

	HealDirect(Hp, InType, InSourceCharacter);
}

void btl::Character::HealFriendByRate(uint32 InMaxHp, float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter)
{
	btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
		[&](btl::Character* IterCharacter)
	{
		IterCharacter->HealByRate(InMaxHp, InRate, InType, InSourceCharacter);

		return false;
	});
}

void btl::Character::ReviveHeal(btl::Character* InSourceCharacter)
{
	float Heal = btl::BalanceAccess::GetReviveHealRate();

	Heal += SatisfyEnhanceCondition(btl::EnhanceType_ReviveHealUp);

	if (InSourceCharacter)
	{
		Heal += InSourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ReviveTargetHealUp);
	}

	HealHpRate(mm::Math::Min(Heal, 1.0f), btl::DirectDamageType_Revive, InSourceCharacter);
}

bool btl::Character::CheckBladeChangeHealMode()
{
	uint32 ClassId = Parameter->GetClassId();

	if (not ClassId or not BTL_Class_HealMode(ClassId))
	{
		return false;
	}

	return btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->Parameter->GetHpRate() <= btl::BalanceAccess::GetBladeChangeHealHpRate();
	});
}

void btl::Character::ResetForce()
{
	ExternalForce = mm::Vec3::Zero;
	GravityStrength = 1.0f;
}

void btl::Character::TurnAnimProc()
{
	switch (TurnState)
	{
		case 0:
		{
			float TurnAngleAbs = mm::Math::Abs(TurnAngle);
			bool bSmallTurn = true;

			if (TurnAnimationAngles[0] != TurnAnimationAngles[1])
			{
				if (TurnAngleAbs > mm::Math::Lerp(TurnAnimationAngles[0], TurnAnimationAngles[1], 0.25f))
				{
					bSmallTurn = false;
				}
			}

			btl::AnimationType TurnAnimation;

			if (TurnAngle < 0.0f)
			{
				TurnAnimation = bSmallTurn ? btl::AnimationType_TurnRight : btl::AnimationType_TurnRightBig;
			}
			else
			{
				TurnAnimation = bSmallTurn ? btl::AnimationType_TurnLeft : btl::AnimationType_TurnLeftBig;
			}

			if (SetAnimation(TurnAnimation, false) == btl::AnimationResult_Error)
			{
				TurnAnimationAngles[0] = 0.0f;
				TurnAnimationAngles[1] = 0.0f;
				TurnState = -1;

				TurnToDirection(btl::Utility::MakeXZ(bNextTurn ? NextTurnDirectionXZ : TurnDirectionXZ));

				break;
			}

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			float TurnAnimationAngle = bSmallTurn ? TurnAnimationAngles[0] : TurnAnimationAngles[1];

			if (TurnAnimationAngle >= MM_SMALL_FLOAT)
			{
				TurnAnimSpeed = TurnAngleAbs / TurnAnimationAngle;
			}
			else
			{
				TurnAnimSpeed = 1.0;
			}

			TurnState = 1;

			break;
		}
		case 1:
		{
			if (GfComAsm* AsmComponent = GetAsmComponent())
			{
				float Yaw = mm::Quat::ToYawPitchRoll(AsmComponent->GetLocomotionTransform().Rotation).Y;

				AngularVelocity = Yaw * TurnAnimSpeed;
			}

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				TurnDirection = Direction;

				break;
			}

			TurnState = -1;
			TurnDirection = btl::Utility::MakeXZ(TurnDirectionXZ);

			if (bNextTurn)
			{
				bNextTurn = false;

				TurnToDirection(btl::Utility::MakeXZ(NextTurnDirectionXZ));
			}

			if (IsAnimationEnd())
			{
				SetAnimation(btl::AnimationType_WeaponOutIdle);

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			}

			break;
		}
	}
}

bool btl::Character::ExternalForceProc()
{
	if (not Flags.Test(btl::CharacterFlag_HanaBusterReboot) and AlphaSetRate[btl::AlphaSetType_Main] <= 0.0f)
	{
		return false;
	}

	if (Flags.Test(btl::CharacterFlag_Warp))
	{
		return false;
	}

	mm::Vec3 NewForce = ExternalForce;
	mm::Vec3 DeltaVelocity = mm::Vec3::Zero;

	if (mm::Vec3::LengthXZ(ExternalForce) > 0.0f)
	{
		float DeltaFrame = GetDeltaFrame(true);
		float DeltaFrameFrac = mm::Math::Frac(DeltaFrame);
		uint32 DeltaFrameInt = mm::Math::Trunc(DeltaFrame);
		float Damping;

		if (Flags.Test(btl::CharacterFlag_Landing) and NewForce.Y <= 0.0f)
		{
			Damping = 0.8f;
		}
		else if (Flags.Test(btl::CharacterFlag_Flying))
		{
			Damping = 0.87f;
		}
		else
		{
			Damping = 0.98f;
		}

		for (uint32 i = 0; i < DeltaFrameInt; ++i)
		{
			DeltaVelocity.X += NewForce.X;
			DeltaVelocity.Z += NewForce.Z;
			NewForce.X *= Damping;
			NewForce.Z *= Damping;
		}

		if (DeltaFrameFrac > MM_SMALL_FLOAT)
		{
			Damping = mm::Math::Lerp(1.0f, Damping, DeltaFrameFrac);
			DeltaVelocity.X += NewForce.X * DeltaFrameFrac;
			DeltaVelocity.Z += NewForce.Z * DeltaFrameFrac;
			NewForce.X *= Damping;
			NewForce.Z *= Damping;
		}

		if (Flags.Test(btl::CharacterFlag_Bounce) and GetDeltaTime(true, true) < DeltaRealTime)
		{
			float BounceDamping = mm::Math::Pow(0.98f, DeltaFrame);

			NewForce.X = NewForce.X * BounceDamping;
			NewForce.Z = NewForce.Z * BounceDamping;
		}

		if (fw::ColiObj* ColiObj = GetObj()->GetColliderComponent()->GetColiObj(0))
		{
			if (ColiObj->IsContactWall())
			{
				float WallDamping = mm::Math::Pow(0.85f, GetDeltaRealFrame());

				NewForce.X = NewForce.X * WallDamping;
				NewForce.Z = NewForce.Z * WallDamping;
			}
		}

		if (mm::Vec3::LengthXZ(NewForce) <= 0.0001f)
		{
			NewForce.Z = 0.0f;
			NewForce.X = 0.0f;
		}
	}

	if (not Flags.Test(btl::CharacterFlag_Flying)
		and Flags.Test(btl::CharacterFlag_ArtsGravity)
		and not Flags.Test(btl::CharacterFlag_LocomotionVertBlend)
		and ((not Flags.Test(btl::CharacterFlag_LocomotionVertMove) and not Flags.Test(btl::CharacterFlag_LocomotionVertMoveLatch)) or not Flags.Test(btl::CharacterFlag_AutoGravity))
		and (not IsBlade() or not btl::BladeChangeManager::IsRegister(ObjHandle))
		and (NewForce.Y != 0.0f or not Flags.Test(btl::CharacterFlag_Landing)))
	{
		float DeltaTime = GetDeltaTime(true, true);
		float Gravity = btl::GRAVITY * GravityStrength;

		DeltaVelocity.Y += (NewForce.Y - (Gravity * 0.5f * DeltaTime)) * DeltaTime;
		NewForce.Y -= Gravity * DeltaTime;
	}
	else
	{
		NewForce.Y = 0.0f;
	}

	bool bLanding = false;

	if (not mm::Vec3::IsNearlyZero(DeltaVelocity))
	{
		mm::Vec3 NewPosition = Position + DeltaVelocity;
		float LandHeight = GetPositionLandHeight(NewPosition, mm::Math::Max(mm::Vec3::LengthXZ(DeltaVelocity), 0.5f));

		bLanding = NewPosition.Y < LandHeight;
	}

	LinearVelocity += DeltaVelocity;
	ExternalForce = NewForce;

	return bLanding;
}

bool btl::Character::ModifyMoveData()
{
	if (Flags.Test(btl::CharacterFlag_Warp))
	{
		return false;
	}

	ModifyMoveData_Fly();
	ModifyMoveData_AttackTarget();
	ModifyMoveData_CheckFall();
	ModifyMoveData_Float();
	ModifyMoveData_NotOnLandHorz();

	if (LinearVelocity.Y <= 0.0f)
	{
		float LandHeight = GetPositionLandHeight(Position + mm::Vec3::VecXZ(LinearVelocity), 5.0f);

		if (LandHeight < Position.Y and btl::Utility::IsValidLandHeight(Position, LandHeight))
		{
			if ((Position.Y - LandHeight) <= mm::Vec3::LengthXZ(LinearVelocity))
			{
				LinearVelocity.Y = LandHeight - Position.Y;
			}
		}
	}

	bool bLanding = false;

	if (LandHeightMin != FLT_MAX)
	{
		if ((Position.Y + LinearVelocity.Y) <= LandHeightMin)
		{
			LinearVelocity.Y = LandHeightMin - Position.Y;

			bLanding = true;
		}
	}

	LinearVelocity.Y = mm::Math::Max(LinearVelocity.Y, btl::BattleGlobal::GetMoveYMin());

	return bLanding;
}

void btl::Character::ModifyMoveData_Fly()
{
	if (not Flags.Test(btl::CharacterFlag_Flying))
	{
		return;
	}

	if (IsDead())
	{
		return;
	}

	if (Flags.Test(btl::CharacterFlag_LocomotionVertBlend))
	{
		return;
	}

	if ((Flags.Test(btl::CharacterFlag_LocomotionVertMove) or Flags.Test(btl::CharacterFlag_LocomotionVertMoveLatch))
		and Flags.Test(btl::CharacterFlag_AutoGravity))
	{
		return;
	}

	switch (Action)
	{
		case btl::ActionType_KizunaMax:
		case btl::ActionType_BladeGuard:
		case btl::ActionType_Repelled:
		case btl::ActionType_Down:
		case btl::ActionType_Knockback:
		case btl::ActionType_Break:
		case btl::ActionType_Dead:
			return;
	}

	float LandHeight = GetLandHeight();

	if (btl::Character* TargetCharacter = GetTargetCharacter())
	{
		float TargetLandHeight = TargetCharacter->GetLandHeight();

		LandHeight = mm::Math::Max(LandHeight, TargetLandHeight);
	}

	float TargetHeight = LandHeight + FlyHeight;

	if (LandHeightSpForce != FLT_MAX)
	{
		TargetHeight = mm::Math::Max(TargetHeight, LandHeightSpForce);
	}
	else if (const GfEnvKillInfo* KillInfo = GetEnvironmentSensor().GetKillInfo())
	{
		TargetHeight = mm::Math::Max(TargetHeight, KillInfo->Position.Y + 0.5f);
	}

	float HeightDiff = TargetHeight - (Position.Y + LinearVelocity.Y);
	float HeightDiffAbs = mm::Math::Abs(HeightDiff);

	if (HeightDiffAbs > MM_SMALL_FLOAT)
	{
		float DeltaFrame = GetDeltaFrame(true);
		float DeltaVelocityMin = DeltaFrame * 0.01f;
		float DeltaVelocityMax = DeltaFrame * 0.2f;

		if (HeightDiffAbs <= DeltaVelocityMin)
		{
			LinearVelocity.Y += HeightDiff;
		}
		else
		{
			float DeltaVelocity = mm::Math::Clamp(HeightDiffAbs * mm::Math::RateAlpha(0.2f, GetDeltaRealFrame()), DeltaVelocityMin, DeltaVelocityMax);

			LinearVelocity.Y += DeltaVelocity * mm::Math::Sign(HeightDiff);
		}
	}
}

void btl::Character::ModifyMoveData_AttackTarget()
{
	if (not Flags.Test(btl::CharacterFlag_AttackTargetPlane))
	{
		return;
	}

	mm::Vec3 TargetPosition;
	mm::Vec3 TargetDirection;

	if (not GetObjectNearPosition(AttackTargetObjHandle, &TargetPosition, nullptr, &TargetDirection))
	{
		Flags.Clear(btl::CharacterFlag_AttackTargetPlane);

		return;
	}

	mm::Vec3 NewPosition = Position + mm::Vec3::VecXZ(LinearVelocity);

	if (mm::Vec3::DistanceXZ(Position, NewPosition) > (GetDeltaRealFrame() * 0.01f))
	{
		mm::Vec3 ChangeDirection = mm::Vec3::Normalize(Position - NewPosition);
		float CosAngle = mm::Vec3::Dot(TargetDirection, ChangeDirection);

		if (mm::Math::Abs(CosAngle) >= MM_SMALL_FLOAT)
		{
			float PlaneDistance = (mm::Vec3::Dot(TargetDirection, TargetPosition) - mm::Vec3::Dot(TargetDirection, NewPosition)) / CosAngle;
			mm::Vec3 PlanePoint = NewPosition + (ChangeDirection * PlaneDistance);
			mm::Vec3 PositionToPlane = PlanePoint - Position;
			mm::Vec3 NewPositionToPlane = PlanePoint - NewPosition;

			if (mm::Vec3::Dot(PositionToPlane, NewPositionToPlane) <= 0.0f)
			{
				LinearVelocity.X = PositionToPlane.X;
				LinearVelocity.Z = PositionToPlane.Z;
			}
		}
	}
}

void btl::Character::ModifyMoveData_CheckFall()
{
	if (not Flags.Test(btl::CharacterFlag_CheckFall))
	{
		return;
	}

	if (Flags.Test(btl::CharacterFlag_Floating))
	{
		return;
	}

	if (Flags.Test(btl::CharacterFlag_Flying))
	{
		return;
	}

	if (mm::Math::IsNearlyZero(mm::Vec3::LengthXZ(LinearVelocity)))
	{
		return;
	}

	mm::Vec3 Direction = LinearVelocity;

	btl::Utility::NormalizeXZ(Direction);

	float Margin = mm::Math::Max(Parameter->GetRadius() * 0.65f, 0.1f);
	float Speed = mm::Vec3::LengthXZ(LinearVelocity);
	float Distance = mm::Math::Max(Margin, Speed);
	float SlopeAngleMax = mm::Math::DegToRad(44.8f);
	mm::Vec3 NewPosition = Position + (Direction * Distance);
	float LandHeight = GetLandHeight();
	float Range = mm::Math::Max(Distance, 0.5f);
	float NewLandHeight = GetPositionLandHeight(NewPosition, Range, Range + 2.5f);

	if (NewLandHeight >= LandHeight)
	{
		return;
	}

	if (mm::Math::ATan((LandHeight - NewLandHeight) / Distance) < SlopeAngleMax)
	{
		return;
	}

	if (Distance < 3.0f)
	{
		mm::Vec3 FarPosition = Position + (Direction * 3.0f);
		float FarLandHeight = GetPositionLandHeight(FarPosition, 3.0f, 5.5f);

		if (FarLandHeight >= LandHeight)
		{
			return;
		}

		if (mm::Math::ATan((LandHeight - FarLandHeight) / 3.0f) < SlopeAngleMax)
		{
			return;
		}
	}

	bool bStop = true;

	if (Margin < Speed)
	{
		mm::Vec3 SafePosition = Position;
		mm::Vec3 FallPosition = NewPosition;
		float Step = Distance;

		for (uint32 i = 0; i < 10; ++i)
		{
			mm::Vec3 MidPosition = (SafePosition + FallPosition) * 0.5f;
			float MidDistance = mm::Vec3::DistanceXZ(Position, MidPosition);
			float MidRange = mm::Math::Max(MidDistance, 0.5f);
			float MidLandHeight = GetPositionLandHeight(MidPosition, MidRange, MidRange + 2.5f);

			if (MidLandHeight < LandHeight and mm::Math::ATan((LandHeight - MidLandHeight) / MidDistance) >= SlopeAngleMax)
			{
				FallPosition = MidPosition;
			}
			else
			{
				SafePosition = MidPosition;
			}

			Step *= 0.5f;

			if (Step < 0.02f)
			{
				break;
			}
		}

		float EdgeMargin = Margin + 0.02f;

		if (EdgeMargin < mm::Vec3::DistanceXZ(Position, FallPosition))
		{
			mm::Vec3 BackDirection = Position - FallPosition;

			btl::Utility::NormalizeXZ(BackDirection);

			LinearVelocity.X = (FallPosition.X + (BackDirection.X * EdgeMargin)) - Position.X;
			LinearVelocity.Z = (FallPosition.Z + (BackDirection.Z * EdgeMargin)) - Position.Z;

			bStop = false;
		}
	}

	if (bStop)
	{
		LinearVelocity.X = 0.0f;
		LinearVelocity.Z = 0.0f;

		if ((Position.Y + LinearVelocity.Y) < LandHeight)
		{
			LinearVelocity.Y = (LandHeight - Position.Y) + 0.001f;
		}
	}
}

void btl::Character::ModifyMoveData_Float()
{
	if (not Flags.Test(btl::CharacterFlag_Floating))
	{
		return;
	}

	mm::Vec3 NewPosition = Position + LinearVelocity;
	float NewLandHeight = GetPositionLandHeight(NewPosition, FloatHeight + 5.0f);

	if (not btl::Utility::IsValidLandHeight(NewPosition, NewLandHeight) and ActionReactionType == btl::ReactionType_None)
	{
		LinearVelocity.X = 0.0f;
		LinearVelocity.Z = 0.0f;

		GetLandHeight();
	}
}

void btl::Character::ModifyMoveData_NotOnLandHorz()
{
	if (not IsPlayer()
		or not IsForward()
		or IsLanding()
		or (LinearVelocity.X == 0.0f and LinearVelocity.Z == 0.0f))
	{
		NotOnLandCachedHeight = -FLT_MAX;
		NotOnLandRemaining = -1.0f;

		return;
	}

	mm::Vec3 NewPosition = Position + mm::Vec3(0.0f, LinearVelocity.Y, 0.0f);
	float ThresholdHeight = GetLandHeight() + btl::BalanceAccess::GetNotOnLandOffset();

	if (ThresholdHeight >= NotOnLandCachedHeight)
	{
		NotOnLandCachedHeight = ThresholdHeight;
		NotOnLandRemaining = 3.0f;
	}
	else if (NotOnLandRemaining <= 0.0f)
	{
		NotOnLandCachedHeight = mm::Math::Lerp(ThresholdHeight, NotOnLandCachedHeight, mm::Math::Pow(0.92f, GetDeltaRealFrame()));
	}
	else
	{
		NotOnLandRemaining -= GetDeltaTime(true, true);
	}

	if (NewPosition.Y > NotOnLandCachedHeight)
	{
		mm::Vec3 DirectionXZ = LinearVelocity;

		if (btl::Utility::NormalizeXZ(DirectionXZ))
		{
			float SphereRadius = Parameter->GetRadius() * 0.8f;
			float Speed = mm::Vec3::LengthXZ(LinearVelocity);
			uint32 StepCount = mm::Math::Clamp(mm::Math::Trunc(Speed / (SphereRadius * 0.5f)), 1, 5);
			float StepSpeed = Speed / StepCount;
			fw::ColiQueryResult QueryResult;
			fw::ColiQueryParams QueryParams;

			QueryParams.Type = fw::ColiQueryType_Check;
			QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
			QueryParams.MaterialFlags = ~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Obstacle);

			for (uint32 i = 0; i < StepCount; ++i)
			{
				float StepLength = StepSpeed * i;
				mm::Vec3 SphereCenter = mm::Vec3(NewPosition.X, NotOnLandCachedHeight + SphereRadius, NewPosition.Z);

				SphereCenter += DirectionXZ * (Parameter->GetRadius() + StepLength);

				if (fw::ColiQuery::TestSphereChar(QueryResult, SphereCenter, SphereRadius, QueryParams))
				{
					LinearVelocity.X = DirectionXZ.X * StepLength;
					LinearVelocity.Z = DirectionXZ.Z * StepLength;

					break;
				}
			}
		}
	}
}

void btl::Character::WeaponMountProc()
{
	Flags.Clear(btl::CharacterFlag_WeaponAlphaUpdate);

	if (GetDriverType() == GfDriverType_Monster)
	{
		return;
	}

	GfObjMountType MountType = GfMountManager::GetMountType(ObjHandle, GfObjMountSlot_Weapon);
	bool bMount;

	if (IsBlade())
	{
		bMount = MountType == GfObjMountType_Blade;
	}
	else
	{
		bMount = MountType != GfObjMountType_Blade;
	}

	if (not Flags.Test(btl::CharacterFlag_WeaponMount) and bMount)
	{
		Flags.Set(btl::CharacterFlag_WeaponAlphaUpdate);

		float WeaponAlpha = -1.0f;

		if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon))
		{
			for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
			{
				if (GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(i))
				{
					WeaponAlpha = btl::Utility::GetVolumeFadeAlphaRate(WeaponObjHandle);

					break;
				}
			}
		}

		AlphaSetRate[btl::AlphaSetType_Weapon] = WeaponAlpha;

		if (not btl::BladeChangeManager::IsRegister(ObjHandle))
		{
			if (btl::Character* BuddyCharacter = GetBuddyCharacter())
			{
				if (AlphaInfos[btl::AlphaType_WeaponBladeChange].Duration <= 0.0f)
				{
					float Alpha = BuddyCharacter->AlphaInfos[btl::AlphaType_WeaponBladeChange].Alpha;

					AlphaInfos[btl::AlphaType_WeaponBladeChange].Alpha = Alpha;
					AlphaInfos[btl::AlphaType_WeaponBladeChange].EndAlpha = Alpha;
				}

				if (AlphaInfos[btl::AlphaType_WeaponBladeArts].Duration <= 0.0f)
				{
					float Alpha = BuddyCharacter->AlphaInfos[btl::AlphaType_WeaponBladeArts].Alpha;

					AlphaInfos[btl::AlphaType_WeaponBladeArts].Alpha = Alpha;
					AlphaInfos[btl::AlphaType_WeaponBladeArts].EndAlpha = Alpha;
				}

				if (AlphaInfos[btl::AlphaType_WeaponSpAttack].Duration <= 0.0f)
				{
					float Alpha = BuddyCharacter->AlphaInfos[btl::AlphaType_WeaponSpAttack].Alpha;

					AlphaInfos[btl::AlphaType_WeaponSpAttack].Alpha = Alpha;
					AlphaInfos[btl::AlphaType_WeaponSpAttack].EndAlpha = Alpha;
				}
			}
		}
	}

	Flags.Set(btl::CharacterFlag_WeaponMount, bMount);

	if (bMount and not IsBlade())
	{
		if (AnimationWeaponMountType == btl::AnimationWeaponMountType_In
			and MountType != GfObjMountType_In
			and not Flags.Test(btl::CharacterFlag_FieldReaction))
		{
			GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
			GfObjUtil::ResetWeaponMotion(ObjHandle);
		}
		else if (AnimationWeaponMountType == btl::AnimationWeaponMountType_Out and MountType != GfObjMountType_Out)
		{
			GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
			GfObjUtil::ResetWeaponMotion(ObjHandle);
		}
	}
}

void btl::Character::ActionUpdate()
{
	bool bActionProc = true;

	if (IsBlade())
	{
		if (IsSendPower())
		{
			SendPowerProc();
		}

		if (ActionFlags.Test(btl::ActionFlag_ExitSendPower))
		{
			if (IsSendPower())
			{
				bActionProc = false;
			}
			else
			{
				ActionFlags.Clear(btl::ActionFlag_ExitSendPower);
			}
		}
	}

	FullBurstProc();

	if (Action != btl::ActionType_None)
	{
		btl::ActionType ExecActionType = Action;

		if (bActionProc)
		{
			ActionTable[ExecActionType].ActionFunction.TryInvoke(this);
		}

		while (ExecActionType == Action)
		{
			uint32 CommandIndex = NO_INDEX;

			for (uint32 i = 0; i < ActionCommandCount; ++i)
			{
				if (not ActionCommands[i].bExecuted and ActionCommands[i].ActionBitmap.Test(ExecActionType))
				{
					CommandIndex = i;

					break;
				}
			}

			if (CommandIndex == NO_INDEX)
			{
				break;
			}

			ActionCommands[CommandIndex].bExecuted = true;

			ActionTable[ExecActionType].CommandFunction.TryInvoke(this, ActionCommands[CommandIndex]);
		}

		if (ExecActionType == Action)
		{
			ActionTable[ExecActionType].CommandEndFunction.TryInvoke(this);
		}
	}

	ClearActionCommands();

	if (IsHanaBusterReboot() and btl::SpAttackManager::IsRegister(ObjHandle))
	{
		Parameter->SetHanaBusterRebootTimer();
	}

	if (ActionFlags.Test(btl::ActionFlag_NoWeapon) and Flags.Test(btl::CharacterFlag_WeaponMount))
	{
		RegisterAlphaAnimation(btl::AlphaType_WeaponAction, 0.0f, 0.0f, false);
	}
}

void btl::Character::FullBurstProc()
{
	if (FullBurstState == NO_INDEX)
	{
		return;
	}

	if (not IsForward() or not btl::ChainAttackManager::IsProc(false))
	{
		FullBurstState = NO_INDEX;
		FullBurstElapsed = 0.0f;

		return;
	}

	uint8 NewState = FullBurstState;

	switch (NewState)
	{
		case 0:
		{
			float DeltaFrame = GetDeltaFrame(true);

			if (FullBurstElapsed > DeltaFrame)
			{
				FullBurstElapsed -= DeltaFrame;

				return;
			}

			mm::InlineVector<uint32, GF_DRIVER_ARTS_MAX> SlotIndices;

			for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
			{
				const btl::ArtsSlotData& Slot = GetArtsSlot(i);

				if (Slot.IsValid() and mm::OneOf(Slot.GetArtsData().GetArtsType(), GfArtsType_Physical, GfArtsType_Ether, GfArtsType_Debuff))
				{
					SlotIndices.Add(i);
				}
			}

			if (SlotIndices.IsEmpty())
			{
				NewState = 3;

				break;
			}

			uint32 SlotIndex = SlotIndices.Rand();
			btl::ArtsDisableReasons ArtsDisableReason = IsEnableArts(SlotIndex, false, GfObjHandle());

			ArtsDisableReason.Clear(btl::ArtsDisableReason_AttackTargetMismatch);
			ArtsDisableReason.Clear(btl::ArtsDisableReason_OutOfRange);
			ArtsDisableReason.Clear(btl::ArtsDisableReason_RecastNotReady);
			ArtsDisableReason.Clear(btl::ArtsDisableReason_NoPermit);

			if (not ArtsDisableReason)
			{
				SetAction(btl::ActionType_Arts, true, SlotIndex);
			}

			[[fallthrough]];
		}
		case 1:
		{
			if (Action == btl::ActionType_Arts)
			{
				NewState = 2;
			}
			else if (Action == btl::ActionType_Idle or FullBurstElapsed >= 3.0f)
			{
				NewState = 3;
			}
			else
			{
				NewState = 1;
			}

			break;
		}
		case 2:
		{
			if (bCancelComboEnable or Action == btl::ActionType_Idle or FullBurstElapsed >= 10.0f)
			{
				NewState = 3;
			}

			break;
		}
		case 3:
		{
			btl::Character* BuddyCharacter = GetBuddyCharacter();

			if (Parameter->IsDummyBuddy() or not BuddyCharacter or not BuddyCharacter->IsBattle())
			{
				NewState = NO_INDEX;

				break;
			}

			uint32 SlotIndex = btl::ARTS_SLOT_BLADE_SP_ATTACK;

			if (FullBurstIndex == 2)
			{
				SlotIndex = 1;
			}
			else if (FullBurstIndex == 1)
			{
				SlotIndex = 2;
			}
			else if (FullBurstIndex != 0)
			{
				NewState = NO_INDEX;

				break;
			}
			else if ((BuddyCharacter->ObjId == GfBladeId_Hikari and not btl::BattleGlobal::IsHikariSpAttackEnable())
				or (BuddyCharacter->ObjId == GfBladeId_Pneuma and not btl::Utility::IsSatisfyCondition(btl::ConditionType_PneumaSpAttack)))
			{
				SlotIndex = 2;
			}

			StartBladeArts(SlotIndex, false, false);

			FullBurstArtsSlot = SlotIndex;

			NewState = 4;

			break;
		}
		case 4:
		{
			if (FullBurstElapsed >= 30.0f)
			{
				NewState = NO_INDEX;
			}
			else if (FullBurstArtsSlot == btl::ARTS_SLOT_BLADE_SP_ATTACK)
			{
				if (not btl::SpAttackManager::IsRegister(ObjHandle))
				{
					NewState = NO_INDEX;
				}
			}
			else if (not btl::BladeArtsManager::IsRegister(ObjHandle))
			{
				NewState = NO_INDEX;
			}

			break;
		}
	}

	if (FullBurstState != NewState)
	{
		FullBurstState = NewState;
		FullBurstElapsed = 0.0f;
	}

	if (NewState != 0 and NewState != NO_INDEX)
	{
		FullBurstElapsed += GetDeltaTime(true, true);
	}
}

void btl::Character::StartFullBurst(uint32 InIndex)
{
	FullBurstState = NO_INDEX;
	FullBurstElapsed = 0.0f;

	if (not Parameter->IsDummyBuddy())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			if (BuddyCharacter->IsBattle())
			{
				FullBurstState = 0;
				FullBurstIndex = InIndex;
				FullBurstElapsed = InIndex * 8.0f;
			}
		}
	}
}

void btl::Character::DeadProc()
{
	if (not IsDead())
	{
		return;
	}

	bool bUniteCombo = false;
	bool bFightCombo = false;
	bool bElementalCombo = false;

	if (Parameter->GetUniteComboId())
	{
		bUniteCombo = true;
	}
	else
	{
		bFightCombo = Parameter->GetFightCombo().Type != btl::FightComboType_None;
		bElementalCombo = Parameter->GetElementalComboElapsed() >= 0.0f;
	}

	ResetAllEffect();

	if (Flags.Test(btl::CharacterFlag_Escape))
	{
		if (not Flags.Test(btl::CharacterFlag_ObjDestroy))
		{
			GfSmallComDestroyGameObj::Create(ObjHandle);

			Flags.Set(btl::CharacterFlag_ObjDestroy);
		}
	}
	else
	{
		if (Flags.Test(btl::CharacterFlag_FallOutDead))
		{
			SetAction(btl::ActionType_Dead);

			if (not IsPlayer()
				and not Flags.Test(btl::CharacterFlag_ObjDestroy)
				and (Flags.Test(btl::CharacterFlag_ObjDestroyRequest) or Flags.Test(btl::CharacterFlag_SelfDestruct)))
			{
				GfSmallComDestroyGameObj::Create(ObjHandle);

				Flags.Set(btl::CharacterFlag_ObjDestroy);
			}
		}
		else if (not Flags.Test(btl::CharacterFlag_ObjDestroy)
			and IsDeadVanish()
			and (Flags.Test(btl::CharacterFlag_ObjDestroyRequest) or Flags.Test(btl::CharacterFlag_SelfDestruct)))
		{
			GfSmallComDestroyGameObj::Create(ObjHandle, KillerAttribute, 0.5f);

			Flags.Set(btl::CharacterFlag_ObjDestroy);

			if (Flags.Test(btl::CharacterFlag_SelfDestruct))
			{
				GfMsgObjNotifyDead NotifyDeadMsg;

				NotifyDeadMsg.Type = GfDeadType_SelfDestruct;

				GfSmallComCharDead::Create(ObjHandle, NotifyDeadMsg);
			}
		}

		if (Flags.Test(btl::CharacterFlag_DeadAction)
			and IsBattle()
			and not Flags.Test(btl::CharacterFlag_FallOutDead)
			and not Flags.Test(btl::CharacterFlag_SelfDestruct))
		{
			SetAction(btl::ActionType_Dead);
		}

		if (AttackFlags.Test(btl::AttackFlag_DeadProc))
		{
			return;
		}

		if (btl::BattleGlobal::IsBattle() and IsForward())
		{
			btl::BattleGlobal::IncDeadCount(IsPlayer());
		}

		if (not IsPlayer())
		{
			if (GfObj* Obj = GetObj())
			{
				Obj->SetAttributeFlag(GfObjAttributeFlag_Target, false);
			}

			if (Flags.Test(btl::CharacterFlag_DeadVanish) and Parameter->GetHp() != 0)
			{
				Parameter->SetHp(0);
			}
		}

		bool bDropOnly = false;

		if (Parameter->GetLimitHp())
		{
			bDropOnly = true;
		}
		else if (not IsPlayer() and Flags.Test(btl::CharacterFlag_FallOutDead))
		{
			bDropOnly = not (Parameter->IsFallDeadDrop() and (Flags.Test(btl::CharacterFlag_FlyEnable) or IsBoss()));
		}

		if (bDropOnly)
		{
			if (not IsPlayer() and not btl::BattleGlobal::IsGameOver())
			{
				DropItem(btl::DropItemType_FallOut);
			}
		}
		else
		{
			if (IsForward())
			{
				uint32 GroupIndex = GetGroupIndex();

				btl::CharacterManager::ForEachCharacter(
					ObjHandle,
					btl::CharacterListMode_Friend,
					btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Self,
					[&](btl::Character* IterCharacter)
				{
					if (GroupIndex == NO_INDEX or GroupIndex != IterCharacter->GetGroupIndex())
					{
						IterCharacter->PlayCustomVoice(btl::CustomVoiceType_FriendDead);
					}

					return false;
				});
			}

			if (not IsForward() or not Parameter->GetLimitHp())
			{
				uint32 DeadSeIndex = Parameter->GetDeadSeIndex();

				if (DeadSeIndex != 0)
				{
					PlaySe(SeType, DeadSeIndex, nullptr, true);
				}

				NotifyTalkTrigger(btl::TalkTriggerType_Dead, ObjId);
			}

			btl::Character* KillerCharacter = btl::CharacterManager::GetCharacter(DamageCharacterHandle);
			bool bRewardKiller = false;

			if (KillerCharacter and IsPlayer() != KillerCharacter->IsPlayer())
			{
				bRewardKiller = true;
			}
			else if (not IsPlayer() and Flags.Test(btl::CharacterFlag_FallOutDead))
			{
				KillerCharacter = btl::CharacterManager::GetCharacter(btl::BattleGlobal::GetPartyLeaderObjHandle());
				bRewardKiller = true;
			}

			if (IsForward()
				and GetGroupIndex() != NO_INDEX
				and SatisfyEnhanceCondition(btl::EnhanceType_DeadNoKizunaDown) <= 0.0f
				and not btl::BattleGlobal::IsSpPlayerZombieEnemy())
			{
				FluctuateKizuna(btl::KizunaFluctuateType_SufferFriendDown, 1.0f);
			}

			if (KillerCharacter and bRewardKiller)
			{
				KillerCharacter->FluctuateKizuna(btl::KizunaFluctuateType_Kill, 1.0f);
			}

			if (IsForward())
			{
				float HealRate = SatisfyEnhanceCondition(btl::EnhanceType_DeadPartyHeal);

				if (HealRate > 0.0f)
				{
					HealFriendHpRate(mm::Math::FNext(HealRate), btl::DirectDamageType_Hp, this);
				}
			}

			if (IsPlayer())
			{
				if (KillerCharacter and not KillerCharacter->IsPlayer() and ObjHandle == btl::BattleGlobal::GetPartyLeaderObjHandle())
				{
					btl::Utility::RegisterEnemyBook(btl::EnemyBookType_DeadPlayer, KillerCharacter->GetObjHandle(), 0);
				}
			}
			else if (not btl::BattleGlobal::IsGameOver())
			{
				if (KillerCharacter and bRewardKiller and IsForward())
				{
					uint32 Level = GetLevel();
					uint32 Family = Parameter->GetFamily();

					KillerCharacter->FluctuateTrust(btl::TrustFluctuateType_EnemyDead, Level);
					KillerCharacter->FluctuateIdea(btl::IdeaFluctuateType_EnemyDead, Family, Level);

					if (IsNamed())
					{
						KillerCharacter->FluctuateIdea(btl::IdeaFluctuateType_NamedEnemyDead, Family, Level);
					}

					if (IsBoss())
					{
						KillerCharacter->FluctuateIdea(btl::IdeaFluctuateType_BossEnemyDead, Family);
					}
				}

				DropItem(btl::DropItemType_Dead);
				DropHealPotion(btl::DropHealPotionType_Dead);

				float RewardRate = 0.0f;

				if (btl::ChainAttackManager::IsProc(true))
				{
					RewardRate = btl::ChainAttackManager::GetBonusRate(ObjHandle);

					btl::ChainAttackManager::SetDead();
				}
				else if (uint32 UniteComboId = Parameter->GetUniteComboId())
				{
					RewardRate = BTL_UniteCombo_BonusRate(UniteComboId) / 100.0f;

					GfMenuObjBattleTelop::Open();
				}

				float ExtraExpRate = 0.0f;
				float ExtraWpRate = 0.0f;

				if (KillerCharacter and DamageCharacterHandle)
				{
					ExtraExpRate = KillerCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ExpRateUp);
					ExtraWpRate = KillerCharacter->SatisfyEnhanceCondition(btl::EnhanceType_WpRateUp);
				}

				GfDataObjAcc DataAcc(ObjHandle);

				btl::CharacterManager::AddExpWpSp(Parameter->GetLevel(), DataAcc.GetLevelExp(), DataAcc.GetLevelWp(), DataAcc.GetLevelSp(), RewardRate + ExtraExpRate, RewardRate + ExtraWpRate, RewardRate);

				if (btl::BattleChallengeManager::IsProc() and IsForward())
				{
					switch (btl::BattleChallengeManager::GetChallengeType())
					{
						case GfArenaChallengeType_ThirdParty:
							btl::BattleChallengeManager::AddScore(1);
							break;
						case GfArenaChallengeType_LevelUp:
							btl::BattleChallengeManager::AddScore(Parameter->GetLevel());
							break;
						default:
							btl::BattleChallengeManager::AddScore(Parameter->GetChallengeScore());
							break;
					}

					if (btl::ChainAttackManager::IsProc(true))
					{
						btl::BattleChallengeManager::AddScore(btl::BattleChallengeScoreType_DeadChainAttack, this);
					}

					if (bUniteCombo)
					{
						btl::BattleChallengeManager::AddScore(btl::BattleChallengeScoreType_DeadUniteCombo, this);
					}

					if (bFightCombo)
					{
						btl::BattleChallengeManager::AddScore(btl::BattleChallengeScoreType_DeadFightCombo, this);
					}

					if (bElementalCombo)
					{
						btl::BattleChallengeManager::AddScore(btl::BattleChallengeScoreType_DeadElementalCombo, this);
					}
				}

				if (Parameter->IsChild())
				{
					btl::BattleGlobal::SetChildDead();
				}

				if (IsNamed() and IsForward())
				{
					btl::BattleGlobal::RequestJingle();
				}

				if (IsNamed())
				{
					uint32 ClearNamedTime = mm::Math::Min(Parameter->GetClearNamedTime(), btl::CLEAR_TIME_MAX);

					if (ClearNamedTime < GfGameUtil::GetClearNamedTime(ObjId, GfGameManager::GetBattleDifficulty()))
					{
						btl::UIManager::NotifyRecordUpdate(ObjHandle);
					}

					btl::Utility::RegisterEnemyBook(btl::EnemyBookType_BossTime, ObjHandle, ClearNamedTime);
				}

				btl::Utility::RegisterEnemyBook(btl::EnemyBookType_DefeatEnemy, ObjHandle, 0);
			}
		}

		if (not IsPlayer() and btl::BalanceAccess::IsSpBenkeiWeaponEnemy(ObjId))
		{
			btl::BattleGlobal::DeleteBenkeiSpWeaponEffect();
		}

		AvoidCount = 0;
	}

	AttackFlags.Set(btl::AttackFlag_DeadProc);
}

void btl::Character::KizunaMaxProc()
{
	GetGroupBlade()->GetKizunaGauge().SetGaugeMax();

	AchieveCondition(btl::AchievementType_Kizuna);

	if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
	{
		BuddyCharacter->SatisfyEnhanceCondition(btl::EnhanceType_KizunaMaxBarrier);
		BuddyCharacter->SatisfyEnhanceCondition(btl::EnhanceType_KizunaMaxPerfectAvoid);
	}

	FluctuateTrust(btl::TrustFluctuateType_KizunaMax);

	Flags.Set(btl::CharacterFlag_KizunaMax);
}

void btl::Character::AddKizunaStage(int32 InAddStage)
{
	uint32 Stage = mm::Math::Clamp((int32)GetKizunaStage() + InAddStage, 0, (int32)btl::KIZUNA_STAGE_MAX);

	if (not IsDummyGroup())
	{
		GetGroup()->GetBlade().GetKizunaGauge().SetStage(Stage, 0.5f);
	}
}

void btl::Character::SelectChainAttackSlotProc()
{
	ChainAttackSlotSelect = NO_INDEX;

	if (not IsControlCharacter())
	{
		return;
	}

	if (not btl::ChainAttackManager::IsSelectAction())
	{
		return;
	}

	uint32 BladeSlot = NO_INDEX;

	if (btl::BattleGlobal::IsPlayerAutoOperate())
	{
		GfDataObjAcc DataAcc(ObjHandle);
		uint32 ActiveBladeSlot = DataAcc.GetActiveBladeSlot();

		ChainAttackAutoSelectElapsed += DeltaRealTime;

		if (ChainAttackAutoSelectElapsed >= 1.5f)
		{
			ChainAttackAutoSelectElapsed -= 0.25f;

			if (ObjId == GfDriverId_Rex and (ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_PNEUMA or btl::BattleGlobal::IsAwakening()))
			{
				ChainAttackSlotSelect = btl::BattleGlobal::GetHomuraSlot();

				return;
			}
			else if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(btl::ChainAttackManager::GetTargetObjHandle()))
			{
				uint32 GroupIndex = GetGroupIndex();

				if (GroupIndex != NO_INDEX)
				{
					GfAttributeBitmap PriorityAttributeBitmaps[4];
					GfAttributeBitmap ResistantAttributeBitmap = TargetCharacter->GetParameter()->GetResistantAttributeBitmap();
					uint8 ResistantAttributeMaxHp = btl::BalanceAccess::GetResistantAttributeMaxHp();

					PriorityAttributeBitmaps[3].Set();

					for (uint32 i = GfAttribute_Fire; i <= GfAttribute_Dark; ++i)
					{
						GfAttribute Attribute = (GfAttribute)i;

						if (not ResistantAttributeBitmap.Test(Attribute))
						{
							continue;
						}

						int32 ResistantAttributeHp = ResistantAttributeMaxHp - TargetCharacter->GetElementalCombo().GetResistantAttributeDamage(Attribute);

						if (ResistantAttributeHp < 1)
						{
							continue;
						}

						GfAttribute AntiAttribute = btl::Utility::GetAntiAttribute(Attribute);

						if (AntiAttribute == GfAttribute_None)
						{
							continue;
						}

						uint32 PriorityIndex = 2;

						if (ResistantAttributeHp == 1)
						{
							PriorityIndex = 1;
						}
						else if (ResistantAttributeHp == 2)
						{
							PriorityIndex = 0;
						}

						PriorityAttributeBitmaps[PriorityIndex].Set(AntiAttribute);
					}

					GfAttribute SlotAttributes[GF_DRIVER_BLADE_SLOT_MAX] = {};

					for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
					{
						uint32 IterBladeSlot = i;

						if (ObjId == GfDriverId_Rex and i == btl::BattleGlobal::GetHomuraSlot() and btl::BattleGlobal::IsHikari())
						{
							IterBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
						}

						IterBladeSlot = DataAcc.GetCurrentBladeSlot(IterBladeSlot);

						if (btl::ChainAttackManager::GetArtsRecast(GroupIndex, IterBladeSlot) >= 1.0f)
						{
							SlotAttributes[i] = DataAcc.GetAttribute(IterBladeSlot);
						}
					}

					for (uint32 i = 0; i < mm::CountOf(PriorityAttributeBitmaps); ++i)
					{
						mm::InlineVector<uint32, GF_DRIVER_BLADE_SLOT_MAX> CandidateSlots;

						for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
						{
							if (SlotAttributes[j] != GfAttribute_None and PriorityAttributeBitmaps[i].Test(SlotAttributes[j]))
							{
								CandidateSlots.Add(j);
							}
						}

						if (not CandidateSlots.IsEmpty())
						{
							BladeSlot = CandidateSlots.Rand();

							break;
						}
					}
				}
			}

			if (BladeSlot == NO_INDEX)
			{
				BladeSlot = mm::ThreadRand::IntExc(GF_DRIVER_BLADE_SLOT_MAX);
			}
		}

		if (BladeSlot == NO_INDEX)
		{
			return;
		}
	}
	else
	{
		ChainAttackAutoSelectElapsed = 0.0f;

		uint32 SlotIndex = 0;

		if (IsInputButton(GfPcInput_BattleArt1))
		{
			SlotIndex = 0;
		}
		else if (IsInputButton(GfPcInput_BattleArt2))
		{
			SlotIndex = 1;
		}
		else if (IsInputButton(GfPcInput_BattleArt3))
		{
			SlotIndex = 2;
		}
		else
		{
			return;
		}

		uint32 GroupIndex = GetGroupIndex();

		if (GroupIndex == NO_INDEX)
		{
			return;
		}

		BladeSlot = btl::Utility::GetBladeSlot(GroupIndex, SlotIndex);

		if (BladeSlot == NO_INDEX)
		{
			return;
		}
	}

	if (ObjId == GfDriverId_Rex)
	{
		GfDataObjAcc DataAcc(ObjHandle);

		if (DataAcc.GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_PNEUMA or btl::BattleGlobal::IsAwakening())
		{
			if (BladeSlot != btl::BattleGlobal::GetHomuraSlot())
			{
				return;
			}
		}
	}

	ChainAttackAutoSelectElapsed = 0.0f;
	ChainAttackSlotSelect = BladeSlot;
}

void btl::Character::UpdateCameraFade()
{
	GfObjAcc ObjAcc(ObjHandle);

	ObjAcc.SetFlag(GfObjFlag_CameraFadeDisableForBattle, CameraFadeDisableFlags.TestAny());
}

void btl::Character::ResetAllEffect()
{
	Parameter->ClearAllResistantAttribute();
	Parameter->ClearAllBuff();
	Parameter->ClearFightCombo();
	Parameter->ClearPerfectAvoid();
	Parameter->SetAngry(false);
	Parameter->ResetSpecialEnhanceRate(true);
	Parameter->EndMindEye(false);

	ElementalComboManager.Reset(false);

	CancelButtonChallenge();

	FullBurstState = NO_INDEX;
	FullBurstElapsed = 0.0f;
}

void btl::Character::UpdateSpecialEnhance()
{
	if (not IsBattle())
	{
		return;
	}

	if (not IsForward())
	{
		return;
	}

	if (IsDead())
	{
		return;
	}

	mm::InlineVector<btl::Character*, btl::CHARACTER_MAX> PartyCharacters;

	btl::CharacterManager::GetCharacterList(PartyCharacters, ObjHandle, btl::CharacterListMode_Friend, btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward);

	btl::EnhanceEffect EnhanceEffect;

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyCloseDamageTakenDown))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			if (Character != this)
			{
				if (btl::Utility::CheckInRange(Position, Character, 5.0f, false))
				{
					Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyCloseDamageTakenDown, EnhanceEffect.Rate, 0);
				}
			}
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_HateReductionUp))
	{
		Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_HateReductionUp, EnhanceEffect.Rate, 0);
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_HealPotionTimeoutUp))
	{
		btl::BattleGlobal::AddHealPotionExtraDuration(EnhanceEffect.Rate);
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyDamageUpOnWeakAttribute))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDamageUpOnWeakAttribute, EnhanceEffect.Rate, EnhanceEffect.Value);
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyBlowOnHit))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyBlowOnHit, EnhanceEffect.Rate, EnhanceEffect.Value);
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyDamageUpRising))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDamageUpRising, EnhanceEffect.Rate, EnhanceEffect.Value);
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyDebuffResistUp))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDebuffResistUp, EnhanceEffect.Rate, EnhanceEffect.Value);
		}
	}

	if (IsKizunaMax())
	{
		if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_KizunaMaxPartyDamageTakenDown))
		{
			for (btl::Character* Character : PartyCharacters)
			{
				Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyDamageTakenDown, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}

		if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_KizunaMaxPartyAttackRangeDamageUp))
		{
			for (btl::Character* Character : PartyCharacters)
			{
				Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyAttackRangeDamageUp, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}

		if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_KizunaMaxPartyHealUp))
		{
			for (btl::Character* Character : PartyCharacters)
			{
				Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyHealUp, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}

		if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_EnemyRecastRechargeDown))
		{
			float Rate = mm::Math::Max(1.0f - EnhanceEffect.Rate, 0.0001f);

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Foe,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
				[&](btl::Character* IterCharacter)
			{
				IterCharacter->GetParameter()->MinSpecialEnhanceRate(btl::SpecialEnhanceType_EnemyRecastRechargeDown, Rate, 0);

				return false;
			});
		}

		if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_KizunaMaxPartyDamageUp))
		{
			for (btl::Character* Character : PartyCharacters)
			{
				Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyDamageUp, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}

		if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_KizunaMaxCriticalRateUp))
		{
			for (btl::Character* Character : PartyCharacters)
			{
				Character->GetParameter()->AddSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxCriticalRateUp, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyRangeDamageUp))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			if (btl::Utility::CheckInRange(Position, Character, EnhanceEffect.Value, false))
			{
				Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyRangeDamageUp, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyRangeDamageTakenDown))
	{
		for (btl::Character* Character : PartyCharacters)
		{
			if (btl::Utility::CheckInRange(Position, Character, EnhanceEffect.Value, false))
			{
				Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_PartyRangeDamageTakenDown, EnhanceEffect.Rate, EnhanceEffect.Value);
			}
		}
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_PartyGaugeLimitUp))
	{
		btl::CharacterManager::AddPartyGaugeLimit(mm::Math::Trunc(EnhanceEffect.Rate));
	}
}

void btl::Character::SendPowerProc()
{
	if (SendPowerState == NO_INDEX)
	{
		return;
	}

	bool bEnd = false;

	switch (SendPowerState)
	{
		case 0:
		{
			TurnToObject(GetBuddyObjHandle());

			btl::AnimationResult AnimationResult = SetAnimation(btl::AnimationType_SendPower);

			if (AnimationResult == btl::AnimationResult_Error)
			{
				SendPowerState = NO_INDEX;

				break;
			}
			else if (AnimationResult == btl::AnimationResult_Ok)
			{
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

				if (GfComAsm* AsmComponent = GetAsmComponent())
				{
					AsmComponent->SetVariableFloat("V_turn", 0.0f);
				}
			}

			SendPowerState = 1;

			break;
		}
		case 1:
		{
			if (Animation != btl::AnimationType_SendPower)
			{
				bEnd = true;

				break;
			}

			if (not mm::String::Equals(GetAnimationState(), "S_send_01"))
			{
				break;
			}

			SendPowerState = 2;

			[[fallthrough]];
		}
		case 2:
		{
			if (Animation != btl::AnimationType_SendPower)
			{
				bEnd = true;

				break;
			}

			btl::Character* BuddyCharacter = GetBuddyCharacter();

			if (not BuddyCharacter)
			{
				ExitSendPowerProc(1.0f);

				break;
			}

			if (GfComAsm* AsmComponent = GetAsmComponent())
			{
				float DeltaFrame = GetDeltaFrame(true);
				float Angle = btl::Utility::CalcAngle(Direction, btl::Utility::GetDirectionXZ(Position, BuddyCharacter->Position), true);
				float NewAngleGrad = mm::Math::RadToGrad(Angle);
				float AngleGrad;

				if (AsmComponent->GetVariableFloat("V_turn", AngleGrad))
				{
					float RotationLimit = DeltaFrame * mm::Math::DegToGrad(2.0f);

					NewAngleGrad = AngleGrad + mm::Math::Clamp(NewAngleGrad - AngleGrad, -RotationLimit, RotationLimit);
				}

				AsmComponent->SetVariableFloat("V_turn", mm::Math::Clamp(NewAngleGrad, -100.0f, 100.0f));

				if (mm::Math::Abs(Angle) < mm::Math::DegToRad(80.0f))
				{
					SendPowerTurnElapsedFrame = 0.0f;
				}
				else
				{
					SendPowerTurnElapsedFrame += DeltaFrame;

					if (SendPowerTurnElapsedFrame >= 15.0f)
					{
						ExitSendPowerProc(1.0f);

						break;
					}
				}
			}

			if (ActionFlags.Test(btl::ActionFlag_ExitSendPower) or not BuddyCharacter->IsBattle())
			{
				ExitSendPowerProc(1.0f);

				break;
			}

			break;
		}
		case 3:
		{
			if (Animation != btl::AnimationType_SendPower or SetAnimation(btl::AnimationType_SendPowerEnd) == btl::AnimationResult_Error)
			{
				bEnd = true;

				break;
			}

			AnimationSpeed = SendPowerExitSpeed;
			SendPowerState = 4;

			break;
		}
		case 4:
		{
			if (Animation != btl::AnimationType_SendPowerEnd)
			{
				bEnd = true;

				break;
			}

			if (not IsAnimationEnd())
			{
				break;
			}

			if (SetAnimation(btl::AnimationType_WeaponInIdle) == btl::AnimationResult_Error)
			{
				SetAnimation(btl::AnimationType_WeaponOutIdle);
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			bEnd = true;

			break;
		}
	}

	if (bEnd)
	{
		SendPowerState = NO_INDEX;
		SendPowerExitSpeed = 1.0f;
		SendPowerTurnElapsedFrame = 0.0f;
	}
}

void btl::Character::ExitSendPowerProc(float InSpeed)
{
	if (SendPowerState == 0)
	{
		SendPowerState = NO_INDEX;
		SendPowerExitSpeed = 1.0f;
		SendPowerTurnElapsedFrame = 0.0f;
	}
	else if (mm::OneOf(SendPowerState, 1, 2))
	{
		SendPowerState = 3;
		SendPowerExitSpeed = InSpeed;
	}
}

void btl::Character::EnhanceTimerUpdate()
{
	if (not IsForward())
	{
		return;
	}

	if (IsDead())
	{
		mm::Mem::Zero(EnhanceTimers);

		FinalizeArtsEffect(true);

		return;
	}

	float DeltaTime = GetDeltaTime(false, true);
	btl::EnhanceEffect EnhanceEffect;

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_MoveHeal)
		and (Action == btl::ActionType_Move or mm::OneOf(Animation, btl::AnimationType_MoveForward, btl::AnimationType_MoveBackward, btl::AnimationType_Run)))
	{
		EnhanceTimers[0] += DeltaTime;

		if (EnhanceTimers[0] >= 1.0f)
		{
			EnhanceTimers[0] -= 1.0f;

			if (EnhanceEffect.Rate > 0.0f)
			{
				HealHpRate(mm::Math::FNext(EnhanceEffect.Rate), btl::DirectDamageType_Hp, this);
			}

			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[0] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_GuardHealAttackedArtsRecastUp))
	{
		EnhanceTimers[1] += DeltaTime;

		float Threshold = ml::FrameToTime(EnhanceEffect.Value);

		if (EnhanceTimers[1] >= Threshold)
		{
			EnhanceTimers[1] -= Threshold;

			if (EnhanceEffect.Rate > 0.0f)
			{
				HealHpRate(mm::Math::FNext(EnhanceEffect.Rate), btl::DirectDamageType_Hp, this);
			}

			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[1] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_TimerHateUp))
	{
		EnhanceTimers[2] += DeltaTime;

		if (EnhanceTimers[2] >= 1.0f)
		{
			EnhanceTimers[2] -= 1.0f;

			Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_HateUp, EnhanceEffect.Rate, 0);

			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[2] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_TimerKizunaMaxPartyHeal)
		and IsKizunaMax())
	{
		EnhanceTimers[3] += DeltaTime;

		float Threshold = ml::FrameToTime(EnhanceEffect.Value);

		if (EnhanceTimers[3] >= Threshold)
		{
			EnhanceTimers[3] -= Threshold;

			if (EnhanceEffect.Rate > 0.0f)
			{
				HealFriendHpRate(mm::Math::FNext(EnhanceEffect.Rate), btl::DirectDamageType_Hp, this);
			}

			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[3] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_TimerHateUpAttackHateUp))
	{
		EnhanceTimers[4] += DeltaTime;

		if (EnhanceTimers[4] >= 1.0f)
		{
			EnhanceTimers[4] -= 1.0f;

			Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_HateUp, EnhanceEffect.Value, 0);

			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[4] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_TimerHpLessEqualHeal)
		and Parameter->GetHpRate() <= (EnhanceEffect.Rate / 100.0f))
	{
		EnhanceTimers[5] += DeltaTime;

		if (EnhanceTimers[5] >= 1.0f)
		{
			EnhanceTimers[5] -= 1.0f;

			if (EnhanceEffect.Rate > 0.0f)
			{
				HealHpRate(mm::Math::FNext(EnhanceEffect.Rate), btl::DirectDamageType_Hp, this);
			}

			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[5] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_TimerHpHeal))
	{
		EnhanceTimers[6] += DeltaTime;

		float Threshold = ml::FrameToTime(EnhanceEffect.Value);

		if (EnhanceTimers[6] >= Threshold)
		{
			EnhanceTimers[6] -= Threshold;

			HealHpRate(mm::Math::FNext(EnhanceEffect.Rate), btl::DirectDamageType_Hp, this);
			DispEnhanceName(EnhanceEffect);
		}
	}
	else
	{
		EnhanceTimers[6] = 0.0f;
	}

	if (Parameter->GetEnhanceEffect(EnhanceEffect, btl::EnhanceType_AwakeningDriver)
		and IsAwakening())
	{
		EnhanceTimers[7] += DeltaTime;

		if (EnhanceTimers[7] >= 1.0f)
		{
			EnhanceTimers[7] -= 1.0f;

			Parameter->AddSpecialEnhanceRate(btl::SpecialEnhanceType_HateUp, EnhanceEffect.Value, 0);
		}
	}
	else
	{
		EnhanceTimers[7] = 0.0f;
	}
}

void btl::Character::ResetDelayAttack()
{
	DelayAttackRemaining = -1.0f;
	bDelayAttack = false;
}

void btl::Character::AttackUpdate()
{
	if (IsDead())
	{
		if (IsForward()
			and not AttackFlags.Test(btl::AttackFlag_NotifyDead)
			and not btl::BattleGlobal::IsGameOver()
			and not Parameter->IsLimitHp()
			and not Flags.Test(btl::CharacterFlag_Escape))
		{
			GfObjHandle KillerObjHandle;

			if (btl::Character* KillerCharacter = btl::CharacterManager::GetCharacter(KillerCharacterHandle))
			{
				KillerObjHandle = KillerCharacter->GetObjHandle();
			}

			GfMsgObjNotifyDead NotifyDeadMsg;

			NotifyDeadMsg.SrcObjHandle = KillerObjHandle;

			if (KillerObjHandle)
			{
				NotifyDeadMsg.Type = GfDeadType_Battle;
				NotifyDeadMsg.bVolumeFade = true;
			}
			else
			{
				NotifyDeadMsg.Type = GfDeadType_FallIntoColi;
			}

			NotifyDeadMsg.Attribute = KillerAttribute;

			if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
			{
				PropertyComponent->OnDead(NotifyDeadMsg);
			}
		}

		DeadProc();
	}
	else
	{
		AttackFlags.Clear(btl::AttackFlag_NotifyDead);
		AttackFlags.Clear(btl::AttackFlag_DeadProc);

		bDeadWarp = false;
	}

	if (BackAttackerCharacterHandle)
	{
		BackAttackerRemaining -= GetDeltaRealFrame();

		if (BackAttackerRemaining <= 0.0f)
		{
			BackAttackerCharacterHandle = btl::CharacterHandle();
		}
	}

	if (IsForward() and not btl::ChainAttackManager::IsProc(false) and GetBuddyCharacter())
	{
		if (btl::GroupData* Group = GetGroup())
		{
			if (Group->IsNeedArtsPermit() and Group->IsArtsPermit())
			{
				if (StartBladeArts(NO_INDEX, false, false))
				{
					Group->SetArtsExec();
				}
			}
		}
	}

	if (DelayAttackRemaining > 0.0f)
	{
		DelayAttackRemaining -= GetDeltaTime(true, true);

		if (DelayAttackRemaining <= 0.0f)
		{
			if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle))
			{
				if (not TargetCharacter->IsDead())
				{
					btl::ArtsSlotData& ArtsSlot = GetArtsSlot(DelayAttackArtsSlotIndex, bDelayAttackAutoAttack);
					const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

					bDelayAttack = true;

					AttackProc(ArtsSlot, ArtsData, DelayAttackArtsTimingIndex, AttackTargetObjHandle, btl::AttackHandle(), nullptr, nullptr, true);
				}
			}

			ResetDelayAttack();
		}
	}
}

void btl::Character::AttackProc(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, GfObjHandle InTargetObjHandle, btl::AttackHandle InAttackHandle, const mm::Vec3* InPosition, const mm::Vec3* InDirection, bool bInLastAttack)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return;
	}

	if (not InAttackHandle)
	{
		InAttackHandle = AttackHandle;
	}

	switch (InArtsData.GetArtsType())
	{
		case GfArtsType_Summon:
		{
			SummonProc(InArtsData);

			return;
		}
		case GfArtsType_Reinforcements:
		{
			JoinProc(InArtsData.GetRadius(), InArtsData.IsCallEnemy());

			return;
		}
		case GfArtsType_Guard:
		{
			AttackFlags.Set(btl::AttackFlag_CancelCombo);

			return;
		}
	}

	bool bLastDamageTiming = false;

	if (bInLastAttack)
	{
		if (InTimingIndex >= InArtsData.GetLastDamageTimingIndex())
		{
			bLastDamageTiming = true;
		}

		if (InArtsData.GetType() == btl::ArtsDataType_SpAttack)
		{
			if (btl::SpAttackManager::IsLastAttackDriver(ObjHandle) != IsDriver())
			{
				bLastDamageTiming = false;
			}
		}
	}

	mm::InlineVector<GfObjHandle, btl::HIT_TARGET_MAX> HitTargetObjHandles;
	mm::InlineVector<GfObjHandle, btl::HIT_TARGET_MAX> HitObjHandles;

	CheckHitTarget(HitTargetObjHandles, InArtsData, InTargetObjHandle, InAttackHandle, InPosition, InDirection, false);

	bool bChainAttack = btl::ChainAttackManager::IsProc(true);
	bool bAddDriverArtsRecast = not bChainAttack and IsPlayer() and IsForward() and InArtsData.IsAutoAttack();
	bool bAddBladeArtsRecast = not bChainAttack and IsPlayer() and IsForward();
	float HitWeightRate = InArtsData.GetTimingHitWeightRate(InTimingIndex);
	bool bAnyHit = false;
	bool bAnyKill = false;

	for (uint32 i = 0; i < HitTargetObjHandles.GetSize(); ++i)
	{
		GfObjHandle HitTargetObjHandle = HitTargetObjHandles[i];
		btl::Character* HitTargetCharacter = btl::CharacterManager::GetCharacter(HitTargetObjHandle);

		if (not HitTargetCharacter)
		{
			continue;
		}

		if (HitTargetCharacter->IsDead())
		{
			continue;
		}

		btl::AttackPosition HitTargetAttackPosition;

		if (HitTargetObjHandle == AttackTargetObjHandle)
		{
			HitTargetAttackPosition = AttackPosition;
		}
		else
		{
			HitTargetAttackPosition = CheckAttackPosition(HitTargetObjHandle, true, nullptr);
		}

		btl::NotifyDamageData DamageData;

		DamageData.SourceCharacter = this;
		DamageData.ArtsData = &InArtsData;
		DamageData.ArtsSlot = &InArtsSlot;
		DamageData.ArtsTimingIndex = InTimingIndex;
		DamageData.AttackHandle = InAttackHandle;
		DamageData.HitWeightRate = HitWeightRate;
		DamageData.AttackPosition = HitTargetAttackPosition;

		if (AttackRandomElapsed < 0.7f)
		{
			DamageData.HitPositionRandomness = 1.0f - (AttackRandomElapsed / 0.7f);
		}

		DamageData.bNormalAttack = InArtsData.IsAutoAttack();
		DamageData.bHitEffect = AttackFlags.Test(btl::AttackFlag_HitEffect);
		DamageData.bLastDamageTiming = bLastDamageTiming;
		DamageData.bMainTarget = HitTargetObjHandle == InTargetObjHandle;

		btl::DamageResult DamageResult = CalcDamage(HitTargetObjHandle, HitTargetAttackPosition, InArtsSlot, InArtsData, InTimingIndex, InAttackHandle, HitTargetObjHandles.GetSize(), bLastDamageTiming);

		DamageData.CriticalChainCount = CriticalChainCount;

		bool bReflect = false;
		bool bFightCombo = false;

		if (DamageResult.Flags.Test(btl::DamageResultFlag_Miss))
		{
			FluctuateKizuna(btl::KizunaFluctuateType_SufferAvoid, 1.0f);

			if (IsForward())
			{
				if (HitTargetCharacter->Parameter->GetArtsEffect() == btl::ArtsEffectType_Blow)
				{
					SetReaction(btl::ReactionType_Blow, 1, HitTargetCharacter, true, nullptr, nullptr, true);
				}
				else if (HitTargetCharacter->Parameter->GetArtsEffect() == btl::ArtsEffectType_Rising)
				{
					btl::ReactionResistType ResistType;

					if (HitTargetCharacter->CheckFightCombo(ObjHandle, btl::FightComboType_Rising, true, ResistType))
					{
						SetFightCombo(btl::FightComboType_Rising, btl::CharacterHandle(), true, ResistType, nullptr, btl::AttackHandle());
					}
				}
			}
		}
		else if (not DamageResult.Flags.Test(btl::DamageResultFlag_Heal))
		{
			if (mm::OneOf(InArtsData.GetArtsType(), GfArtsType_Physical, GfArtsType_Ether))
			{
				if (HitTargetCharacter->Parameter->GetArtsEffect() == btl::ArtsEffectType_Reflect)
				{
					bReflect = true;
				}
				else if (DamageResult.Flags.Test(btl::DamageResultFlag_Guard))
				{
					GfAttribute ArtsAttribute = GetArtsAttribute(InArtsData, InAttackHandle);

					if (HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_GuardReflectAttribute + (uint32)ArtsAttribute) > 0.0f)
					{
						bReflect = true;
					}
					else if (HitTargetCharacter->IsAwakening())
					{
						bReflect = true;
					}
				}

				if (not bReflect)
				{
					bReflect = HitTargetCharacter->CheckRandSatisfyEnhanceCondition(btl::EnhanceType_ReflectAttack);
				}

				if (bReflect)
				{
					bReflect = not CheckRandSatisfyEnhanceCondition(btl::EnhanceType_NullifyReflect);
				}

				if (bReflect)
				{
					HitTargetCharacter->CreateReflectEffect(this);

					DamageResult.Flags.Clear(btl::DamageResultFlag_Execution);

					float ReflectDamageRate = HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ReflectDamageUp);

					if (ReflectDamageRate != 0.0f)
					{
						DamageResult.Damage = mm::Math::Clamp(mm::Math::Trunc((ReflectDamageRate + 1.0f) * DamageResult.Damage), 1, btl::DAMAGE_MAX);
					}

					if (btl::BattleGlobal::CheckOnceSe(btl::OnceSeType_Reflect))
					{
						PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_Reflect, nullptr, true);
					}
				}

				DamageResult.Flags.Set(btl::DamageResultFlag_Reflect, bReflect);
			}

			if (not bReflect)
			{
				DamageData.FightComboType = CheckFightCombo(HitTargetObjHandle, InArtsData, InTimingIndex, DamageData.ReactionResistType);

				if (DamageData.FightComboType != btl::FightComboType_None and DamageData.ReactionResistType == btl::ReactionResistType_Resist)
				{
					if (btl::BattleGlobal::GetAttackFutureViewResult(InAttackHandle) == btl::FutureViewResult_Ensure)
					{
						DamageData.ReactionResistType = btl::ReactionResistType_None;
					}
				}

				if (DamageData.FightComboType != btl::FightComboType_None and DamageData.ReactionResistType == btl::ReactionResistType_None)
				{
					bFightCombo = true;

					FluctuateKizuna(btl::KizunaFluctuateType_FightCombo, 1.0f);

					if (DamageData.FightComboType == btl::FightComboType_Smash)
					{
						FluctuatePartyGauge(btl::PartyGaugeFluctuateType_FightCombo);
					}
				}

				btl::BuffType DebuffType = InArtsData.GetDebuff();

				if (DebuffType != btl::BuffType_None)
				{
					btl::ElementalEffectType ElementalEffectType = btl::ElementalEffectType_None;

					switch (DebuffType)
					{
						case btl::BuffType_Stench:
							ElementalEffectType = btl::ElementalEffectType_SealStench;
							break;
						case btl::BuffType_ShackleDriver:
							ElementalEffectType = btl::ElementalEffectType_SealShackleDriver;
							break;
						case btl::BuffType_ShackleBlade:
							ElementalEffectType = btl::ElementalEffectType_SealShackleBlade;
							break;
					}

					if (ElementalEffectType != btl::ElementalEffectType_None and ElementalEffectType == btl::DataManager::GetElementalEffectType())
					{
						DispElementalEffectUI(ElementalEffectType);
					}
					else if (mm::OneOf(InArtsData.GetArtsType(), GfArtsType_Physical, GfArtsType_Ether, GfArtsType_Buff, GfArtsType_Debuff))
					{
						DamageData.DebuffType = DebuffType;
						DamageData.bDebuffResist = false;

						bool bDebuff = true;

						if (not BTL_Buff_Buff(DebuffType))
						{
							if (IsPlayer() and btl::ChainAttackManager::IsProc(false))
							{
								bDebuff = false;
							}
							else if (HitTargetCharacter->IsAwakening())
							{
								bDebuff = false;
							}
							else if (DebuffType == btl::BuffType_Doom and HitTargetCharacter->GetParameter()->GetAttribute() == GfAttribute_Dark)
							{
								bDebuff = false;
							}
							else if (HitTargetCharacter->IsDriver() and HitTargetCharacter->IsAlwaysHikari())
							{
								bDebuff = false;
							}
							else if (btl::BattleGlobal::GetAttackFutureViewResult(InAttackHandle) != btl::FutureViewResult_Ensure)
							{
								float DebuffRate = BTL_Buff_BaseProb(DebuffType) / 100.0f;
								float LuckRatio = (Parameter->GetLuck() + 50.0f) / (HitTargetCharacter->Parameter->GetLuck() + 50.0f);

								if (LuckRatio > 1.0f or not HitTargetCharacter->IsPlayer() or HitTargetCharacter->IsBattle())
								{
									DebuffRate *= LuckRatio;
								}

								switch (DebuffType)
								{
									case btl::BuffType_Taunt:
										DebuffRate *= 1.0f - HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_TauntResistUp);
										break;
									case btl::BuffType_Stench:
										DebuffRate *= 1.0f - HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_StenchResistUp);
										break;
									case btl::BuffType_ShackleDriver:
										DebuffRate *= 1.0f - HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ShackleDriverResistUp);
										break;
									case btl::BuffType_ShackleBlade:
										DebuffRate *= 1.0f - HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ShackleBladeResistUp);
										break;
									case btl::BuffType_NullifyHeal:
										DebuffRate *= 1.0f - HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_NullifyHealResistUp);
										break;
									case btl::BuffType_Doom:
										DebuffRate *= 1.0f - HitTargetCharacter->SatisfyEnhanceCondition(btl::EnhanceType_DoomResistUp);
										break;
								}

								DebuffRate *= 1.0f - HitTargetCharacter->Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDebuffResistUp);
								bDebuff = DebuffRate >= mm::ThreadRand::Float();
							}
						}

						if (bDebuff)
						{
							DamageData.bDebuffResist = false;
							DamageData.DebuffDurationRate = 1.0f + SatisfyEnhanceCondition(btl::EnhanceType_BuffDurationUp);
						}
						else
						{
							DamageData.bDebuffResist = true;
						}
					}
				}
			}

			if (IsForward())
			{
				if (HitTargetCharacter->Parameter->GetArtsEffect() == btl::ArtsEffectType_Blow)
				{
					SetReaction(btl::ReactionType_Blow, 1, HitTargetCharacter, true, nullptr, nullptr, true);
				}
				else if (HitTargetCharacter->Parameter->GetArtsEffect() == btl::ArtsEffectType_Rising)
				{
					btl::ReactionResistType ResistType;

					if (HitTargetCharacter->CheckFightCombo(ObjHandle, btl::FightComboType_Rising, true, ResistType))
					{
						SetFightCombo(btl::FightComboType_Rising, btl::CharacterHandle(), true, ResistType, nullptr, btl::AttackHandle());
					}
				}

				uint32 BlowLevel = 0;
				float BlowHitRate = HitTargetCharacter->Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyBlowOnHit, &BlowLevel);

				if (BlowHitRate > 0.0f and BlowHitRate >= mm::ThreadRand::Float())
				{
					SetReaction(btl::ReactionType_Blow, BlowLevel, HitTargetCharacter, true, nullptr, nullptr, true);
				}

				btl::EnhanceEffect EnhanceEffect;

				if (HitTargetCharacter->CheckRandSatisfyEnhanceCondition(EnhanceEffect, btl::EnhanceType_KnockbackOnHit))
				{
					SetReaction(btl::ReactionType_Knockback, EnhanceEffect.Value, HitTargetCharacter, true, nullptr, nullptr, true);
				}
			}
		}

		if (bLastDamageTiming
			and InArtsData.IsArt()
			and not DamageResult.Flags.Test(btl::DamageResultFlag_Miss)
			and DamageResult.Attribute != GfAttribute_None
			and InAttackHandle
			and HitTargetObjHandle == btl::BattleGlobal::GetAttackMainTargetHandle(InAttackHandle))
		{
			if (btl::ChainAttackManager::IsProc(true))
			{
				if (btl::BattleGlobal::IsEnableResistantAttributeBreakDamage(InAttackHandle))
				{
					btl::BattleGlobal::SetResistantAttributeBreakDamageEnd(InAttackHandle);

					GfAttribute Attribute = ObjId == GfBladeId_Pneuma ? GfAttribute_COUNT : DamageResult.Attribute;

					HitTargetCharacter->GetElementalCombo().ResistantAttributeBreakDamage(Attribute, this, true, false);

					if (IsDriver())
					{
						HitTargetCharacter->GetElementalCombo().ResistantAttributeBreakDamage(Attribute, this, false, false);
						HitTargetCharacter->GetElementalCombo().ResistantAttributeBreakDamage(Attribute, this, false, false);
					}
				}
			}
			else if (btl::BattleGlobal::IsEnableAddAttributeAttack(InAttackHandle))
			{
				if (uint32 AttributeAddCount = InArtsData.GetAttributeAddCount())
				{
					btl::AttackHandle DamageAttackHandle = InAttackHandle;

					if (DamageResult.Flags.Test(btl::DamageResultFlag_Heal))
					{
						DamageAttackHandle = btl::AttackHandle();
					}

					btl::BattleGlobal::SetEnableAddAttributeAttack(InAttackHandle, false);

					AttributeAddCount += SatisfyEnhanceCondition(btl::EnhanceType_ArtsAttributeAddUp);

					uint32 AdvanceStage = 0;

					switch (InArtsData.GetType())
					{
						case btl::ArtsDataType_Blade:
							AdvanceStage = InArtsSlot.GetIndex() + 1;
							break;
						case btl::ArtsDataType_Enemy:
						case btl::ArtsDataType_SpAttack:
							AdvanceStage = 100;
							break;
					}

					HitTargetCharacter->GetElementalCombo().AddElement(Handle, DamageResult.Attribute, AttributeAddCount, DamageAttackHandle, AdvanceStage);
				}
			}
		}

		if (bReflect)
		{
			DamageData.SourceCharacter = HitTargetCharacter;
			DamageData.AttackHandle = btl::BattleGlobal::CreateAttackData(ObjHandle);
			DamageData.HitPositionRandomness = 0.0f;

			NotifyDamage(DamageData, DamageResult, InPosition);
		}
		else
		{
			AttackRandomElapsed = 0.0f;

			HitTargetCharacter->NotifyDamage(DamageData, DamageResult, InPosition);
		}

		if (not IsPlayer() and HitTargetCharacter->IsPlayer() and not bReflect)
		{
			FluctuateHate(btl::HateFluctuateType_Attack, HitTargetCharacter, DamageResult.Damage + DamageResult.ArmorDamage, 0);
		}

		if (not DamageResult.Flags.Test(btl::DamageResultFlag_Miss))
		{
			if (bAddDriverArtsRecast and HitTargetObjHandle == AttackTargetObjHandle)
			{
				if (HitWeightRate > 0.0f)
				{
					float Recast = (HitWeightRate * InArtsData.GetRecast(1)) + 0.00001f;

					AddSlotRecast(ARTS_SLOT_ALL, Recast, false, false);
				}
			}

			if (bAddBladeArtsRecast and bFightCombo)
			{
				switch (DamageData.FightComboType)
				{
					case btl::FightComboType_Break:
						AddBladeArtsRecast(btl::BladeArtsRecastType_Break, 0.0f);
						break;
					case btl::FightComboType_Down:
						AddBladeArtsRecast(btl::BladeArtsRecastType_Down, 0.0f);
						break;
					case btl::FightComboType_Rising:
						AddBladeArtsRecast(btl::BladeArtsRecastType_Rising, 0.0f);
						break;
					case btl::FightComboType_Smash:
						AddBladeArtsRecast(btl::BladeArtsRecastType_Smash, 0.0f);
						break;
				}
			}

			if (DamageResult.Flags.Test(btl::DamageResultFlag_Critical))
			{
				FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Critical);
			}

			bool bRepel = false;

			if (DamageResult.Flags.Test(btl::DamageResultFlag_Guard))
			{
				if (not InArtsData.IsNoRepel() and InArtsData.GetArtsType() != GfArtsType_Ether)
				{
					if (SatisfyEnhanceCondition(btl::EnhanceType_EnemyGuardNoRepel) <= 0.0f)
					{
						if (not HasActionCommand(btl::ActionCommandType_AttackRepelled))
						{
							if (btl::ActionCommand* ActionCommand = GetFreeActionCommand())
							{
								InitializeAttackRepelledCommand(*ActionCommand);
							}
						}

						bRepel = true;
					}
				}
			}

			if (not bReflect)
			{
				if (DamageResult.Flags.Test(btl::DamageResultFlag_Critical))
				{
					FluctuateKizuna(btl::KizunaFluctuateType_Critical, 1.0f);
				}

				if (InArtsData.IsArt() and DamageResult.Flags.Test(btl::DamageResultFlag_WeakAttribute))
				{
					FluctuateKizuna(btl::KizunaFluctuateType_WeakAttribute, HitWeightRate);
				}

				if (DamageResult.Flags.Test(btl::DamageResultFlag_Guard))
				{
					FluctuateKizuna(btl::KizunaFluctuateType_SufferGuard, 1.0f);
				}

				if (btl::BattleGlobal::IsAchieveBackAttack(InAttackHandle))
				{
					AchieveCondition(btl::AchievementType_BackAttack);

					btl::BattleGlobal::SetAchieveBackAttack(InAttackHandle, false);
				}

				uint32 DirectorId = InArtsData.GetTimingHitDirectorId(InTimingIndex);

				if (DirectorId and IsControlCharacterGroup())
				{
					if (not bRepel)
					{
						if (uint32 DirectorType = BTL_HitDirection_DirectType(DirectorId))
						{
							if (uint32 StopFrame = BTL_HitDirection_DirectFrm(DirectorId))
							{
								float StopTime = ml::FrameToTime(StopFrame);

								if (DirectorType == 1)
								{
									StopStart(StopTime, true);
								}
								else
								{
									btl::BattleGlobal::RegisterSlow(0.1f, StopTime, 0.0f);
								}
							}
						}
					}

					if (uint32 CameraParamId = BTL_HitDirection_CamType(DirectorId))
					{
						uint32 CameraType = BTL_HitCameraParam_type(CameraParamId);
						float ShakeAngle = mm::Math::DegToRad(BTL_HitDirection_CamAngle(DirectorId) / 10.0f);
						float ShakeDuration = ml::FrameToTime(BTL_HitCameraParam_param01(CameraParamId));

						if (CameraType == 0)
						{
							btl::ShakeCameraRandomParams ShakeParams;

							ShakeParams.ShakeType = btl::ShakeCameraType_Rotation;
							ShakeParams.ShakeStrength = ShakeAngle;
							ShakeParams.ShakeDuration = ShakeDuration;
							ShakeParams.FadeInDuration = ml::FrameToTime(BTL_HitCameraParam_param02(CameraParamId));
							ShakeParams.Duration = ml::FrameToTime(BTL_HitCameraParam_param03(CameraParamId));
							ShakeParams.FadeOutDuration = ml::FrameToTime(BTL_HitCameraParam_param04(CameraParamId));
							ShakeParams.bUpDown = BTL_HitCameraParam_sub_type(CameraParamId) == 1;

							btl::BattleGlobal::ShakeCameraRandom(ShakeParams);
						}
						else if (mm::OneOf(CameraType, 1, 2))
						{
							btl::ShakeCameraAxisParams ShakeParams;

							ShakeParams.ShakeType = btl::ShakeCameraType_Rotation;
							ShakeParams.ShakeStrength = ShakeAngle;
							ShakeParams.ShakeDuration = ShakeDuration;
							ShakeParams.Count = BTL_HitCameraParam_param02(CameraParamId);
							ShakeParams.FadeCount = BTL_HitCameraParam_param03(CameraParamId);
							ShakeParams.bBidirectional = BTL_HitCameraParam_param04(CameraParamId) != 0;

							if (CameraType == 1)
							{
								switch (BTL_HitCameraParam_sub_type(CameraParamId))
								{
									case 0:
										ShakeParams.AxisType = btl::ShakeCameraAxisType_Y;
										break;
									case 1:
										ShakeParams.AxisType = btl::ShakeCameraAxisType_YNeg;
										break;
									case 2:
										ShakeParams.AxisType = btl::ShakeCameraAxisType_XNeg;
										break;
									case 3:
										ShakeParams.AxisType = btl::ShakeCameraAxisType_X;
										break;
									case 4:
										ShakeParams.AxisType = btl::ShakeCameraAxisType_Z;
										break;
									case 5:
										ShakeParams.AxisType = btl::ShakeCameraAxisType_ZNeg;
										break;
								}
							}
							else
							{
								ShakeParams.AxisType = btl::ShakeCameraAxisType_Custom;
								ShakeParams.Axis = btl::Utility::GetCrossDirection(Direction, BTL_HitCameraParam_sub_type(CameraParamId) != 1);
							}

							btl::BattleGlobal::ShakeCameraAxis(ShakeParams);
						}
					}
				}
			}
		}

		if (DamageResult.Flags.Test(btl::DamageResultFlag_Miss))
		{
			if (HitWeightRate > 0.0f and IsForward())
			{
				SatisfyEnhanceCondition(btl::EnhanceType_PartyMissKizunaUp);
			}
		}
		else if (not bReflect)
		{
			if (not HitTargetCharacter->CheckRandSatisfyEnhanceCondition(btl::EnhanceType_PartyGaugeDownResist))
			{
				SatisfyEnhanceCondition(btl::EnhanceType_PartyGaugeDown);
			}

			if (HitWeightRate > 0.0f)
			{
				if (not DamageResult.Flags.Test(btl::DamageResultFlag_Heal))
				{
					if (InArtsData.IsArt())
					{
						if (IsPlayer() and not HitTargetCharacter->IsPlayer())
						{
							SatisfyEnhanceCondition(btl::EnhanceType_HitSpawnPotion, 0, 0.0f, HitTargetCharacter);
							SatisfyEnhanceCondition(btl::EnhanceType_HitSpawnPotion2, InAttackHandle.Value, 0.0f, HitTargetCharacter);
						}

						SatisfyEnhanceCondition(btl::EnhanceType_ArtDamageHeal, DamageResult.Damage);
						SatisfyEnhanceCondition(btl::EnhanceType_HitDropGold, 0, 0.0f, HitTargetCharacter);

						if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
						{
							SatisfyEnhanceCondition(btl::EnhanceType_BladeArtsBlockMove, 0, 0.0f, HitTargetCharacter);
							SatisfyEnhanceCondition(btl::EnhanceType_ArtsResetRandomRecast, 0, 0.0f, HitTargetCharacter);
						}
						else if (not IsPlayer())
						{
							SatisfyEnhanceCondition(btl::EnhanceType_ArtsResetRandomRecast, 0, 0.0f, HitTargetCharacter);
						}
					}
					else
					{
						SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackDamageHeal, DamageResult.Damage);

						if (not bDelayAttack
							and (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_AutoAttackRepeatChance) or SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackRepeatDamageUp) > 0.0f))
						{
							bDelayAttack = false;
							bDelayAttackAutoAttack = true;
							DelayAttackRemaining = 0.1f;
							DelayAttackArtsSlotIndex = InArtsSlot.GetIndex();
							DelayAttackArtsTimingIndex = InTimingIndex;
						}
					}

					SatisfyEnhanceCondition(btl::EnhanceType_HitHealParty, DamageResult.Damage);
					SatisfyEnhanceCondition(btl::EnhanceType_CriticalDamageUpHitHealParty, DamageResult.Damage);

					if (DamageResult.Flags.Test(btl::DamageResultFlag_Critical))
					{
						SatisfyEnhanceCondition(btl::EnhanceType_CriticalDamageAbsorb, DamageResult.Damage);
						SatisfyEnhanceCondition(btl::EnhanceType_CriticalPartyGaugeUp, DamageResult.Damage);
						SatisfyEnhanceCondition(btl::EnhanceType_CriticalAccumDamageUp);
					}

					if (not DamageResult.bKill)
					{
						if (HitTargetCharacter->GetFightComboType() == btl::FightComboType_Down)
						{
							SatisfyEnhanceCondition(btl::EnhanceType_DownEnemyDamageUpDurationUp, 0, 0.0f, HitTargetCharacter);
						}

						if (IsPlayer() and not HitTargetCharacter->IsPlayer())
						{
							SatisfyEnhanceCondition(btl::EnhanceType_HitHateDown, 0, HitWeightRate, HitTargetCharacter);
						}
					}

					if (not IsPlayer()
						and btl::BattleGlobal::IsDifficultyAngryBuff()
						and btl::BattleGlobal::IsAngryArtsAttack(InAttackHandle)
						and not HitTargetCharacter->CheckRandSatisfyEnhanceCondition(btl::EnhanceType_PartyGaugeDownResist))
					{
						btl::DataManager::AddPartyGauge(-HitWeightRate * btl::BalanceAccess::GetAngryArtsPartyGaugeDownRate());
						btl::UIManager::DamagePartyGauge();
					}
				}

				if (DamageResult.Flags.Test(btl::DamageResultFlag_Critical)
					and InArtsData.IsArt()
					and not btl::BattleGlobal::IsEndCriticalRecastEnhance(InAttackHandle))
				{
					SatisfyEnhanceCondition(btl::EnhanceType_CriticalArtsSpAttackRecharge, InArtsSlot.GetIndex(), (float)InArtsData.GetType());

					btl::BattleGlobal::SetCriticalRecastEnhanceEnd(InAttackHandle);
				}
			}
		}

		if (InArtsData.GetArtsType() == GfArtsType_Eat)
		{
			HealHpRate(mm::Math::FNext(InArtsData.GetDamage(1) / 100.0f), btl::DirectDamageType_Hp, nullptr);

			Parameter->IncEatCount();
		}

		if (not bReflect and not DamageResult.Flags.Test(btl::DamageResultFlag_Miss))
		{
			if (DamageResult.Flags.Test(btl::DamageResultFlag_Heal))
			{
				if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
				{
					AchieveCondition(btl::AchievementType_Recover, DamageResult.Damage);
				}
			}
			else
			{
				HitObjHandles.Add(HitTargetObjHandle);
				bAnyKill |= DamageResult.bKill;
			}
		}

		bAnyHit = true;
	}

	if (bAnyKill)
	{
		if (InArtsData.GetType() == btl::ArtsDataType_Driver)
		{
			if (btl::CharacterManager::IsExistBattleEnemy(nullptr, GfObjHandle(), true)
				and (ActionReactionType != btl::ReactionType_None or not NotifyTalkTrigger(btl::TalkTriggerType_Praise)))
			{
				btl::Utility::SomebodyPraise(Handle, true, true);
			}
		}
		else if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
		{
			if (btl::Character* BackwardCharacter = GetBackwardCharacter())
			{
				BackwardCharacter->PlayCustomVoice(btl::CustomVoiceType_BladeArtsKill);
			}
		}
	}

	if (not IsPlayer())
	{
		btl::ArtsTimingEffectType TimingEffectType = InArtsData.GetTimingEffect(InTimingIndex);

		switch (TimingEffectType)
		{
			case btl::ArtsTimingEffectType_FaceAttacker:
			{
				for (uint32 i = 0; i < HitObjHandles.GetSize(); ++i)
				{
					if (btl::Character* HitCharacter = btl::CharacterManager::GetCharacter(HitObjHandles[i]))
					{
						if (not HitCharacter->IsDead())
						{
							mm::Vec3 TargetDirection = HitCharacter->Position - Position;

							if (btl::Utility::NormalizeXZ(TargetDirection))
							{
								HitCharacter->TurnToDirection(TargetDirection, true, false);
							}
						}
					}
				}

				break;
			}
			case btl::ArtsTimingEffectType_CopyAttribute:
			{
				if (not HitObjHandles.IsEmpty())
				{
					btl::Character* RandomHitCharacter = btl::CharacterManager::GetCharacter(HitObjHandles.Rand());

					Parameter->SetOverwriteAttribute(RandomHitCharacter->GetParameter()->GetAttribute());

					btl::UIManager::DispSystemMessage(this, btl::UISystemMessageType_ElementalAbsorb, true);
				}

				break;
			}
			case btl::ArtsTimingEffectType_Escape:
			{
				SetEscape();

				break;
			}
			case btl::ArtsTimingEffectType_ElementalComboRub:
			{
				if (ElementalComboManager.GetStage() != 0 and not HitObjHandles.IsEmpty())
				{
					float Rate = btl::BalanceAccess::GetElementalComboRubRate();
					bool bRub = false;

					for (GfObjHandle HitObjHandle : HitObjHandles)
					{
						if (btl::Character* HitCharacter = btl::CharacterManager::GetCharacter(HitObjHandle))
						{
							if (not HitCharacter->IsDead())
							{
								HitCharacter->GetElementalCombo().Rub(ElementalComboManager, Rate);
								bRub = true;

								btl::UIManager::DispSystemMessage(HitCharacter, btl::UISystemMessageType_ElementalRebound, false);
							}
						}
					}

					if (bRub)
					{
						ElementalComboManager.ResetElement();
						ElementalComboManager.MulTimeRemainingSpeed(Rate >= 1.0f ? 100.0f : 1.0f / (1.0f - Rate));
					}
				}

				break;
			}
			case btl::ArtsTimingEffectType_KizunaDownLvl1:
			case btl::ArtsTimingEffectType_KizunaDownLvl2:
			case btl::ArtsTimingEffectType_KizunaDownLvl3:
			case btl::ArtsTimingEffectType_KizunaDownLvl4:
			case btl::ArtsTimingEffectType_KizunaDownLvl5:
			{
				bool bResist = false;

				if (btl::DataManager::GetElementalEffectType() == btl::ElementalEffectType_SealKizunaDown or btl::BattleGlobal::IsAwakening())
				{
					bResist = true;
				}

				int32 AddStage = btl::ArtsTimingEffectType_KizunaDownLvl1 - TimingEffectType - 1;

				for (uint32 i = 0; i < HitObjHandles.GetSize(); ++i)
				{
					if (btl::Character* HitCharacter = btl::CharacterManager::GetCharacter(HitObjHandles[i]))
					{
						if (bResist)
						{
							DispElementalEffectUI(btl::ElementalEffectType_SealKizunaDown);
						}
						else
						{
							HitCharacter->AddKizunaStage(AddStage);

							btl::UIManager::DispSystemMessage(HitCharacter, btl::UISystemMessageType_BladeKizunaDown, false);
						}
					}
				}

				break;
			}
			case btl::ArtsTimingEffectType_SelfDestruct:
			{
				Flags.Set(btl::CharacterFlag_SelfDestruct);
				KillerAttribute = GetArtsAttribute(InArtsData, InAttackHandle);

				Parameter->SetHp(1);

				break;
			}
		}

		if (not Flags.Test(btl::CharacterFlag_Escape) and SatisfyEnhanceCondition(btl::EnhanceType_StenchEscape) > 0.0f)
		{
			for (GfObjHandle HitObjHandle : HitObjHandles)
			{
				btl::Character* HitCharacter = btl::CharacterManager::GetCharacter(HitObjHandle);

				if (HitCharacter and HitCharacter->IsBuff(btl::BuffType_Stench))
				{
					SetEscape();

					break;
				}
			}
		}

		if (InArtsData.IsBackAttack())
		{
			mm::InlineVector<btl::Character*, btl::CHARACTER_MAX> FoeCharacters;

			btl::CharacterManager::GetCharacterList(FoeCharacters, ObjHandle, btl::CharacterListMode_Foe, btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead);

			for (btl::Character* FoeCharacter : FoeCharacters)
			{
				FoeCharacter->PlayCustomVoice(btl::CustomVoiceType_BackAttack);
			}
		}
	}

	if (not AttackFlags.Test(btl::AttackFlag_HitAnyTarget) and bAnyHit and mm::OneOf(InArtsData.GetArtsType(), GfArtsType_Physical, GfArtsType_Ether))
	{
		AttackFlags.Set(btl::AttackFlag_HitAnyTarget);
	}
}

void btl::Character::AttackTimingProc(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, float InFrame)
{
	if (not AttackFlags.Test(btl::AttackFlag_ArtsDamageTiming))
	{
		bool bDamageProc = InArtsData.GetTotalTimingDamageRate() == 0 or InArtsData.GetTimingDamageRate(InTimingIndex) != 0;

		AttackFlags.Set(btl::AttackFlag_ArtsDamageTiming, bDamageProc);
	}

	if (not AttackFlags.Test(btl::AttackFlag_CancelCombo))
	{
		bool bFail = false;

		if (IsAnimationLoop())
		{
			uint32 LoopCount = InArtsData.GetLoopCount();

			if (LoopCount)
			{
				LoopCount--;
			}

			bFail = AnimationLoopIndex < LoopCount;
		}

		if (not bFail and InArtsData.GetType() == btl::ArtsDataType_SpAttack)
		{
			bFail = btl::SpAttackManager::IsLastAttackDriver(ObjHandle) != IsDriver();
		}

		uint32 LastTimingIndex;

		if (InArtsData.GetTotalTimingDamageRate() != 0)
		{
			LastTimingIndex = InArtsData.GetLastDamageTimingIndex();
		}
		else
		{
			LastTimingIndex = InArtsData.GetTimingCount() - 1;
		}

		if (not bFail and InTimingIndex >= LastTimingIndex)
		{
			CancelComboRemaining = btl::BalanceAccess::GetBladeChangeCancelComboDuration();

			float CancelComboAddRate = SatisfyEnhanceCondition(btl::EnhanceType_CancelComboWindowUp);

			if (CancelComboAddRate > 0.0f)
			{
				CancelComboRemaining += CancelComboRemaining * CancelComboAddRate;
			}

			btl::ButtonChallengeHandle AutoSuccessHandle = ButtonChallengeHandle;

			if (not AutoSuccessHandle)
			{
				AutoSuccessHandle = btl::BladeArtsManager::GetButtonChallengeHandle(ObjHandle);
			}

			if (AutoSuccessHandle)
			{
				btl::ButtonChallenge::AutoSuccessTimingCallback(AutoSuccessHandle);
			}

			AttackFlags.Set(btl::AttackFlag_CancelCombo, true);
		}
		else
		{
			CancelComboRemaining = -1.0f;

			AttackFlags.Set(btl::AttackFlag_CancelCombo, false);
		}
	}

	AttackTimingEffectProc(InArtsData, InTimingIndex, InFrame);

	if (InArtsData.GetBulletId() and btl::BattleGlobal::IsShootBulletAttack(AttackHandle))
	{
		if (InArtsData.GetTimingHitWeightRate(InTimingIndex) > 0.0f)
		{
			ShootBullet(InArtsSlot, InArtsData, InTimingIndex, InArtsData.GetBulletEffectPointType(), InArtsData.GetTimingBulletEffectPointIndex(InTimingIndex));
		}
	}
	else
	{
		AttackProc(InArtsSlot, InArtsData, InTimingIndex, AttackTargetObjHandle, AttackHandle, nullptr, nullptr, true);
	}

	if (IsPlayer()
		and IsBlade()
		and Flags.Test(btl::CharacterFlag_WeaponMount)
		and AlphaSetRate[btl::AlphaSetType_Weapon] > 0.0f)
	{
		if (GfAppendHandles* AppendHandles = GetWeaponAppendHandles())
		{
			static constexpr fw::EffectAnimAttachType AttachTypes[] =
			{
				fw::EffectAnimAttachType_WeaponRightFollow,
				fw::EffectAnimAttachType_WeaponLeftFollow,
			};

			for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
			{
				if (GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(AppendHandles->GetObjHandle(i), GfObjMountSlot_Weapon))
				{
					if (AppendInfo->GetAppendCount() == 0)
					{
						continue;
					}

					uint32 WeaponResourceId = AppendInfo->GetAppend(0)->GetResourceId();
					GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(i);

					if (not WeaponResourceId or not WeaponObjHandle or not RSC_PcWpn_SpMuz(WeaponResourceId))
					{
						continue;
					}

					if (GfObj* WeaponObj = GfObjUtil::GetObj(WeaponObjHandle))
					{
						if (GfComEffectCaster* EffectCasterComponent = WeaponObj->GetEffectCasterComponent())
						{
							GfComEffectCasterEffectParams EffectParams;

							EffectParams.Name = "cmn_000_026";
							EffectParams.AttachType = AttachTypes[i];

							EffectCasterComponent->StartEffect(EffectParams, nullptr);
						}
					}
				}
			}
		}
	}

	if (AttackFlags.Test(btl::AttackFlag_CancelCombo))
	{
		if (IsControlCharacterGroup())
		{
			btl::ArtsDataType ArtsDataType = InArtsSlot.GetArtsDataType();

			if (ArtsDataType == btl::ArtsDataType_SpAttack
				or (ArtsDataType == btl::ArtsDataType_Blade and InArtsSlot.GetIndex() == btl::REGULAR_ARTS_SLOT_MAX - 1))
			{
				fw::PadVibration VibrationType = fw::PadVibration_INVALID;

				switch (GetArtsAttribute(InArtsData, AttackHandle))
				{
					case GfAttribute_Fire:
						VibrationType = fw::PadVibration_BEAT_40;
						break;
					case GfAttribute_Water:
						VibrationType = fw::PadVibration_SIMPLE_3;
						break;
					case GfAttribute_Wind:
						VibrationType = fw::PadVibration_DAMPED_FM_2;
						break;
					case GfAttribute_Earth:
						VibrationType = fw::PadVibration_AUDIO_BUBUBU;
						break;
					case GfAttribute_Volt:
						VibrationType = fw::PadVibration_AUDIO_BUBOOM;
						break;
					case GfAttribute_Ice:
						VibrationType = fw::PadVibration_AUDIO_BU_2;
						break;
					case GfAttribute_Light:
						VibrationType = fw::PadVibration_AUDIO_BU_1;
						break;
					case GfAttribute_Dark:
						VibrationType = fw::PadVibration_AUDIO_BUBU_1;
						break;
				}

				if (VibrationType != fw::PadVibration_INVALID)
				{
					fw::PadManager::PlayVibration(VibrationType);
				}
			}
		}

		SatisfyEnhanceCondition(btl::EnhanceType_CancelComboDamageSelf);
	}
}

void btl::Character::AttackTimingEffectProc(const btl::ArtsData& InArtsData, uint32 InTimingIndex, float InFrame)
{
	btl::ArtsTimingEffectType TimingEffectType = InArtsData.GetTimingEffect(InTimingIndex);

	switch (TimingEffectType)
	{
		case btl::ArtsTimingEffectType_AngryTarget:
		{
			if (IsPlayer())
			{
				break;
			}

			float Range = InArtsData.GetRadius() * Parameter->GetScale();

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
				[&](btl::Character* IterCharacter)
			{
				if (not IterCharacter->IsAngry() and btl::Utility::CheckInRange(Position, IterCharacter, Range, false))
				{
					IterCharacter->Parameter->SetAngry(true);
				}

				return false;
			});

			break;
		}
		case btl::ArtsTimingEffectType_Summon:
		{
			SummonProc(InArtsData);

			break;
		}
		case btl::ArtsTimingEffectType_LevelUp:
		{
			if (IsPlayer())
			{
				break;
			}

			if (uint32 Level = InArtsData.GetDamage(0))
			{
				GfGameUtil::LevelupEnemy(ObjHandle, Level);

				GfMenuObjDamageOpenParams OpenParams;

				OpenParams.Type = GfMenuObjDamageType_Levelup;
				OpenParams.Position = GetCenterPosition();

				GfMenuObjDamage::Open(OpenParams);
			}

			break;
		}
		case btl::ArtsTimingEffectType_WeaponRightToLeft:
		{
			if (IsPlayer())
			{
				break;
			}

			if (GfComBehaviorEnemy* BehaviorComponent = GetObj()->GetBehaviorEnemyComponent())
			{
				BehaviorComponent->SetHideWeapon(GF_HAND_RIGHT, true);
				BehaviorComponent->SetShowWeapon(GF_HAND_LEFT, true);
			}

			break;
		}
		case btl::ArtsTimingEffectType_ValidAttackRangeDisable:
		{
			btl::BattleGlobal::SetValidAttackRange(AttackHandle, false);

			break;
		}
		case btl::ArtsTimingEffectType_ValidAttackRangeEnable:
		{
			btl::BattleGlobal::SetValidAttackRange(AttackHandle, true);

			break;
		}
		case btl::ArtsTimingEffectType_ShootBulletDisable:
		{
			btl::BattleGlobal::SetShootBulletAttack(AttackHandle, false);

			break;
		}
		case btl::ArtsTimingEffectType_ShootBulletEnable:
		{
			btl::BattleGlobal::SetShootBulletAttack(AttackHandle, true);

			break;
		}
		case btl::ArtsTimingEffectType_ElementalComboMimic:
		{
			if (uint32 ElementalComboId = Parameter->GetElementalComboId())
			{
				GfAttribute Attribute = (GfAttribute)BTL_ElementalCombo_Atr(ElementalComboId);

				btl::BattleGlobal::SetAttackAttribute(AttackHandle, Attribute);
			}

			ElementalComboManager.MulTimeRemainingSpeed(btl::BalanceAccess::GetElementalComboMimicArtsSpeedRate());

			btl::UIManager::DispSystemMessage(this, btl::UISystemMessageType_ElementalMimic, true);

			break;
		}
		case btl::ArtsTimingEffectType_RandomAttribute:
		{
			Parameter->SetOverwriteAttribute((GfAttribute)mm::ThreadRand::Int(GfAttribute_Fire, GfAttribute_Dark));

			break;
		}
		case btl::ArtsTimingEffectType_TurnToTarget:
		{
			TurnToAttackTarget(false, false);

			break;
		}
		case btl::ArtsTimingEffectType_Angry:
		{
			if (IsPlayer())
			{
				break;
			}

			Parameter->SetAngry(true);

			break;
		}
		case btl::ArtsTimingEffectType_CircleEffect:
		{
			btl::EffectManager::CreateCircleEffect(InArtsData.GetCircleEffectId(), ObjHandle);

			break;
		}
		case btl::ArtsTimingEffectType_HideExtMesh:
		{
			if (IsPlayer())
			{
				break;
			}

			GfObjAcc ObjAcc(ObjHandle);

			ObjAcc.SetPartAlpha(0, 0.0f);

			break;
		}
		case btl::ArtsTimingEffectType_SpBenkeiWeapon:
		{
			if (IsPlayer())
			{
				break;
			}

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				if (btl::BalanceAccess::IsSpBenkeiWeaponEnemy(IterCharacter->ObjId))
				{
					btl::BattleGlobal::CreateBenkeiSpWeaponEffect();

					return true;
				}

				return false;
			});

			break;
		}
		case btl::ArtsTimingEffectType_TurnArea:
		case btl::ArtsTimingEffectType_TurnAreaRandom:
		{
			btl::ArtsRangeType RangeType = InArtsData.GetRangeType();

			if (not mm::OneOf(RangeType, btl::ArtsRangeType_Circle, btl::ArtsRangeType_TargetCircle))
			{
				break;
			}

			mm::Vec3 TargetPosition;
			mm::Vec3 TargetDirection;
			bool bValidTarget = false;

			if (RangeType == btl::ArtsRangeType_TargetCircle)
			{
				if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle))
				{
					TargetPosition = TargetCharacter->Position;

					if (not mm::Vec3::IsNearlyEqual(Position, TargetPosition))
					{
						bValidTarget = true;
						TargetDirection = btl::Utility::NormalizedXZ(TargetPosition - Position);

						if (TimingEffectType == btl::ArtsTimingEffectType_TurnAreaRandom)
						{
							mm::Vec3 SideDirection = btl::Utility::GetCrossDirection(TargetDirection, mm::ThreadRand::Bool());
							float RandomAngle = mm::ThreadRand::Float(mm::Math::DegToRad(40.0f), mm::Math::DegToRad(70.0f));

							btl::Utility::TurnDirectionAngle(TargetDirection, SideDirection, RandomAngle, true);
						}
					}
				}
			}

			if (not bValidTarget)
			{
				TargetPosition = Position;
				TargetDirection = btl::Utility::RandomVector();
			}

			TargetPosition += TargetDirection * InArtsData.GetRadius() * Parameter->GetScale();

			float TargetDistance = mm::Vec3::DistanceXZ(Position, TargetPosition);

			LocomotionUpRate = 1.0f;
			LocomotionForwardRate = TargetDistance / 10.2f;

			mm::Vec3 Direction = btl::Utility::NormalizedXZ(TargetPosition - Position);

			TurnToDirection(Direction, false, false);

			break;
		}
		case btl::ArtsTimingEffectType_TeleportRandom:
		{
			if (Action != btl::ActionType_BladeArts)
			{
				break;
			}

			btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle);

			if (not TargetCharacter)
			{
				break;
			}

			const btl::CharacterParameter* TargetParameter = TargetCharacter->GetParameter();
			mm::Vec3 TargetPosition = TargetCharacter->GetPosition();
			mm::Vec3 Direction;

			btl::Utility::CalcDirectionXZ(Position, TargetPosition, Direction);

			mm::Vec3 CrossDirection = btl::Utility::GetCrossDirection(Direction, true);

			btl::Utility::TurnDirectionAngle(CrossDirection, Direction, mm::ThreadRand::Float() * MM_PI, true);

			float Distance = (mm::ThreadRand::Float() * 2.0f) + TargetParameter->GetRadius();
			mm::Vec3 WarpPosition = TargetPosition + (CrossDirection * Distance);
			float MaxHeight = TargetPosition.Y + TargetParameter->GetCapsuleHeight() + 1.5f;

			WarpPosition.Y = TargetPosition.Y + (mm::ThreadRand::Float() * (MaxHeight - TargetPosition.Y));

			ActionFlags.Set(btl::ActionFlag_Return);

			SetWarpPosition(WarpPosition, true);

			float WarpY = WarpPosition.Y + Parameter->GetCenterHeight();
			float TargetY = TargetPosition.Y + TargetParameter->GetCapsuleHeight();

			if (WarpY < TargetY)
			{
				TargetY = TargetPosition.Y + TargetParameter->GetCenterHeight();
			}

			WarpPosition.Y = WarpY;
			TargetPosition.Y = TargetY;

			mm::Vec3 WarpDirection = btl::Utility::Normalized(TargetPosition - WarpPosition);
			mm::Vec3 WarpDirectionXZ = btl::Utility::NormalizedXZ(WarpDirection);

			PendingWarpRotation = mm::Quat::Mul(mm::Quat::NormalNormal(mm::Vec3::UnitZ, WarpDirectionXZ), mm::Quat::NormalNormal(WarpDirectionXZ, WarpDirection));

			Flags.Set(btl::CharacterFlag_WarpRotation);

			SetCharacterCollisionEnable(false);

			Flags.Clear(btl::CharacterFlag_ArtsGravity);

			break;
		}
		case btl::ArtsTimingEffectType_TeleportReset:
		{
			btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle);

			if (not TargetCharacter)
			{
				break;
			}

			mm::Vec3 TargetPosition = TargetCharacter->GetPosition();
			mm::Vec3 WarpPosition = ActionStartPosition;
			mm::Vec3 WarpDirection;

			ActionFlags.Clear(btl::ActionFlag_Return);

			SetWarpPosition(WarpPosition, true);

			btl::Utility::CalcDirectionXZ(WarpPosition, TargetPosition, WarpDirection);

			SetWarpDirection(WarpDirection);
			SetCharacterCollisionEnable(true);

			Flags.Set(btl::CharacterFlag_ArtsGravity);

			break;
		}
		case btl::ArtsTimingEffectType_ElementalComboDurationDown:
		{
			ElementalComboManager.MulTimeRemainingSpeed(btl::BalanceAccess::GetElementalComboDurationDownArtsSpeedRate());

			btl::UIManager::DispSystemMessage(this, btl::UISystemMessageType_ElementalDurationDown, true);

			break;
		}
		case btl::ArtsTimingEffectType_RemoveResistantAttribute:
		{
			if (btl::ChainAttackManager::IsProc(true))
			{
				break;
			}

			mm::InlineVector<GfAttribute, GfAttribute_COUNT> ResistantAttributes;

			for (GfAttribute Attribute : Parameter->GetResistantAttributeBitmap())
			{
				ResistantAttributes.Add(Attribute);
			}

			if (not ResistantAttributes.IsEmpty())
			{
				Parameter->ClearResistantAttribute(ResistantAttributes.Rand());
			}

			break;
		}
		case btl::ArtsTimingEffectType_DispOff:
		{
			RegisterAlphaAnimation(btl::AlphaType_Main, 0.0f, ml::FrameToTime(4.0f), false);
			RegisterAlphaAnimation(btl::AlphaType_Sub, 0.0f, ml::FrameToTime(4.0f), false);
			RegisterAlphaAnimation(btl::AlphaType_WeaponAttack, 0.0f, ml::FrameToTime(4.0f), false);

			break;
		}
		case btl::ArtsTimingEffectType_DispOn:
		{
			RegisterAlphaAnimation(btl::AlphaType_Main, 1.0f, ml::FrameToTime(4.0f), false);
			RegisterAlphaAnimation(btl::AlphaType_Sub, 1.0f, ml::FrameToTime(4.0f), false);
			RegisterAlphaAnimation(btl::AlphaType_WeaponAttack, 1.0f, ml::FrameToTime(4.0f), false);

			break;
		}
	}
}

void btl::Character::SummonProc(const btl::ArtsData& InArtsData)
{
	if (IsPlayer())
	{
		return;
	}

	uint32 SummonId = InArtsData.GetEnemySummonId();

	if (not SummonId)
	{
		return;
	}

	if (InArtsData.IsCallEnemy())
	{
		if (btl::DataManager::GetElementalEffectType() == btl::ElementalEffectType_SealReinforcements)
		{
			DispElementalEffectUI(btl::ElementalEffectType_SealReinforcements);

			return;
		}
	}
	else
	{
		btl::BattleGlobal::SetLinkJoinNoTalk(2.5f);
	}

	GfSummonEnemyManager::ExecRelativeSummon(ObjHandle, SummonId);
}

void btl::Character::JoinProc(float InRadius, bool bInCallEnemy)
{
	if (InRadius <= 0.0f or IsPlayer())
	{
		return;
	}

	if (bInCallEnemy)
	{
		if (btl::DataManager::GetElementalEffectType() == btl::ElementalEffectType_SealReinforcements)
		{
			DispElementalEffectUI(btl::ElementalEffectType_SealReinforcements);

			return;
		}
	}
	else
	{
		btl::BattleGlobal::SetLinkJoinNoTalk(2.5f);
	}

	GfDataObjAcc DataAcc(ObjHandle);
	uint32 ResourceId = DataAcc.GetEnemyResourceId();
	uint32 GenusId;

	if (RSC_En_JoinAll(ResourceId))
	{
		GenusId = 0;
	}
	else
	{
		GenusId = RSC_En_TypeGenus(ResourceId);
	}

	GfSummonEnemyManager::ExecAbsoluteSummon(ObjHandle, InRadius * Parameter->GetScale(), GenusId, 0);
}

void btl::Character::ScoutProc()
{
	if (IsPlayer())
	{
		return;
	}

	GfDataObjAcc DataAcc(ObjHandle);

	JoinProc(CHR_EnParam_ScoutJoinRad(DataAcc.GetEnemyParamId()), true);
}

void btl::Character::ShootBullet(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::ArtsBulletEffectPointType InEffectPointType, uint32 InEffectPointIndex)
{
	GfObjHandle BulletObjHandle;
	GfComEffectCaster* EffectComponent = nullptr;

	if (InEffectPointType == btl::ArtsBulletEffectPointType_Attack)
	{
		BulletObjHandle = ObjHandle;
		EffectComponent = GetObj()->GetEffectCasterComponent();
	}
	else
	{
		uint8 HandPriority[2];

		if (InEffectPointIndex < 100)
		{
			HandPriority[0] = GF_HAND_RIGHT;
			HandPriority[1] = GF_HAND_LEFT;
		}
		else
		{
			HandPriority[0] = GF_HAND_LEFT;
			HandPriority[1] = GF_HAND_RIGHT;
		}

		for (uint32 i = 0; i < 2; ++i)
		{
			if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(HandPriority[i]))
			{
				if (GfObj* WeaponObj = GfObjUtil::GetObj(WeaponObjHandle))
				{
					if (GfComEffectCaster* WeaponEffectComponent = WeaponObj->GetEffectCasterComponent())
					{
						BulletObjHandle = WeaponObjHandle;
						EffectComponent = WeaponEffectComponent;

						break;
					}
				}
			}
		}
	}

	if (not EffectComponent)
	{
		return;
	}

	fw::EffectPointPack* PointPack = EffectComponent->GetPointPack();
	uint32 PointIndex = NO_INDEX;

	if (PointPack)
	{
		static const char* EffectPointNames[] =
		{
			"EFP_ATK_%03d",
			"EFP_MZL_%03d",
			"EFP_WPN_%03d",
		};

		PointIndex = PointPack->GetIndex(mm::Str32::Format(EffectPointNames[InEffectPointType], InEffectPointIndex));
	}

	mm::Vec3 BulletPosition;
	mm::Vec3 BulletDirection;

	if (PointIndex != NO_INDEX)
	{
		const mm::Mat44& PointMatrix = PointPack->GetMatrix(PointIndex);
		GfObjAcc ObjAcc(BulletObjHandle);
		mm::Quat BulletRotation = ObjAcc.GetWorldTransform().Rotation;

		btl::Utility::GetObjectPosition(BulletObjHandle, BulletPosition);

		BulletPosition += mm::Quat::Rotate(BulletRotation, mm::Mat44::GetTranslation(PointMatrix));
		BulletDirection = mm::Quat::Rotate(BulletRotation, mm::Mat44::GetForward(PointMatrix));
	}
	else
	{
		BulletPosition = Position;
		BulletDirection = Direction;

		BulletPosition.X += Direction.X * Parameter->GetRadius();
		BulletPosition.Z += Direction.Z * Parameter->GetRadius();
		BulletPosition.Y += Parameter->GetCapsuleHeight() * 0.6f;
	}

	GfAttribute BulletAttribute = GetArtsAttribute(InArtsData, AttackHandle);

	btl::EffectManager::CreateBullet(
		InArtsSlot,
		InArtsData,
		InTimingIndex,
		AttackHandle,
		BulletAttribute,
		ObjHandle,
		AttackTargetObjHandle,
		BulletPosition,
		BulletDirection,
		AttackFlags.Test(btl::AttackFlag_CancelCombo),
		not AttackFlags.Test(btl::AttackFlag_ShootBullet)
	);

	AttackFlags.Set(btl::AttackFlag_ShootBullet);

	if (uint32 BulletEffectId = InArtsData.GetBulletEffectId())
	{
		uint32 SePack = BTL_BulletEffect_MuzSePack(BulletEffectId);
		uint32 SeIndex = BTL_BulletEffect_MuzSeSlot(BulletEffectId);

		if (SeIndex)
		{
			PlaySe(GetSeType(SePack, BulletAttribute), SeIndex, &BulletPosition, true);
		}
	}
}

void btl::Character::SetAttackBullet(bool bInEnable, bool bInChangedBlade)
{
	AttackFlags.Set(btl::AttackFlag_Bullet, bInEnable);
	AttackFlags.Set(btl::AttackFlag_OldBullet, bInChangedBlade);
}

void btl::Character::SetAttackHitEffect(bool bInEnable)
{
	AttackFlags.Set(btl::AttackFlag_HitEffect, bInEnable);
}

void btl::Character::SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag InFlag, bool bInEnable)
{
	CameraFadeDisableFlags.Set(InFlag, bInEnable);
}

void btl::Character::ElementalComboDirectorProc(const btl::ArtsData& InArtsData, uint8 InStep)
{
	switch (InStep)
	{
		case 1:
		{
			float AnimationLengthFrame = GetAnimationLengthFrame();
			float AnimationFrame = GetAnimationFrame();
			float StartFrame = mm::Math::Min(InArtsData.GetBladeDirectorStartFrame(), AnimationLengthFrame - 5.0f);

			if (AnimationFrame < StartFrame)
			{
				break;
			}

			float EndFrame = mm::Math::Min(InArtsData.GetBladeDirectorEndFrame(), AnimationLengthFrame);
			float SlowSpeed = btl::BalanceAccess::GetElementalComboDirectorSlowFrame();

			ElementalComboDirectorSlowHandle = btl::BattleGlobal::RegisterSlow((EndFrame - AnimationFrame) / SlowSpeed, ml::FrameToTime(SlowSpeed), 0.0f);

			btl::BattleGlobal::SetSlowDynamicsSpeed(ElementalComboDirectorSlowHandle, Handle, InArtsData.GetBladeDirectorDynamicsSlow());

			if (const char* CameraName = InArtsData.GetBladeDirectorCameraName())
			{
				if (GfGimmickCamera* Camera = GfGimmickCamera::Create(CameraName, ObjHandle))
				{
					btl::BattleGlobal::DeleteUniteComboDirector();

					Camera->Push(0, 0.0f);
					Camera->SetCollision(true);
					Camera->Play();

					btl::BattleGlobal::RegisterElementalComboCamera(Camera, AttackTargetObjHandle);

					SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_ElementalComboDirector, true);

					GetGroup()->SetElementalComboDirector(true);
				}
			}

			btl::BattleGlobal::SetElementalComboDirector(true);

			if (ElementalComboDirectorComboId)
			{
				EffectHandles[btl::EffectType_ElementalComboDirector] = fw::EffectManager::Get().Create("cmn_099_001");
				ElementalComboDirectorUIHandle = btl::UIManager::StartElementalComboDirectionUI(ElementalComboDirectorComboId);

				NotifyTalkTrigger(btl::TalkTriggerType_ElementalCombo, 0, 0);
			}

			ElementalComboDirectorState++;

			break;
		}
		case 2:
		{
			float AnimationLengthFrame = GetAnimationLengthFrame();
			float AnimationFrame = GetAnimationFrame();
			float EndFrame = mm::Math::Min(InArtsData.GetBladeDirectorEndFrame(), AnimationLengthFrame);

			if (not Flags.Test(btl::CharacterFlag_BladeSkinLine))
			{
				DispBladeSkinLine(true, ml::FrameToTime((EndFrame - AnimationFrame) * 0.75f));
			}

			if (AnimationFrame < EndFrame)
			{
				if (not IsAnimationEnd())
				{
					break;
				}
			}

			DeleteElementalComboDirectorSlow();
			DeleteEffect(btl::EffectType_ElementalComboDirector, 0);

			btl::UIManager::ExitElementalComboDirectionUI(ElementalComboDirectorUIHandle);

			if (uint32 CameraId = InArtsData.GetBladeDirectorArtsCameraId())
			{
				mm::InlineVector<uint8, BTL_Arts_Bl_Cam_Camera_COUNT> CameraIndices;

				for (uint32 i = 0; i < BTL_Arts_Bl_Cam_Camera_COUNT; ++i)
				{
					if (uint32 CameraIndex = BTL_Arts_Bl_Cam_Camera(CameraId, i))
					{
						CameraIndices.Add(CameraIndex);
					}
					else
					{
						break;
					}
				}

				if (not CameraIndices.IsEmpty())
				{
					uint32 CameraIndex = CameraIndices.Rand();
					GfObjHandle CameraObjHandle = BTL_Arts_Bl_Cam_EnTarget(CameraId) ? AttackTargetObjHandle : ObjHandle;

					if (CameraObjHandle)
					{
						if (GfGimmickCamera* Camera = GfGimmickCamera::Create(mm::Str32::Format("btl_artsbl_cam%03d", CameraIndex), CameraObjHandle))
						{
							btl::BattleGlobal::DeleteUniteComboDirector();

							Camera->Push(0, 0.0f);
							Camera->SetCollision(true);
							Camera->Play();

							btl::BattleGlobal::RegisterElementalComboCamera(Camera, AttackTargetObjHandle);
						}
					}
				}
			}

			btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_Attack, 2, 0);

			ElementalComboDirectorState++;

			break;
		}
		case 3:
		{
			ElementalComboDirectorFinalize();

			break;
		}
	}
}

void btl::Character::ElementalComboDirectorFinalize()
{
	DeleteElementalComboDirectorSlow();

	btl::BattleGlobal::DeleteElementalComboCamera();
	btl::BattleGlobal::SetElementalComboDirector(false);

	SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_ElementalComboDirector, false);

	GetGroup()->SetElementalComboDirector(false);

	DeleteEffect(btl::EffectType_ElementalComboDirector);

	btl::UIManager::ExitElementalComboDirectionUI(ElementalComboDirectorUIHandle);

	ElementalComboDirectorState = 0;
	ElementalComboDirectorComboId = 0;
	ElementalComboDirectorSlowHandle = btl::SlowHandle();
}

void btl::Character::DeleteElementalComboDirectorSlow()
{
	if (ElementalComboDirectorSlowHandle)
	{
		btl::BattleGlobal::DeleteSlow(ElementalComboDirectorSlowHandle);

		ElementalComboDirectorSlowHandle = btl::SlowHandle();
	}
}

fw::EffectHandle btl::Character::CreateElementalComboEffect(uint32 InElementalComboId)
{
	if (not InElementalComboId)
	{
		return fw::EffectHandle();
	}

	GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent();

	if (not EffectCasterComponent)
	{
		return fw::EffectHandle();
	}

	const char* EffectName = BTL_ElementalCombo_Effect(InElementalComboId);

	if (mm::String::IsNullOrEmpty(EffectName))
	{
		return fw::EffectHandle();
	}

	GfMsgFxCombo ComboMsg;

	ComboMsg.EffectName = EffectName;

	EffectCasterComponent->ReceiveMessage(GetObj(), ComboMsg);

	PlaySe(btl::SeType_CommonSystem, BTL_ElementalCombo_SE(InElementalComboId), nullptr, ObjHandle == btl::BattleGlobal::GetElementalComboCameraTargetObjHandle());

	return ComboMsg.EffectHandle;
}

void btl::Character::CreateElementalEffect(btl::ElementalEffectType InElementalEffectType)
{
	GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent();

	if (not EffectCasterComponent)
	{
		return;
	}

	const char* EffectName = BTL_ElementalEffect_Effect(InElementalEffectType);

	if (mm::String::IsNullOrEmpty(EffectName))
	{
		return;
	}

	GfMsgFxComboBuff ComboBuffMsg;

	ComboBuffMsg.EffectName = EffectName;

	EffectCasterComponent->ReceiveMessage(GetObj(), ComboBuffMsg);
}

void btl::Character::DispElementalEffectUI(btl::ElementalEffectType InElementalEffectType)
{
	if (InElementalEffectType == btl::ElementalEffectType_None)
	{
		return;
	}

	if (not ElementalEffectUIBitmap.Test(InElementalEffectType))
	{
		ElementalEffectUIBitmap.Set(InElementalEffectType);

		btl::UIManager::DispElementalEffectUI(this, InElementalEffectType);
	}
}

bool btl::Character::CheckPermitArts(btl::AttackHandle InAttackHandle)
{
	if (not IsPlayer())
	{
		return false;
	}

	if (Action != btl::ActionType_SpAttack)
	{
		if (not IsBlade())
		{
			return false;
		}
	}

	if (btl::BattleGlobal::IsPermitArtsAttack(InAttackHandle))
	{
		return true;
	}

	btl::GroupData* Group = GetGroup();

	if (not Group->IsNeedArtsPermit())
	{
		return false;
	}

	ActionFlags.Set(btl::ActionFlag_PermitArts, Group->IsArtsPermit());

	if (not ActionFlags.Test(btl::ActionFlag_PermitArts))
	{
		return false;
	}

	btl::BattleGlobal::SetPermitArtsAttack(InAttackHandle);

	return true;
}

bool btl::Character::CheckPowerCharge(btl::AttackHandle InAttackHandle)
{
	if (not IsDriver())
	{
		return false;
	}

	if (not IsBuff(btl::BuffType_ArtsPlus))
	{
		return false;
	}

	float DamageMulRate = 1.0f + (GetBuffEffect(btl::BuffType_ArtsPlus) / 100.0f);

	btl::BattleGlobal::MulAttackDamageRate(InAttackHandle, DamageMulRate, false);

	if (IsBuffInfinite(btl::BuffType_ArtsPlus))
	{
		ClearBuff(btl::BuffType_ArtsPlus);
	}

	return true;
}

bool btl::Character::CheckAngryArts(btl::AttackHandle InAttackHandle)
{
	if (not IsBuff(btl::BuffType_AngryArts))
	{
		return false;
	}

	float DamageAddRate = GetBuffEffect(btl::BuffType_AngryArts) / 100.0f;

	btl::BattleGlobal::AddAttackDamageRate(InAttackHandle, DamageAddRate, false);
	btl::BattleGlobal::SetAngryArtsAttack(InAttackHandle);

	ClearBuff(btl::BuffType_AngryArts);

	return true;
}

void btl::Character::CheckFutureView(btl::AttackHandle InAttackHandle, const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData)
{
	if (not btl::BattleGlobal::IsEnableBattle() or btl::BattleGlobal::IsGameOver())
	{
		return;
	}

	btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

	if (not ControlCharacter->IsBattle()
		or ControlCharacter->IsFieldReaction()
		or ControlCharacter->IsReturnField()
		or ControlCharacter->IsExitBattle()
		or ControlCharacter->IsBackHome()
		or ControlCharacter->GetAction() == btl::ActionType_PutAwayWeapon)
	{
		return;
	}

	GfObjHandle ControlTargetObjHandle = btl::BattleGlobal::GetControlTargetObjHandle();

	if (ObjHandle != ControlTargetObjHandle and GetBuddyObjHandle() != ControlTargetObjHandle)
	{
		return;
	}

	float CoolTime = 0.0f;

	btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Foe,
		btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | (IsPlayer() ? btl::CharacterListSkipFlag_NotBattle : btl::CharacterListSkipFlag_None),
		[&](btl::Character* IterCharacter)
	{
		CoolTime += IterCharacter->SatisfyEnhanceCondition(btl::EnhanceType_FutureView);

		return false;
	});

	if (CoolTime <= 0.0f
		or not btl::BattleGlobal::IsEndFutureViewCoolTime()
		or btl::Utility::IsCameraProc()
		or btl::BattleGlobal::IsElementalComboCameraProc()
		or btl::UIManager::IsTutorialBanOperate()
		or btl::ChainAttackManager::IsProc(false))
	{
		return;
	}

	if (btl::Character* ShulkCharacter = btl::CharacterManager::GetCharacter(
		ObjHandle,
		btl::CharacterListMode_Foe,
		btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Forward,
		GfBladeId_Shulk))
	{
		if (ShulkCharacter->IsBuff(btl::BuffType_ShackleBlade))
		{
			return;
		}
	}

	btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle);

	if (not TargetCharacter or TargetCharacter->IsDead() or not TargetCharacter->IsPlayer())
	{
		return;
	}

	if (not TargetCharacter->IsForward())
	{
		TargetCharacter = TargetCharacter->GetBuddyCharacter();

		if (not TargetCharacter
			or TargetCharacter->IsDead()
			or not TargetCharacter->IsPlayer()
			or not TargetCharacter->IsForward())
		{
			return;
		}
	}

	if (not InArtsData.IsFutureView())
	{
		if (not mm::OneOf(InArtsData.GetArtsType(), GfArtsType_Physical, GfArtsType_Ether))
		{
			return;
		}

		btl::BattleGlobal::SetAttackFutureViewEnsure(InAttackHandle, true);

		mm::InlineVector<GfObjHandle, btl::HIT_TARGET_MAX> HitTargetObjHandles;

		CheckHitTarget(HitTargetObjHandles, InArtsData, AttackTargetObjHandle, InAttackHandle, nullptr, nullptr, false);

		if (not HitTargetObjHandles.Contains(AttackTargetObjHandle))
		{
			return;
		}

		uint32 LoopCount = InArtsData.GetLoopCount();

		if (LoopCount == 0)
		{
			LoopCount = 1;
		}

		uint32 LastTimingIndex;

		if (InArtsData.GetTotalTimingDamageRate() != 0)
		{
			LastTimingIndex = InArtsData.GetLastDamageTimingIndex();
		}
		else
		{
			LastTimingIndex = InArtsData.GetTimingCount() - 1;
		}

		float Damage = 0.0f;

		for (uint32 i = 0; i < LoopCount; ++i)
		{
			bool bLastLoop = i == LoopCount - 1;

			for (uint32 j = 0; j < InArtsData.GetTimingCount(); ++j)
			{
				if (InArtsData.GetTimingDamageRate(j) == 0)
				{
					continue;
				}

				bool bLastDamageTiming = bLastLoop and j >= LastTimingIndex;
				btl::DamageResult DamageResult = CalcDamage(AttackTargetObjHandle, AttackPosition, InArtsSlot, InArtsData, j, InAttackHandle, HitTargetObjHandles.GetSize(), bLastDamageTiming);
				uint32 BulletCount = 1;

				if (InArtsData.GetBulletId() and not btl::BattleGlobal::IsShootBulletAttack(InAttackHandle))
				{
					BulletCount = InArtsData.GetBulletCount();
				}

				Damage += BulletCount * DamageResult.Damage;

				if (bLastDamageTiming)
				{
					break;
				}
			}
		}

		btl::BattleGlobal::SetAttackFutureViewEnsure(InAttackHandle, false);

		btl::CharacterParameter* TargetParameter = TargetCharacter->GetParameter();
		float RemainingHp = TargetParameter->GetHp() - Damage;

		if (RemainingHp > 0.0f and RemainingHp / TargetParameter->GetMaxHp() > btl::BalanceAccess::GetFutureViewHpRate())
		{
			return;
		}

		if (Damage / TargetParameter->GetMaxHp() < btl::BalanceAccess::GetFutureViewDamageRate())
		{
			return;
		}
	}

	GfObjHandle EnemyObjHandle;

	if (IsForward())
	{
		EnemyObjHandle = ObjHandle;
	}
	else
	{
		EnemyObjHandle = GetBuddyObjHandle();
	}

	if (EnemyObjHandle)
	{
		btl::BattleGlobal::RegisterFutureView(EnemyObjHandle, InAttackHandle, InArtsSlot.GetArtsDataType(), InArtsSlot.GetArtsId(), TargetCharacter->GetHandle(), CoolTime);
	}
}

void btl::Character::SuccessCancelCombo(btl::BladeArtsRecastType InBladeArtsRecastType, bool bInFromAutoAttack)
{
	if (btl::ChainAttackManager::IsProc(true))
	{
		return;
	}

	if (not IsForward())
	{
		return;
	}

	if (bInFromAutoAttack)
	{
		SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackCancelComboDriverArtHeal, Parameter->GetMaxHp());
	}

	AddBladeArtsRecast(InBladeArtsRecastType, SatisfyEnhanceCondition(btl::EnhanceType_CancelComboRecastUp));

	if (IsPlayer())
	{
		btl::BattleGlobal::AddCancelComboCount(IsControlCharacter());

		if (IsControlCharacter())
		{
			btl::UIManager::DispChainUI(ObjHandle);

			PlaySystemSe(btl::SeType_CommonSystem, btl::CommonSystemSe_CancelCombo, true, false);
		}
	}

	SatisfyEnhanceCondition(btl::EnhanceType_CancelComboDamageUp);

	CancelComboRemaining = -1.0f;
}

void btl::Character::AddPartyGauge(float InValue)
{
	if (IsPlayer())
	{
		btl::DataManager::AddPartyGauge(InValue, GetGroupIndex(), true);
	}
}

void btl::Character::FluctuatePartyGauge(btl::PartyGaugeFluctuateType InFluctuateType)
{
	if (IsPlayer())
	{
		btl::DataManager::FluctuatePartyGauge(InFluctuateType, GetGroupIndex());
	}
}

void btl::Character::AddKizuna(float InValue)
{
	if (InValue == 0.0f)
	{
		return;
	}

	if (btl::GroupData* Group = GetGroup())
	{
		Group->GetBlade().GetKizunaGauge().AddGauge(InValue, true);
	}
}

void btl::Character::AddTrust(int32 InAmount, uint32 InEnemyLevel)
{
	if (not btl::Utility::IsRewardEnemyLevel(GetLevel(), InEnemyLevel))
	{
		return;
	}

	if (btl::GroupBladeData* GroupBlade = GetGroupBlade())
	{
		uint32 BladeId = GroupBlade->GetBladeId();

		if (BladeId)
		{
			GfSmallComAddTrust::Create(BladeId, InAmount);
		}
	}
}

void btl::Character::FluctuateKizuna(btl::KizunaFluctuateType InFluctuateType, float InRate)
{
	uint32 GroupIndex = GetGroupIndex();

	if (GroupIndex == NO_INDEX)
	{
		return;
	}

	uint32 TrustRank;

	if (IsPlayer())
	{
		TrustRank = GetGroup()->GetBlade().GetTrustRank();
	}
	else
	{
		TrustRank = GfTrustRank_A;
	}

	int32 UpDownValue = btl::Utility::GetKizunaFluctuateValue(InFluctuateType, TrustRank);

	if (UpDownValue == 0)
	{
		return;
	}

	float BaseRate = 1.0f;

	if (mm::OneOf(InFluctuateType,
		btl::KizunaFluctuateType_ButtonChallengeGood,
		btl::KizunaFluctuateType_ButtonChallengeGreat,
		btl::KizunaFluctuateType_ButtonChallengeExcellent))
	{
		BaseRate += GetFriendEnhanceRate(btl::EnhanceType_ArtsButtonChallengeSuccessKizunaUp);
	}

	uint32 StartGroupIndex;
	uint32 EndGroupIndex;

	if (btl::Utility::IsKizunaFluctuateParty(InFluctuateType))
	{
		if (IsPlayer())
		{
			StartGroupIndex = 0;
			EndGroupIndex = btl::PLAYER_GROUP_MAX;
		}
		else
		{
			StartGroupIndex = btl::PLAYER_GROUP_MAX;
			EndGroupIndex = btl::GROUP_MAX;
		}
	}
	else
	{
		StartGroupIndex = GroupIndex;
		EndGroupIndex = StartGroupIndex + 1;
	}

	for (uint32 i = StartGroupIndex; i < EndGroupIndex; ++i)
	{
		btl::GroupData& Group = btl::DataManager::GetGroup(i);

		if (not Group.IsActive() or Group.IsDummy())
		{
			continue;
		}

		btl::Character* Character = this;

		if (i != GroupIndex)
		{
			Character = btl::CharacterManager::GetCharacter(Group.GetObjHandle());
		}

		if (not Character)
		{
			continue;
		}

		if (InFluctuateType != btl::KizunaFluctuateType_SufferFriendDown and Character->IsDead())
		{
			continue;
		}

		btl::KizunaGaugeData& KizunaGauge = Group.GetBlade().GetKizunaGauge();
		float Rate = BaseRate;

		if (UpDownValue < 0)
		{
			Rate -= btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_KizunaLossDown, i) / 100.0f;
		}
		else
		{
			Rate += btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_KizunaGainUp, i) / 100.0f;
		}

		KizunaGauge.AddGauge(UpDownValue * InRate * mm::Math::Max(Rate, 0.0f), true);

		if (InFluctuateType == btl::KizunaFluctuateType_SufferFriendDown)
		{
			if (KizunaGauge.GetGauge() < 1.0f)
			{
				KizunaGauge.SetGauge(1.0f);
			}
			else if (KizunaGauge.GetGauge() > 750.0)
			{
				KizunaGauge.SetGauge(750.0f);
			}
		}
	}
}

void btl::Character::FluctuateTrust(btl::TrustFluctuateType InFluctuateType, uint32 InEnemyLevel)
{
	if (IsPlayer())
	{
		if (uint32 Amount = BTL_Bl_TrustUp_Point(InFluctuateType))
		{
			if (InFluctuateType == btl::TrustFluctuateType_EnemyDead)
			{
				btl::CharacterManager::ForEachCharacter(
					ObjHandle,
					btl::CharacterListMode_Friend,
					btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Blade,
					[&](btl::Character* IterCharacter)
				{
					IterCharacter->AddTrust(Amount, InEnemyLevel);

					return false;
				});
			}
			else
			{
				AddTrust(Amount, InEnemyLevel);
			}
		}
	}
}

void btl::Character::FluctuateIdea(btl::IdeaFluctuateType InFluctuateType, uint32 InEnemyFamily, uint32 InEnemyLevel)
{
	if (not IsPlayer())
	{
		return;
	}

	uint32 RowId = InEnemyFamily + 1;
	uint32 IdeaChances[] =
	{
		BTL_Dr_IdeaUpType_IdeaBlue(RowId),
		BTL_Dr_IdeaUpType_IdeaRed(RowId),
		BTL_Dr_IdeaUpType_IdeaWhite(RowId),
		BTL_Dr_IdeaUpType_IdeaBlack(RowId),
	};
	uint32 IdeaIndex = mm::Algo::BallotInt(IdeaChances, 100);
	uint32 IdeaPoint = BTL_Dr_IdeaUp_Point(InFluctuateType);

	if (IdeaPoint != 0)
	{
		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Blade,
			[&](btl::Character* IterCharacter)
		{
			if (btl::Utility::IsRewardEnemyLevel(IterCharacter->GetLevel(), InEnemyLevel))
			{
				GfSmallComAddIdea::Create(IterCharacter->ObjId, (GfIdea)IdeaIndex, IdeaPoint);
			}

			return false;
		});
	}
}

void btl::Character::FluctuateHate(btl::HateFluctuateType InType, btl::Character* InSourceCharacter, float InValueFloat, int32 InValueInt)
{
	if (IsPlayer())
	{
		if (InType == btl::HateFluctuateType_PlayerHeal)
		{
			InType = btl::HateFluctuateType_Heal;
		}
		else if (InType == btl::HateFluctuateType_PlayerArts)
		{
			InType = btl::HateFluctuateType_Arts;
		}
		else
		{
			return;
		}

		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Enemy,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
			[&](btl::Character* IterCharacter)
		{
			if (ObjHandle == IterCharacter->GetTargetObjHandle())
			{
				IterCharacter->FluctuateHate(InType, this, InValueFloat, InValueInt);
			}

			return false;
		});
	}
	else if (InSourceCharacter and InSourceCharacter->IsPlayer())
	{
		float HateValue = 0.0f;
		btl::HateType HateType = btl::HateType_COUNT;

		switch (InType)
		{
			case btl::HateFluctuateType_Damage:
			{
				HateType = btl::HateType_Normal;
				HateValue = InValueInt * InValueFloat * btl::BalanceAccess::GetHateDamageRate();
				HateValue *= 1.0f + SatisfyEnhanceCondition(btl::EnhanceType_DamageHateUp);

				break;
			}
			case btl::HateFluctuateType_Attack:
			{
				HateType = btl::HateType_Normal;
				HateValue = InValueFloat * btl::BalanceAccess::GetHateAttackRate();

				break;
			}
			case btl::HateFluctuateType_Heal:
			{
				HateType = btl::HateType_Normal;
				HateValue = InValueInt * InValueFloat * btl::BalanceAccess::GetHateHealRate();

				break;
			}
			case btl::HateFluctuateType_Arts:
			{
				HateType = btl::HateType_Arts;
				HateValue = InValueFloat * (((InValueInt - 1) * 120.0f) + 2000.0f);

				break;
			}
		}

		if (InType == btl::HateFluctuateType_Damage and HateValue > 0.0f and GetFightComboType() == btl::FightComboType_Rising)
		{
			return;
		}

		uint32 HateGroupIndex = InSourceCharacter->GetGroupIndex();

		if (HateGroupIndex != NO_INDEX and (not InSourceCharacter->IsBlade() or not InSourceCharacter->GetParameter()->IsDummyBuddy()))
		{
			Parameter->AddHate(HateGroupIndex, HateType, HateValue);
		}
	}
}

void btl::Character::GetAwakeningParams(bool& bOutEnable, bool& bOutActive, float& bOutTimeRatio)
{
	if (btl::BattleGlobal::IsAlwaysAwakening())
	{
		bOutEnable = false;
		bOutActive = true;
		bOutTimeRatio = 1.0f;
	}
	else
	{
		bOutEnable = btl::Utility::IsEnableAwakening(btl::BattleGlobal::IsPlayerAutoOperate() ? btl::CharacterHandle() : Handle);
		bOutTimeRatio = 0.0f;

		GfDataObjAcc DataAcc(ObjHandle);

		if (DataAcc.GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_PNEUMA or btl::BattleGlobal::IsAwakening())
		{
			if (BladeTimerMode == btl::BladeTimerMode_Awakening and BladeTimer > 0.0f)
			{
				bOutTimeRatio = BladeTimer / btl::BalanceAccess::GetAwakeningDuration();
			}

			bOutActive = true;
		}
		else
		{
			bOutActive = false;
		}
	}
}

void btl::Character::AimIKProc()
{
	bool bEnable = false;

	if (mm::OneOf(Animation, btl::AnimationType_Attack, btl::AnimationType_DriverArts, btl::AnimationType_SpAttack, btl::AnimationType_BladeArts))
	{
		if (bIK)
		{
			float Frame = GetAnimationFrame();

			if (IKEndStage < AnimationParam2 or (IKEndStage == AnimationParam2 and Frame >= IKEndFrame))
			{
				bIK = false;
			}
			else if (IKStartStage < AnimationParam2 or (IKStartStage == AnimationParam2 and Frame >= IKStartFrame))
			{
				if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle))
				{
					mm::Vec3 StartPos = Position + mm::Vec3(0.0f, Parameter->GetCapsuleHeight() * 0.5f, 0.0f);
					mm::Vec3 EndPos = TargetCharacter->GetCenterNodePosition();
					mm::Vec3 PitchDirection = btl::Utility::Normalized(EndPos - StartPos);
					mm::Vec3 YawDirection = btl::Utility::Normalized(mm::Vec3(PitchDirection.X, Direction.Y, PitchDirection.Z));

					IKSpineYaw = -mm::Math::RadToDeg(btl::Utility::CalcAngle(Direction, YawDirection, true));
					IKSpinePitch = -mm::Math::RadToDeg(mm::Math::ASin(PitchDirection.Y));

					bEnable = true;
				}
			}
		}
	}

	if (mm::OneOf(IKState, btl::CharacterIKState_Off, btl::CharacterIKState_JustOff))
	{
		if (bEnable)
		{
			IKState = btl::CharacterIKState_JustOn;
		}
		else
		{
			IKState = btl::CharacterIKState_Off;
		}
	}
	else
	{
		if (bEnable)
		{
			IKState = btl::CharacterIKState_On;
		}
		else
		{
			IKState = btl::CharacterIKState_JustOff;
		}
	}
}

void btl::Character::AIUpdate()
{
	btl::ActionType CurAction = Action;

	if (CheckForceExit(CurAction))
	{
		return;
	}

	if (Flags.Test(btl::CharacterFlag_FieldReaction))
	{
		return;
	}

	bool bChainAttack = btl::ChainAttackManager::IsProc(false);

	if (bChainAttack)
	{
		SelectChainAttackSlotProc();
	}
	else
	{
		ChainAttackAutoSelectElapsed = 0.0f;
	}

	float DeltaTime = GetDeltaTime(true, true);

	BladeStandAdjustRejudgeRemaining -= DeltaTime;
	BladeStandAdjustSkipRemaining -= DeltaTime;
	StopAITimeRemaining -= DeltaTime;
	BladeChangeAIElementalComboFinishSwapRemaining -= DeltaTime;
	HealPotionRecheckRemaining -= DeltaTime;

	if (not btl::BladeChangeManager::IsRegister(ObjHandle))
	{
		BladeChangeAIDelayRemaining -= DeltaTime;
	}

	BladeChangeAIPneumaElementChangeElapsed += DeltaTime;

	if (not btl::BattleGlobal::IsBattle()
		or IsControlCharacter()
		or IsDead()
		or bChainAttack
		or btl::BattleGlobal::IsInvalidWarp()
		or btl::BladeArtsManager::IsRegister(ObjHandle)
		or btl::SpAttackManager::IsRegister(ObjHandle)
		or IsFieldReaction()
		or IsExitBattle())
	{
		WarpElapsed = 0.0f;
	}
	else if (not btl::BladeChangeManager::IsRegister(ObjHandle) and not btl::BattleGlobal::IsFutureView())
	{
		if (mm::OneOf(Action, btl::ActionType_PutOutWeapon, btl::ActionType_PutAwayWeapon))
		{
			WarpElapsed = 0.0f;
		}
		else if (IsForward())
		{
			if (mm::OneOf(Action, btl::ActionType_Attack, btl::ActionType_Arts))
			{
				WarpElapsed = 0.0f;
			}
			else if (not IsShackle())
			{
				if (Action == btl::ActionType_Idle)
				{
					WarpElapsed += DeltaTime;
				}
				else if (Action == btl::ActionType_Move
					and not IsMoveFree()
					and not IsMoveAction(btl::ActionType_GetItem)
					and not IsMoveAction(btl::ActionType_Rescue))
				{
					WarpElapsed += DeltaTime;
				}
			}
		}
		else
		{
			if (IsKizunaLink() or IsSendPower())
			{
				WarpElapsed = 0.0f;
			}
			else if (mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Move)
				and not IsBuff(btl::BuffType_Stench)
				and not IsShackle())
			{
				if (btl::Utility::IsTrinityBlade(ObjHandle)
					or IsDummyGroup()
					or GetKizunaStage() != 0)
				{
					WarpElapsed += DeltaTime;
				}
			}
		}
	}

	if (AIMoveData.Mode == btl::AIMoveMode_Goal)
	{
		if (AIMoveData.Flags.Test(btl::AIMoveFlag_Blocked) or MoveStuckElapsed > 0.0f)
		{
			WarpStuckElapsed = mm::Math::Min(WarpStuckElapsed + DeltaTime, btl::BalanceAccess::GetWarpStuckThreshold());
		}
		else
		{
			WarpStuckElapsed = 0.0f;
		}
	}

	if (bBattleStart)
	{
		if (not btl::BattleGlobal::IsBattle())
		{
			bBattleStart = false;
			bBattleStartOneTimeCheck = false;
		}
	}
	else if (btl::BattleGlobal::IsBattle() and Flags.Test(btl::CharacterFlag_BattleOpening))
	{
		if (btl::Character* TargetCharacter = GetTargetCharacter())
		{
			if (IsPlayer() != TargetCharacter->IsPlayer())
			{
				bBattleStart = true;
				bBattleStartOneTimeCheck = true;
			}
		}
	}

	if (IsForward())
	{
		if (IsDriver())
		{
			SetBladeSupportCondition(btl::BuffType_BackAttackUp);

			if (Parameter->IsDebuff() and not IsBuff(btl::BuffType_ShackleBlade))
			{
				SetBladeSupportCondition(btl::BuffType_DebuffCancel);
			}
		}
	}
	else if (IsBlade())
	{
		for (uint32 i = 0; i < btl::BLADE_SUPPORT_MAX; ++i)
		{
			if (BladeSupportInterval[i] > 0.0f)
			{
				BladeSupportInterval[i] = mm::Math::Max(BladeSupportInterval[i] - DeltaTime, 0.0f);
			}
		}

		if (BladeStandSideMemory > 0.0f)
		{
			BladeStandSideMemory = mm::Math::Max(BladeStandSideMemory - DeltaTime, 0.0f);
		}
		else if (BladeStandSideMemory < 0.0f)
		{
			BladeStandSideMemory = mm::Math::Min(BladeStandSideMemory + DeltaTime, 0.0f);
		}
	}

	bool bManualControl = IsManualInputCharacter();
	bool bDead = IsDead();

	if (not bManualControl and bDead)
	{
		if (not IsForward() or not bDeadWarp)
		{
			AI_Warp(CurAction);
		}

		return;
	}

	if (AI_Exit(CurAction))
	{
		NotLandingNotBattleElapsed = 0.0f;

		return;
	}

	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return;
	}

	if (IsExitBattle())
	{
		return;
	}

	if (not btl::BattleGlobal::IsBattle() and Flags.Test(btl::CharacterFlag_BattleOpening))
	{
		return;
	}

	if (IsBackHome())
	{
		return;
	}

	if (Flags.Test(btl::CharacterFlag_PutAwayWeapon))
	{
		return;
	}

	if (IsPlayer() and IsOnSlide())
	{
		return;
	}

	if (Action == btl::ActionType_PutAwayWeapon)
	{
		return;
	}

	if (not btl::BattleChallengeManager::IsEnableOperate())
	{
		return;
	}

	if (btl::BattleChallengeManager::IsResult())
	{
		AI_Move(CurAction, true, nullptr);

		return;
	}

	if (IsControlCharacter())
	{
		if (btl::BattleGlobal::IsValidAutoMode() and IsInputButton(GfPcInput_SwitchAuto))
		{
			btl::BattleGlobal::SwitchPlayerAutoOperate();

			return;
		}

		if (CheckRequestPermit())
		{
			return;
		}

		if (AI_Order())
		{
			return;
		}

		if (AI_ChainAttack())
		{
			return;
		}

		LeverReduceProc(CurAction);
	}
	else
	{
		if (AI_Warp(CurAction))
		{
			return;
		}
	}

	if (IsBanOperate())
	{
		if (IsControlCharacter() and btl::UIManager::IsDispHUD())
		{
			if (IsInputButtonDirect(GfPcInput_BattleArt1)
				or IsInputButtonDirect(GfPcInput_BattleArt2)
				or IsInputButtonDirect(GfPcInput_BattleArt3)
				or IsInputButtonDirect(GfPcInput_BladeArts)
				or IsInputButtonDirect(GfPcInput_BattleBladeChange1)
				or IsInputButtonDirect(GfPcInput_BattleBladeChange2)
				or IsInputButtonDirect(GfPcInput_BattleBladeChange3)
				or IsInputButtonDirect(GfPcInput_OrderRally)
				or IsInputButtonDirect(GfPcInput_ChainAttack)
				or IsInputButtonDirect(GfPcInput_RequestPermit1)
				or IsInputButtonDirect(GfPcInput_RequestPermit2)
				or IsInputButtonDirect(GfPcInput_MindEye))
			{
				btl::BattleGlobal::PlayErrorSe();
			}
		}

		return;
	}

	if (bDead)
	{
		return;
	}

	if (AIMoveData.Mode != btl::AIMoveMode_None)
	{
		AIMoveData.Elapsed += DeltaTime;
	}

	if (not bChainAttack
		and not btl::BladeArtsManager::IsRegister(ObjHandle)
		and not btl::SpAttackManager::IsRegister(ObjHandle)
		and not (IsBlade() and btl::BladeChangeManager::IsRegister(ObjHandle)))
	{
		if (bManualControl)
		{
			if (AI_Rescue(CurAction, btl::CharacterHandle()))
			{
				return;
			}

			if (AI_BladeChange(CurAction))
			{
				return;
			}

			if (AI_MindEye(CurAction))
			{
				return;
			}

			if (AI_OCG(CurAction))
			{
				return;
			}

			if (AI_BladeArts(CurAction, false, true))
			{
				return;
			}

			if (AI_Arts(CurAction, NO_INDEX))
			{
				return;
			}

			if (AI_Attack(CurAction, true))
			{
				return;
			}
		}
		else if (IsProcAI(false))
		{
			if (ObjId == GfBladeId_Hanabuster)
			{
				if (AI_HanaBusterReboot(CurAction))
				{
					return;
				}
			}

			if (AI_KizunaMax(CurAction))
			{
				return;
			}

			if (IsPlayer())
			{
				if (AI_Rescue(CurAction, btl::CharacterHandle()))
				{
					return;
				}
			}

			if (AI_PickupHealPot(CurAction))
			{
				return;
			}

			if (AI_BladeChange(CurAction))
			{
				return;
			}

			if (AI_MindEye(CurAction))
			{
				return;
			}

			if (AI_OCG(CurAction))
			{
				return;
			}

			if (AI_BladeArts(CurAction, false, true))
			{
				return;
			}

			if (not IsForward())
			{
				if (AI_Support(CurAction))
				{
					return;
				}
			}

			if (AI_Attack(CurAction, true))
			{
				return;
			}
		}
	}

	AI_Move(CurAction, true, nullptr);
}

void btl::Character::SetAIMoveGoal(const btl::AIMoveGoalParams& InParams)
{
	ResetAIMove();

	AIMoveData.Mode = btl::AIMoveMode_Goal;
	AIMoveData.Type = InParams.MoveType;
	AIMoveData.ActionType = InParams.ActionType;
	AIMoveData.ActionParam = InParams.ActionParam;
	AIMoveData.bLockTarget = InParams.bLockTarget;
	AIMoveData.Range = InParams.Range;
	AIMoveData.Duration = InParams.Duration;
	AIMoveData.ObjHandle = InParams.ObjHandle;

	if (not InParams.ObjHandle)
	{
		AIMoveData.Position = InParams.Position;
	}

	AIMoveData.Direction = InParams.Direction;
}

void btl::Character::SetDeadVanish()
{
	Flags.Set(btl::CharacterFlag_DeadVanish);
}

void btl::Character::SetScout(bool bInEnable)
{
	if (AIMoveData.Mode == btl::AIMoveMode_Goal)
	{
		if (bInEnable)
		{
			AIMoveData.Duration += 10.0f;
			AIMoveData.Flags.Set(btl::AIMoveFlag_Scout);
		}
		else
		{
			AIMoveData.Flags.Clear(btl::AIMoveFlag_Scout);
		}
	}
}

void btl::Character::SetAIUseNavi(bool bInEnable)
{
	bAIUseNavi = bInEnable;
}

void btl::Character::ResetAIMove()
{
	AIMoveData = btl::AIMoveData();
}

void btl::Character::StopAI(float InTime)
{
	StopAITimeRemaining = mm::Math::Max(StopAITimeRemaining, InTime);
}

bool btl::Character::StopAIMove(bool bInAnimationLoopEnd)
{
	if (AIMoveData.Mode != btl::AIMoveMode_Goal)
	{
		return false;
	}

	if (AIMoveData.ActionType != btl::ActionType_Idle)
	{
		return false;
	}

	if (AIMoveData.Flags.Test(btl::AIMoveFlag_Scout))
	{
		return false;
	}

	if (bInAnimationLoopEnd)
	{
		AIMoveData.Flags.Set(btl::AIMoveFlag_StopAnimationLoopEnd);
	}
	else
	{
		AIMoveData.Flags.Set(btl::AIMoveFlag_Stop);
	}

	return true;
}

bool btl::Character::IsAIMove() const
{
	return AIMoveData.Mode == btl::AIMoveMode_Goal and AIMoveData.ActionType != btl::ActionType_Idle;
}

bool btl::Character::IsProcAI(bool bInIgnoreShackle)
{
	if (not IsBattle())
	{
		return false;
	}

	if (not IsPlayer())
	{
		if (GfGameManager::IsStopEnemyAttack())
		{
			return false;
		}
	}

	if (not btl::BattleGlobal::IsPlayerAutoOperate() and IsControlCharacter())
	{
		return false;
	}

	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (IsExitBattle())
	{
		return false;
	}

	if (Flags.Test(btl::CharacterFlag_BattleOpening))
	{
		if (not btl::BattleGlobal::IsBattle())
		{
			return false;
		}
	}

	if (IsBackHome() or Flags.Test(btl::CharacterFlag_PutAwayWeapon))
	{
		return false;
	}

	if (IsPlayer() and IsForward())
	{
		if (GfObjUtil::GetType(TargetObjHandle) != GfObjType_Enemy)
		{
			return false;
		}
	}

	if (IsBanOperate())
	{
		return false;
	}

	uint32 GroupIndex = GetGroupIndex();

	if (GroupIndex != NO_INDEX)
	{
		if (not GetGroup())
		{
			return false;
		}

		if (IsPlayer() and GroupIndex == btl::DataManager::GetPermitGroupIndex())
		{
			return false;
		}

		if (btl::BladeChangeManager::IsRegister(ObjHandle))
		{
			if (IsBlade())
			{
				return false;
			}

			if (not bCancelComboEnable)
			{
				return false;
			}
		}

		if (btl::BladeArtsManager::IsRegister(ObjHandle))
		{
			return false;
		}

		if (btl::SpAttackManager::IsRegister(ObjHandle))
		{
			return false;
		}
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (IsDead())
	{
		return false;
	}

	if (StopAITimeRemaining > 0.0f)
	{
		return false;
	}

	if (not bInIgnoreShackle and IsShackle())
	{
		return false;
	}

	if (IsPlayer() and IsOnSlide())
	{
		return false;
	}

	if (not btl::BattleChallengeManager::IsEnableOperate())
	{
		return false;
	}

	return true;
}

bool btl::Character::IsManualInputCharacter()
{
	if (btl::BattleGlobal::IsPlayerAutoOperate())
	{
		return false;
	}

	return IsControlCharacter();
}

bool btl::Character::AI_Exit(btl::ActionType InAction)
{
	if (not IsPlayer())
	{
		if (btl::BattleChallengeManager::IsProc())
		{
			return false;
		}
	}

	bool bCanExit = false;

	switch (InAction)
	{
		case btl::ActionType_Idle:
		case btl::ActionType_Move:
			bCanExit = true;
			break;
		case btl::ActionType_Attack:
			bCanExit = IsControlCharacter();
			break;
		case btl::ActionType_Arts:
			bCanExit = IsOnSlide();
			break;
	}

	if (not bCanExit)
	{
		return false;
	}

	if (Flags.Test(btl::CharacterFlag_Landing))
	{
		NotLandingNotBattleElapsed = 0.0f;
	}
	else
	{
		if (btl::BattleGlobal::IsBattle())
		{
			NotLandingNotBattleElapsed = 0.0f;
		}
		else
		{
			NotLandingNotBattleElapsed += DeltaRealTime;
		}

		if (NotLandingNotBattleElapsed < 5.0f)
		{
			Flags.Clear(btl::CharacterFlag_PutAwayWeapon);

			return false;
		}
	}

	if (not IsPlayer())
	{
		if (btl::ChainAttackManager::IsProc(false))
		{
			Flags.Clear(btl::CharacterFlag_PutAwayWeapon);

			return false;
		}

		if (btl::BattleGlobal::IsEnableBattle())
		{
			if (not IsBackHome() and not IsExitBattle())
			{
				return false;
			}
		}
		else if (btl::BattleGlobal::IsQuestEventEnemy() and btl::BattleGlobal::IsHpLimitQuest())
		{
			return false;
		}

		if (IsDead())
		{
			return false;
		}

		SetAction(btl::ActionType_PutAwayWeapon);

		return true;
	}
	else
	{
		if (Flags.Test(btl::CharacterFlag_FallHitDead)
			or btl::BattleGlobal::IsGameOver()
			or IsBuff(btl::BuffType_Taunt)
			or btl::ChainAttackManager::IsProc(false)
			or btl::BattleGlobal::IsAlwaysAwakening())
		{
			Flags.Clear(btl::CharacterFlag_PutAwayWeapon);

			return false;
		}

		if (Flags.Test(btl::CharacterFlag_PutAwayWeapon))
		{
			SetAction(btl::ActionType_PutAwayWeapon);

			return true;
		}

		if (IsControlCharacter())
		{
			if (btl::BattleGlobal::IsEnableBattle() or not btl::BattleGlobal::IsQuestEventEnemy() or not btl::BattleGlobal::IsHpLimitQuest())
			{
				if (not btl::BattleGlobal::IsPutAwayWeapon() and (btl::BattleGlobal::IsQuestEventEnemy() or btl::BattleGlobal::IsHpLimitQuest()))
				{
					if (IsExitBattle())
					{
						SetAction(btl::ActionType_PutAwayWeapon);

						return true;
					}

					if (IsOnSlide())
					{
						SetAction(btl::ActionType_PutAwayWeapon);

						return true;
					}
				}
				else
				{
					if (not btl::BattleGlobal::IsEnableBattle()
						or not TargetObjHandle
						or GfObjUtil::GetType(TargetObjHandle) != GfObjType_Enemy
						or IsOnSlide())
					{
						SetAction(btl::ActionType_PutAwayWeapon);

						return true;
					}

					if ((Flags.Test(btl::CharacterFlag_BattleOpening) and not btl::BattleGlobal::IsBattle())
						or btl::BattleChallengeManager::IsWin())
					{
						if (InAction != btl::ActionType_Attack)
						{
							SetAction(btl::ActionType_PutAwayWeapon);
							NotifyTalkTrigger(btl::TalkTriggerType_Win, btl::BattleGlobal::GetPlayerDeadCount());

							return true;
						}
					}
				}
			}

			if (not btl::BattleGlobal::IsPlayerAutoOperate())
			{
				btl::UIManager::EnableExitBattleInput();

				if (btl::UIManager::IsDispHUD() and IsInputButton(GfPcInput_BattleEnd))
				{
					btl::UIManager::NotifyInput(btl::UIInputType_ExitBattle);

					if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
					{
						if (BuddyCharacter->IsHanaBusterReboot())
						{
							BuddyCharacter->NotifyTalkTrigger(btl::TalkTriggerType_HanaBusterNoExit);

							return true;
						}
					}

					btl::BattleGlobal::SetAwakening(false);

					Flags.Set(btl::CharacterFlag_PutAwayWeapon);

					return true;
				}
			}
		}
		else
		{
			btl::Character* FollowCharacter = nullptr;

			if (not IsForward())
			{
				FollowCharacter = GetBuddyCharacterNoDummy();
			}

			if (not FollowCharacter)
			{
				if (not btl::BattleGlobal::IsBattle() or not btl::BattleGlobal::IsExitBattle())
				{
					FollowCharacter = btl::CharacterManager::GetCharacter(btl::BattleGlobal::GetPartyLeaderObjHandle());
				}
			}

			if (not FollowCharacter)
			{
				return false;
			}

			if (not FollowCharacter->IsAction(btl::ActionType_PutAwayWeapon)
				and FollowCharacter->IsBattle()
				and not IsOnSlide())
			{
				return false;
			}

			Flags.Set(btl::CharacterFlag_PutAwayWeapon);

			if (IsBlade() and ObjId == GfBladeId_Pneuma)
			{
				btl::BattleGlobal::SetAwakening(false);
			}
		}
	}

	return false;
}

bool btl::Character::AI_Warp(btl::ActionType InAction)
{
	if (IsControlCharacter())
	{
		return false;
	}

	mm::Vec3 WarpPosition;
	bool bWarpCameraDir;

	if (CheckWarp(InAction, WarpPosition, bWarpCameraDir))
	{
		if (not IsForward())
		{
			WarpDelayElapsed += GetDeltaRealFrame();

			if (WarpDelayElapsed < 5.0f)
			{
				return false;
			}

			WarpDelayElapsed = 0.0f;
		}

		SetWarp(WarpPosition, bWarpCameraDir, 2.0f);

		bDeadWarp = InAction == btl::ActionType_Dead;

		return true;
	}

	if (InAction == btl::ActionType_Dead and IsLanding() and IsForward())
	{
		bDeadWarp = true;
	}

	WarpDelayElapsed = 0.0f;

	return false;
}

bool btl::Character::AI_PickupHealPot(btl::ActionType InAction)
{
	if (not Flags.Test(btl::CharacterFlag_EnablePickupHealPotion)
		or not IsPlayer()
		or not IsForward())
	{
		return false;
	}

	if (not IsProcAI(false)
		or IsAIMove()
		or not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack))
	{
		HealPotionRecheckRemaining = FLT_MAX;

		return false;
	}

	mm::Vec3 PotionPosition;
	GfObjHandle PotionObjHandle = GetNearHealPotionPosition(PotionPosition, -1.0f);

	if (not PotionObjHandle)
	{
		HealPotionRecheckRemaining = FLT_MAX;

		return false;
	}

	float LeaderDistance = FLT_MAX;
	float SearchDistance = -1.0f;
	bool bLowHp = false;
	bool bOtherPickup = btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
		[&](btl::Character* IterCharacter)
	{
		if (IterCharacter != this and IterCharacter->IsMoveAction(btl::ActionType_GetItem))
		{
			return true;
		}

		if (IterCharacter != this and IterCharacter->IsControlCharacter())
		{
			LeaderDistance = mm::Math::Max(mm::Vec3::Distance(PotionPosition, IterCharacter->Position) - IterCharacter->Parameter->GetRadius(), 0.0f);
		}

		if (not bLowHp)
		{
			float HpRate = IterCharacter->Parameter->GetHpRate();

			if (HpRate <= 0.6f)
			{
				bLowHp = true;
				SearchDistance = btl::BalanceAccess::GetHealPotionSearchDistanceLowHp();
			}
			else if (SearchDistance < 0.0f and HpRate <= 0.8f)
			{
				SearchDistance = btl::BalanceAccess::GetHealPotionSearchDistance();
			}
		}

		return false;
	});
	float Distance = mm::Math::Max(mm::Vec3::Distance(Position, PotionPosition) - Parameter->GetRadius(), 0.0f);

	if (IsBuff(btl::BuffType_ShackleDriver))
	{
		Distance *= 0.5f;
	}

	if (bOtherPickup
		or Distance > SearchDistance
		or (not bLowHp and (Distance > LeaderDistance or btl::HateRingManager::GetHateEnemyCount(GetGroupIndex()) >= 1)))
	{
		HealPotionRecheckRemaining = FLT_MAX;

		return false;
	}

	if (HealPotionRecheckRemaining > 0.0f)
	{
		HealPotionRecheckRemaining = mm::Math::Min(HealPotionRecheckRemaining, Distance / 30.0f);

		return false;
	}

	HealPotionRecheckRemaining = FLT_MAX;

	mm::Vec3 MoveDirection;

	if (not GetTargetPosDirection(MoveDirection, PotionPosition, true, true))
	{
		return false;
	}

	if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
	{
		InitializeMoveDirRateCommand(*Command, MoveDirection, 1.0f, false);

		btl::AIMoveGoalParams Params;

		Params.ObjHandle = PotionObjHandle;
		Params.Direction = MoveDirection;
		Params.Range = 0.5f;
		Params.Duration = bLowHp ? btl::BalanceAccess::GetHealPotionMoveDurationLowHp() : btl::BalanceAccess::GetHealPotionMoveDuration();
		Params.ActionType = btl::ActionType_GetItem;
		Params.MoveType = btl::AIMoveType_Target;

		SetAIMoveGoal(Params);

		bAIUseNavi = true;

		return true;
	}

	return false;
}

bool btl::Character::AI_Move(btl::ActionType InAction, bool bInUpdate, const btl::AIMoveParams* InParams)
{
	if (Animation == btl::AnimationType_COUNT)
	{
		return false;
	}

	btl::Character* BuddyCharacter = GetBuddyCharacter();
	btl::Character* BuddyTargetCharacter = BuddyCharacter ? BuddyCharacter->GetTargetCharacter() : nullptr;

	if (btl::ChainAttackManager::IsProc(false))
	{
		if (not IsPlayer())
		{
			return false;
		}

		if (btl::ChainAttackManager::IsSelectAction())
		{
			return false;
		}

		if (not IsControlCharacter())
		{
			uint32 LeaderGroupIndex = btl::ChainAttackManager::GetGroupIndex();

			if (LeaderGroupIndex == NO_INDEX)
			{
				LeaderGroupIndex = btl::Utility::GetPartyIndex(btl::BattleGlobal::GetPartyLeaderObjHandle());
			}

			if (LeaderGroupIndex != GetGroupIndex())
			{
				if (AIMoveData.Mode == btl::AIMoveMode_Goal)
				{
					ResetAIMove();
				}

				return false;
			}
		}
	}
	else if (not IsForward() and IsBuff(btl::BuffType_Stench))
	{
		if (not bInUpdate)
		{
			return false;
		}

		mm::Vec3 MoveDirection;

		if (AIMoveData.Mode == btl::AIMoveMode_Avoid)
		{
			bool bRange = btl::Utility::CheckInRange(Position, BuddyCharacter, AIMoveData.Range, true);
			bool bEnd;

			if (bRange)
			{
				bEnd = AIMoveData.ActionType != btl::ActionType_None;
			}
			else
			{
				bEnd = AIMoveData.ActionType == btl::ActionType_None;
			}

			if (bEnd)
			{
				TurnToObject(BuddyCharacter->ObjHandle);
				SetAction(btl::ActionType_Idle);
				ResetAIMove();

				return true;
			}

			if (bRange)
			{
				MoveDirection = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, Position);
			}
			else
			{
				MoveDirection = btl::Utility::GetDirectionXZ(Position, BuddyCharacter->Position);
			}
		}
		else
		{
			uint32 LinkId = Parameter->GetKizunaLinkId();
			float LinkRange = BTL_Bl_KizunaLink_LinkNum(LinkId) / 100.0f * btl::BalanceAccess::GetBladeMoveLinkDistanceRate();
			float DeadRange = BTL_Bl_KizunaLink_DeadNum(LinkId) / 100.0f * btl::BalanceAccess::GetBladeMoveDeadDistanceRate();
			bool bLinkRange = btl::Utility::CheckInRange(Position, BuddyCharacter, LinkRange, true);
			bool bDeadRange = btl::Utility::CheckInRange(Position, BuddyCharacter, DeadRange + 2.0f, true);

			if (not bLinkRange and bDeadRange)
			{
				ResetAIMove();

				return false;
			}

			AIMoveData.Mode = btl::AIMoveMode_Avoid;
			AIMoveData.ActionType = bLinkRange ? btl::ActionType_None : btl::ActionType_Idle;
			AIMoveData.Range = DeadRange;

			if (bLinkRange)
			{
				MoveDirection = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, Position);
			}
			else
			{
				MoveDirection = btl::Utility::GetDirectionXZ(Position, BuddyCharacter->Position);
			}
		}

		if (mm::Vec3::LengthSqrXZ(MoveDirection) <= MM_SMALL_FLOAT)
		{
			MoveDirection = -TurnDirection;
		}

		if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
		{
			InitializeMoveDirRateCommand(*Command, MoveDirection, 1.0f, false);
		}

		return true;
	}

	btl::AIMoveData MoveData = AIMoveData;

	if (MoveData.Mode == btl::AIMoveMode_Goal)
	{
		if (not bInUpdate)
		{
			return false;
		}

		if (MoveData.Flags.Test(btl::AIMoveFlag_Stop))
		{
			ResetAIMove();

			return false;
		}

		if (MoveData.Flags.Test(btl::AIMoveFlag_StopAnimationLoopEnd) and Flags.Test(btl::CharacterFlag_AnimationLoopEnd))
		{
			ResetAIMove();

			return false;
		}

		if (InAction != btl::ActionType_Move)
		{
			if (MoveData.Elapsed >= ml::FrameToTime(3.0f))
			{
				ResetAIMove();
			}

			return false;
		}

		if (MoveData.ObjHandle and not GfObjUtil::IsValid(MoveData.ObjHandle))
		{
			ResetAIMove();

			return false;
		}

		bool bNeedsMove = false;

		if (MoveData.ActionType == btl::ActionType_Rescue and btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_SEGMENT_MAX)
		{
			MoveData.ActionType = btl::ActionType_Idle;
		}
		else if (MoveData.Type == btl::AIMoveType_Blade)
		{
			if (not IsForward() and BuddyCharacter and BuddyTargetCharacter)
			{
				mm::Vec3 DriverToTargetDir = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, BuddyTargetCharacter->Position);
				mm::Vec3 DriverToBladeDir = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, Position);
				float TargetToBladeAngle = btl::Utility::CalcAngle(DriverToTargetDir, DriverToBladeDir, false);

				if (mm::Math::IsWithin(mm::Math::RadToDeg(TargetToBladeAngle), BladeStandAngle - 20, BladeStandAngle + 20))
				{
					mm::Vec3 GoalPosition;

					if (GetBladeMovePos(GoalPosition, BuddyCharacter, &DriverToTargetDir, true))
					{
						bNeedsMove = mm::Vec3::DistanceXZ(Position, GoalPosition) > MoveData.Range;
					}
				}
				else
				{
					bNeedsMove = true;
				}
			}
		}
		else if (MoveData.Type == btl::AIMoveType_Backward)
		{
			bNeedsMove = not btl::Utility::CheckInRange(Position, MoveData.Position, 0.7f, true);
		}
		else if (mm::OneOf(MoveData.Type, btl::AIMoveType_SatelliteRight, btl::AIMoveType_SatelliteLeft))
		{
			bNeedsMove = true;
		}
		else if (MoveData.ObjHandle)
		{
			if (MoveData.ActionType == btl::ActionType_GetItem)
			{
				mm::Vec3 GoalPosition;

				if (btl::Utility::GetObjectPosition(MoveData.ObjHandle, GoalPosition))
				{
					bNeedsMove = not btl::Utility::CheckInRange(Position, GoalPosition, MoveData.Range, true);
				}
			}
			else
			{
				bNeedsMove = not btl::Utility::CheckInRange(Position, MoveData.ObjHandle, MoveData.Range, true);
			}
		}
		else
		{
			bNeedsMove = not btl::Utility::CheckInRange(Position, MoveData.Position, MoveData.Range, true);
		}

		if (bNeedsMove)
		{
			if (MoveStuckElapsed >= 30.0f or TurnStuckElapsed > 10.0f or MoveData.Elapsed >= MoveData.Duration)
			{
				if (MoveData.ActionType == btl::ActionType_GetItem)
				{
					GfFieldObjDropItem::ApplyGetItem(MoveData.ObjHandle, ObjHandle);
				}

				if (MoveData.Flags.Test(btl::AIMoveFlag_Scout))
				{
					ScoutProc();
				}

				btl::ActionType ActionType = btl::ActionType_Idle;
				int32 ActionParam = 0;

				if (MoveData.ActionType == btl::ActionType_Rescue)
				{
					btl::Character* RescueCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(MoveData.ActionParam));

					if (RescueCharacter and mm::Math::Abs(Position.Y - RescueCharacter->Position.Y) <= btl::BalanceAccess::GetRescueMaxHeightDifference())
					{
						ActionType = btl::ActionType_Rescue;
						ActionParam = MoveData.ActionParam;
					}
				}

				SetAction(ActionType, false, ActionParam);

				if (MoveData.Type == btl::AIMoveType_Blade)
				{
					if (btl::GroupData* Group = GetGroup())
					{
						if (not Group->IsKizunaLink())
						{
							bWarpForce = true;
							WarpDelayElapsed = 10.0f;
						}
					}

					BladeStandAdjustSkipRemaining = 5.0f;
				}

				ResetAIMove();

				return true;
			}
			else if (mm::OneOf(MoveData.Type, btl::AIMoveType_SatelliteRight, btl::AIMoveType_SatelliteLeft))
			{
				if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock))
				{
					InitializeMoveLockCommand(*Command, MoveData.Type == btl::AIMoveType_SatelliteRight ? 1.0f : -1.0f, 0.0f, false, true, true);
				}

				return true;
			}
			else
			{
				bool bBlocked = false;

				if (MoveData.Flags.Test(btl::AIMoveFlag_Direction))
				{
				}
				else if (MoveData.Type == btl::AIMoveType_Backward)
				{
					MoveData.Direction = -TurnDirection;
				}
				else if (not MoveData.ObjHandle)
				{
					if (not GetTargetPosDirection(MoveData.Direction, MoveData.Position, true, bAIUseNavi))
					{
						return false;
					}

					bBlocked = Flags.Test(btl::CharacterFlag_NaviFail);
				}
				else if (MoveData.Type == btl::AIMoveType_Blade)
				{
					if (not GetBladeMovePos(MoveData.Position, BuddyCharacter, nullptr, true))
					{
						return false;
					}

					if (not GetTargetPosDirection(MoveData.Direction, MoveData.Position, true, bAIUseNavi))
					{
						return false;
					}

					bBlocked = Flags.Test(btl::CharacterFlag_NaviFail);
				}
				else if (MoveData.Type == btl::AIMoveType_Target)
				{
					if (not btl::Utility::GetObjectPosition(MoveData.ObjHandle, MoveData.Position))
					{
						return false;
					}

					if (not GetTargetPosDirection(MoveData.Direction, MoveData.Position, true, bAIUseNavi))
					{
						return false;
					}

					bBlocked = Flags.Test(btl::CharacterFlag_NaviFail);

					if (bBlocked)
					{
						if (btl::Character* GoalCharacter = btl::CharacterManager::GetCharacter(MoveData.ObjHandle))
						{
							if (not GoalCharacter->IsLanding())
							{
								bBlocked = false;
							}
						}
					}
				}
				else
				{
					return false;
				}

				if (MoveData.Type == btl::AIMoveType_Blade)
				{
					if (not MoveData.bLockTarget and BuddyCharacter and BuddyTargetCharacter)
					{
						uint32 KizunaLinkId = Parameter->GetKizunaLinkId();
						float KizunaLinkRange = BTL_Bl_KizunaLink_LinkNum(KizunaLinkId) / 100.0f;

						if (btl::Utility::CheckInRange(Position, BuddyCharacter, KizunaLinkRange + Parameter->GetKizunaLinkRangeAdd() + 2.0f, true))
						{
							mm::Vec3 DriverToTargetDir = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, BuddyTargetCharacter->Position);
							mm::Vec3 DriverToBladeDir = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, Position);
							float TargetToBladeAngle = btl::Utility::CalcAngle(DriverToTargetDir, DriverToBladeDir, false);

							if (TargetToBladeAngle >= mm::Math::DegToRad(90.0f))
							{
								if (IsKizunaLink())
								{
									MoveData.bLockTarget = true;
								}
							}
						}
					}

					if (MoveData.bLockTarget)
					{
						MoveData.ObjHandle = BuddyCharacter->TargetObjHandle;

						TargetObjHandle = MoveData.ObjHandle;
					}
				}

				if (MoveData.bLockTarget)
				{
					if (not MoveData.ObjHandle or btl::Utility::GetObjectPosition(MoveData.ObjHandle, MoveData.Position))
					{
						mm::Vec3 GoalDirection = btl::Utility::GetDirectionXZ(Position, MoveData.Position);
						float MoveAngle = btl::Utility::CalcAngle(GoalDirection, MoveData.Direction, true);
						float MoveAngleSin;
						float MoveAngleCos;

						mm::Math::SinCos(MoveAngle, MoveAngleSin, MoveAngleCos);

						if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock))
						{
							InitializeMoveLockCommand(*Command, -MoveAngleSin, MoveAngleCos, false, MoveData.Type != btl::AIMoveType_Backward, false);
						}
					}
				}
				else
				{
					if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
					{
						InitializeMoveDirRateCommand(*Command, MoveData.Direction, 1.0f, false);
					}
				}

				AIMoveData.Direction = MoveData.Direction;
				AIMoveData.Flags.Set(btl::AIMoveFlag_Blocked, bBlocked);
			}
		}
		else
		{
			if (MoveData.Flags.Test(btl::AIMoveFlag_Scout))
			{
				ScoutProc();
			}

			if (MoveData.Type == btl::AIMoveType_Blade)
			{
				BladeStandAdjustSkipRemaining = ml::FrameToTime(10.0f);
			}

			if (MoveData.ActionType == btl::ActionType_GetItem)
			{
				MoveData.ActionType = btl::ActionType_Idle;
			}
			else if (IsAttackAction(MoveData.ActionType, true))
			{
				btl::Character* GoalCharacter = btl::CharacterManager::GetCharacter(MoveData.ObjHandle);

				if (not GoalCharacter or GoalCharacter->IsDead())
				{
					MoveData.ActionType = btl::ActionType_Idle;
				}
			}

			SetAction(MoveData.ActionType, false, MoveData.ActionParam);

			if (MoveData.ActionType == btl::ActionType_Idle)
			{
				if (not IsForward() and MoveData.ObjHandle)
				{
					TurnToObject(MoveData.ObjHandle);
				}
				else if (not IsPlayer() and TargetObjHandle)
				{
					TurnToTarget();
				}
			}

			ResetAIMove();
		}

		return true;
	}
	else if (InAction == btl::ActionType_BladeArts and ActionStorage.BladeArts.bDriverMove)
	{
		if (not bInUpdate)
		{
			return false;
		}

		if (btl::BattleGlobal::IsPlayerAutoOperate())
		{
			return false;
		}

		if (not IsControlCharacter())
		{
			return false;
		}

		if (btl::ChainAttackManager::IsProc(false))
		{
			return false;
		}

		mm::Vec3 MoveTargetDirection;

		if (not IsInputStick(&MoveTargetDirection, not btl::BattleGlobal::IsAutoCamera()))
		{
			return false;
		}

		if (btl::BattleGlobal::IsAutoCamera())
		{
			if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock))
			{
				InitializeMoveLockCommand(*Command, MoveTargetDirection.X, MoveTargetDirection.Y, true, true, true);
			}
		}
		else
		{
			if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
			{
				InitializeMoveDirRateCommand(*Command, MoveTargetDirection, 1.0f, true);
			}
		}

		return true;
	}
	else
	{
		bool bManualControl = IsManualInputCharacter();

		if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack))
		{
			if (not bManualControl
				or InAction != btl::ActionType_Arts
				or not AttackFlags.Test(btl::AttackFlag_ArtsMove))
			{
				return false;
			}
		}

		if (bManualControl)
		{
			if (btl::ChainAttackManager::IsProc(false))
			{
				return false;
			}

			mm::Vec3 MoveTargetDirection;

			if (not IsInputStick(&MoveTargetDirection, not btl::BattleGlobal::IsAutoCamera()))
			{
				return false;
			}

			if (btl::BattleGlobal::IsAutoCamera())
			{
				if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock))
				{
					InitializeMoveLockCommand(*Command, MoveTargetDirection.X, MoveTargetDirection.Y, false, true, true);
				}
			}
			else
			{
				if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
				{
					InitializeMoveDirRateCommand(*Command, MoveTargetDirection, 1.0f, false);
				}
			}

			return true;
		}
		else if (IsForward())
		{
			if (bInUpdate)
			{
				if (not IsPlayer())
				{
					return false;
				}

				if (btl::BattleGlobal::IsBattle())
				{
					return false;
				}
			}

			btl::AIMoveParams MoveParams;

			if (InParams)
			{
				MoveParams = *InParams;
			}
			else
			{
				MoveParams = btl::AIMoveParams();
			}

			if (MoveParams.Type == btl::AIMoveType_Backward)
			{
				MoveParams.ObjHandle = GfObjHandle();
			}
			else if (MoveParams.Type == btl::AIMoveType_Position and MoveParams.Position)
			{
				MoveParams.ObjHandle = GfObjHandle();
			}
			else if (not MoveParams.ObjHandle)
			{
				MoveParams.ObjHandle = TargetObjHandle;
			}

			if (btl::Character* MoveTargetCharacter = btl::CharacterManager::GetCharacter(MoveParams.ObjHandle))
			{
				if (IsPlayer())
				{
					if (not btl::BattleGlobal::IsMainTarget())
					{
						if (not bInUpdate)
						{
							return false;
						}

						MoveParams.ObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();
					}
					else if (not MoveTargetCharacter->IsBattle())
					{
						if (MoveParams.ObjHandle != btl::BattleGlobal::GetMainTargetObjHandle())
						{
							if (not bInUpdate)
							{
								return false;
							}

							MoveParams.ObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();
						}
					}
				}
			}
			else
			{
				MoveParams.ObjHandle = GfObjHandle();
			}

			if (mm::OneOf(MoveParams.Type, btl::AIMoveType_SatelliteRight, btl::AIMoveType_SatelliteLeft))
			{
				if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock))
				{
					InitializeMoveLockCommand(*Command, MoveParams.Type == btl::AIMoveType_SatelliteRight ? 1.0f : -1.0f, 0.0f, false, true, true);
				}

				btl::AIMoveGoalParams MoveGoalParams;

				MoveGoalParams.MoveType = MoveParams.Type;
				MoveGoalParams.ActionType = btl::ActionType_Idle;
				MoveGoalParams.ObjHandle = MoveParams.ObjHandle;
				MoveGoalParams.Direction = mm::Vec3::UnitZ;
				MoveGoalParams.Duration = MoveParams.Duration;
				MoveGoalParams.bLockTarget = true;

				SetAIMoveGoal(MoveGoalParams);

				return true;
			}
			else
			{
				mm::Vec3 MoveTargetPosition = mm::Vec3::Zero;
				float AcceptanceRange;

				if (bInUpdate)
				{
					float CheckRange;

					if (IsPlayer())
					{
						float AttackRange;

						if (IsInAttackRange(0, &AttackRange))
						{
							AcceptanceRange = 4.0f;
							CheckRange = 6.0f;
						}
						else
						{
							AcceptanceRange = mm::Math::Max(AttackRange - 1.0f, AttackRange * 0.8f);
							CheckRange = AttackRange;
						}
					}
					else
					{
						AcceptanceRange = 4.5f;
						CheckRange = 8.4f;
					}

					if (MoveParams.ObjHandle)
					{
						if (btl::Utility::CheckInRange(Position, MoveParams.ObjHandle, CheckRange, true))
						{
							return false;
						}
					}
				}
				else
				{
					AcceptanceRange = 0.7f;
					MoveParams.Range = mm::Math::Max(MoveParams.Range - AcceptanceRange, AcceptanceRange);

					if (MoveParams.Position)
					{
						MoveTargetPosition = *MoveParams.Position;
					}
					else if (MoveParams.Type == btl::AIMoveType_Backward)
					{
						MoveTargetPosition = Position - (TurnDirection * MoveParams.Range);
					}
					else if (MoveParams.ObjHandle)
					{
						btl::Character* MoveTargetCharacter = btl::CharacterManager::GetCharacter(MoveParams.ObjHandle);
						float MoveDistance = MoveParams.Range + MoveTargetCharacter->Parameter->GetRadius();

						if (MoveParams.Type == btl::AIMoveType_Target)
						{
							mm::Vec3 TargetDirection = btl::Utility::GetDirectionXZ(MoveTargetCharacter->Position, Position);

							MoveTargetPosition = MoveTargetCharacter->Position + (TargetDirection * MoveDistance);
						}
						else if (MoveParams.Type == btl::AIMoveType_Front)
						{
							MoveTargetPosition = MoveTargetCharacter->Position + (MoveTargetCharacter->Direction * MoveDistance);
						}
						else if (MoveParams.Type == btl::AIMoveType_Side)
						{
							mm::Vec3 SideDirection = btl::Utility::GetCrossDirection(MoveTargetCharacter->Direction, true);
							mm::Vec3 SidePosition1 = MoveTargetCharacter->Position - (SideDirection * MoveDistance);
							mm::Vec3 SidePosition2 = MoveTargetCharacter->Position + (SideDirection * MoveDistance);
							float DistanceSqr1 = mm::Vec3::DistanceSqrXZ(Position, SidePosition1);
							float DistanceSqr2 = mm::Vec3::DistanceSqrXZ(Position, SidePosition2);

							if (DistanceSqr1 >= DistanceSqr2)
							{
								MoveTargetPosition = SidePosition2;
							}
							else
							{
								MoveTargetPosition = SidePosition1;
							}
						}
						else if (MoveParams.Type == btl::AIMoveType_Left)
						{
							mm::Vec3 LeftDirection = btl::Utility::GetCrossDirection(MoveTargetCharacter->Direction, true);

							MoveTargetPosition = MoveTargetCharacter->Position + (LeftDirection * MoveDistance);
						}
						else if (MoveParams.Type == btl::AIMoveType_Right)
						{
							mm::Vec3 RightDirection = btl::Utility::GetCrossDirection(MoveTargetCharacter->Direction, false);

							MoveTargetPosition = MoveTargetCharacter->Position + (RightDirection * MoveDistance);
						}
						else
						{
							MoveTargetPosition = MoveTargetCharacter->Position - (MoveTargetCharacter->Direction * MoveDistance);
						}
					}

					float CheckRange = AcceptanceRange;

					if (not mm::OneOf(MoveParams.Type, btl::AIMoveType_Backward, btl::AIMoveType_Position))
					{
						CheckRange += Parameter->GetRadius();
					}

					if (btl::Utility::CheckInRange(Position, MoveTargetPosition, CheckRange, true))
					{
						return false;
					}
				}

				mm::Vec3 MoveTargetDirection;
				bool bMoveLock;

				if (MoveParams.Type == btl::AIMoveType_Backward)
				{
					if (MoveParams.Position)
					{
						if (not btl::Utility::CalcDirectionXZ(*MoveParams.Position, Position, MoveTargetDirection))
						{
							return false;
						}
					}
					else
					{
						MoveTargetDirection = -TurnDirection;
					}

					if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock))
					{
						InitializeMoveLockCommand(*Command, 0.0f, -1.0f, false, false, false);
					}

					bMoveLock = true;
				}
				else
				{
					if (bInUpdate)
					{
						mm::Vec3 TargetPosition;

						if (not btl::Utility::GetObjectPosition(TargetObjHandle, TargetPosition))
						{
							return false;
						}

						if (not GetTargetPosDirection(MoveTargetDirection, TargetPosition, true, bAIUseNavi))
						{
							return false;
						}
					}
					else
					{
						if (not GetTargetPosDirection(MoveTargetDirection, MoveTargetPosition, true, bAIUseNavi))
						{
							return false;
						}
					}

					if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
					{
						InitializeMoveDirRateCommand(*Command, MoveTargetDirection, 1.0f, false);
					}

					bMoveLock = false;
				}

				if (MoveParams.Type == btl::AIMoveType_Target)
				{
					MoveParams.Range += AcceptanceRange + Parameter->GetRadius();
				}
				else if (MoveParams.Type != btl::AIMoveType_Backward)
				{
					MoveParams.Range = AcceptanceRange;
					MoveParams.ObjHandle = GfObjHandle();
				}

				btl::AIMoveGoalParams MoveGoalParams;

				MoveGoalParams.MoveType = MoveParams.Type;
				MoveGoalParams.ActionType = btl::ActionType_Idle;
				MoveGoalParams.ObjHandle = MoveParams.ObjHandle;
				MoveGoalParams.Position = MoveTargetPosition;
				MoveGoalParams.Direction = MoveTargetDirection;
				MoveGoalParams.Range = MoveParams.Range;
				MoveGoalParams.Duration = MoveParams.Duration;
				MoveGoalParams.bLockTarget = bMoveLock;

				SetAIMoveGoal(MoveGoalParams);

				if (not bMoveLock and Flags.Test(btl::CharacterFlag_NaviFail))
				{
					AIMoveData.Flags.Set(btl::AIMoveFlag_Blocked);
				}

				return true;
			}
		}
		else
		{
			if (not bInUpdate)
			{
				return false;
			}

			if (not BuddyCharacter or not BuddyTargetCharacter)
			{
				return false;
			}

			mm::Vec3 DriverToTargetDir = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, BuddyTargetCharacter->Position);
			mm::Vec3 DriverToBladeDir = btl::Utility::GetDirectionXZ(BuddyCharacter->Position, Position);
			float BuddyDistance = mm::Vec3::DistanceXZ(Position, BuddyCharacter->Position) - Parameter->GetRadius() - BuddyCharacter->Parameter->GetRadius();
			float SpAttackRecastRate = GetArtsSlot(btl::ARTS_SLOT_BLADE_SP_ATTACK).GetRecastRate();
			uint32 KizunaLinkId = Parameter->GetKizunaLinkId();
			float KizunaStartRange = BTL_Bl_KizunaLink_AppStNum(KizunaLinkId) / 100.0f;
			bool bAdjustMove = false;

			if (BuddyDistance < KizunaStartRange + (Parameter->GetKizunaLinkRangeAdd() * 0.75f))
			{
				BladeStandAdjustCondElapsed = 0.0f;

				bAdjustMove = true;
			}
			else if (BladeStandAdjustRejudgeRemaining <= 0.0f)
			{
				BladeStandAdjustRejudgeRemaining = ml::FrameToTime(BTL_Bl_KizunaLink_ReJudgef(KizunaLinkId));

				uint32 CondValue = BTL_Bl_KizunaLink_AppCondNum(KizunaLinkId);

				if (BTL_Bl_KizunaLink_AppCond(KizunaLinkId))
				{
					BladeStandAdjustCondElapsed += ml::FrameToTime(1.0f);

					if (BladeStandAdjustCondElapsed < ml::FrameToTime(CondValue))
					{
						bAdjustMove = true;
					}
				}
				else
				{
					if (CondValue < 100 and mm::ThreadRand::Float(100.0f) > CondValue)
					{
						bAdjustMove = true;
					}
				}
			}
			else
			{
				bAdjustMove = true;
			}

			if (bAdjustMove)
			{
				BladeStandAdjustFrameElapsed += GetDeltaFrame(true);

				float TargetToBladeAngle = btl::Utility::CalcAngle(DriverToTargetDir, DriverToBladeDir, false);

				if (TargetToBladeAngle > mm::Math::DegToRad(45.0f))
				{
					if (mm::Vec3::DistanceXZ(Position, BuddyCharacter->Position) >= 0.5f)
					{
						if (SpAttackRecastRate > 0.0f)
						{
							return false;
						}

						if (BladeStandAdjustSkipRemaining > 0.0f)
						{
							return false;
						}

						bool bForceReadjust = false;
						uint32 SpActType = BTL_Bl_KizunaLink_SpActType(KizunaLinkId);

						if (SpActType != 0)
						{
							if (BladeStandAdjustFrameElapsed < BTL_Bl_KizunaLink_SpActf(KizunaLinkId))
							{
								bForceReadjust = true;
							}
							else
							{
								BladeStandAdjustFrameElapsed = 0.0f;

								if (mm::ThreadRand::Float() > (BTL_Bl_KizunaLink_SpActNum(KizunaLinkId) / 100.0f))
								{
									bForceReadjust = true;
								}
								else if (SpActType == 1)
								{
									BladeStandAngle = mm::ThreadRand::Int(50, 180);
									BladeStandSide = mm::ThreadRand::Int(1, 2);
								}
							}
						}

						if (bForceReadjust or mm::Math::IsWithin(mm::Math::RadToDeg(TargetToBladeAngle), BladeStandAngle - 20, BladeStandAngle + 20))
						{
							mm::Vec3 GoalPosition;

							if (not GetBladeMovePos(GoalPosition, BuddyCharacter, nullptr, true))
							{
								return false;
							}

							if (mm::Vec3::DistanceXZ(Position, GoalPosition) < 2.5f)
							{
								BladeStandAdjustSkipRemaining = 2.0f;

								return false;
							}

							mm::Vec3 BuddyTargetPosition;

							if (not btl::Utility::GetObjectPosition(BuddyCharacter->TargetObjHandle, BuddyTargetPosition))
							{
								return false;
							}

							btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveLock);

							if (not Command)
							{
								return false;
							}

							mm::Vec3 BladeToGoalDir = btl::Utility::GetDirectionXZ(Position, GoalPosition);
							mm::Vec3 BladeToTargetDir = btl::Utility::GetDirectionXZ(Position, BuddyTargetPosition);
							float MoveAngle = btl::Utility::CalcAngle(BladeToTargetDir, BladeToGoalDir, true);
							float MoveAngleSin;
							float MoveAngleCos;

							mm::Math::SinCos(MoveAngle, MoveAngleSin, MoveAngleCos);

							TargetObjHandle = BuddyCharacter->TargetObjHandle;

							InitializeMoveLockCommand(*Command, -MoveAngleSin, MoveAngleCos, false, true, false);

							btl::AIMoveGoalParams MoveGoalParams;

							MoveGoalParams.MoveType = btl::AIMoveType_Blade;
							MoveGoalParams.ActionType = btl::ActionType_Idle;
							MoveGoalParams.ObjHandle = BuddyCharacter->ObjHandle;
							MoveGoalParams.Direction = BladeToTargetDir;
							MoveGoalParams.Range = 1.0f;
							MoveGoalParams.Duration = 10.0f;
							MoveGoalParams.bLockTarget = true;

							SetAIMoveGoal(MoveGoalParams);

							return true;
						}
					}
				}
			}
			else
			{
				BladeStandAdjustFrameElapsed = 0.0f;
			}

			BladeStandAdjustSkipRemaining = 0.0f;
			BladeStandSideMemory = 0.0f;

			mm::Vec3 MoveTargetPosition;

			if (not GetBladeMovePos(MoveTargetPosition, BuddyCharacter, &DriverToTargetDir, true))
			{
				return false;
			}

			mm::Vec3 MoveTargetDirection;

			if (not GetTargetPosDirection(MoveTargetDirection, MoveTargetPosition, true, bAIUseNavi))
			{
				return false;
			}

			btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate);

			if (not Command)
			{
				return false;
			}

			InitializeMoveDirRateCommand(*Command, MoveTargetDirection, 1.0f, false);

			btl::AIMoveGoalParams MoveGoalParams;

			MoveGoalParams.MoveType = btl::AIMoveType_Blade;
			MoveGoalParams.ActionType = btl::ActionType_Idle;
			MoveGoalParams.ObjHandle = BuddyCharacter->ObjHandle;
			MoveGoalParams.Direction = MoveTargetDirection;
			MoveGoalParams.Range = 1.0f;
			MoveGoalParams.Duration = 10.0f;

			SetAIMoveGoal(MoveGoalParams);

			return true;
		}
	}

	return false;
}

bool btl::Character::AI_KizunaMax(btl::ActionType InAction)
{
	if (not IsBlade())
	{
		return false;
	}

	if (Flags.Test(btl::CharacterFlag_KizunaMax))
	{
		return false;
	}

	if (not btl::BattleGlobal::IsBattle())
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move))
	{
		return false;
	}

	if (IsAIMove())
	{
		return false;
	}

	if (Parameter->IsDummyBuddy())
	{
		return false;
	}

	if (IsBuff(btl::BuffType_ShackleBlade))
	{
		return false;
	}

	if (not IsKizunaLink())
	{
		return false;
	}

	float KizunaRate = 0.0f;
	uint32 KizunaStage = GetKizunaStage(&KizunaRate);

	if (KizunaStage >= btl::KIZUNA_STAGE_MAX)
	{
		Flags.Set(btl::CharacterFlag_KizunaMax);

		return false;
	}

	if ((KizunaStage != btl::KIZUNA_STAGE_MAX - 1) or KizunaRate < 1.0f)
	{
		return false;
	}

	SetAction(btl::ActionType_KizunaMax);

	return true;
}

bool btl::Character::AI_Support(btl::ActionType InAction)
{
	if (IsForward())
	{
		return false;
	}

	if (IsBuff(btl::BuffType_ShackleBlade)
		or Flags.Test(btl::CharacterFlag_HanaBusterReboot))
	{
		BladeSupportBitmap.Clear();

		return false;
	}

	if (not Flags.Test(btl::CharacterFlag_AwakeningRescueOnce) and IsAwakening())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			if (BuddyCharacter->Flags.Test(btl::CharacterFlag_AwakeningHeal))
			{
				if (StartBladeSupport(btl::ARTS_SUPPORT_SLOT_AWAKENING))
				{
					return true;
				}
			}
		}
	}

	if (btl::GroupData* Group = GetGroup())
	{
		if (Group->IsMapNoSupportArts())
		{
			BladeSupportBitmap.Clear();

			return false;
		}
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move))
	{
		return false;
	}

	if (IsAIMove())
	{
		return false;
	}

	bool bDummyBuddy = Parameter->IsDummyBuddy();

	if (bDummyBuddy)
	{
		BladeSupportBitmap.Clear();

		return false;
	}

	mm::InlineVector<uint32, btl::ARTS_SUPPORT_SLOT_MAX> SlotIndices;
	float KizunaProbability = -1.0f;

	for (uint32 i = 0; i < btl::ARTS_SUPPORT_SLOT_MAX; ++i)
	{
		btl::ArtsSlotData& SupportSlot = GetSupportSlot(i);

		if (not SupportSlot.IsRecastReady())
		{
			continue;
		}

		btl::BuffType BuffType = (btl::BuffType)SupportSlot.GetArtsId();

		if (BuffType == btl::BuffType_DrawAggro)
		{
			if (not IsPlayer() or btl::BattleGlobal::IsAwakening())
			{
				continue;
			}
		}

		if (not BladeSupportBitmap.Test(BuffType - 1))
		{
			continue;
		}

		float Probability = BTL_Buff_BaseProb(BuffType) / 100.0f;

		if (uint32 TrustRank = GetTrustRank())
		{
			Probability *= FLD_IdeaTable_NArtsProbRev(TrustRank) / 100.0f;
		}

		if (KizunaProbability < 0.0f)
		{
			KizunaProbability = BTL_Kizuna_BArtsProbRev(GetKizunaId()) / 100.0f;
		}

		Probability *= KizunaProbability;
		Probability *= 1.0f + SatisfyEnhanceCondition(btl::EnhanceType_SupportArtsProbabilityUp);

		if (Probability >= mm::ThreadRand::Float())
		{
			SlotIndices.Add(i);
		}
	}

	BladeSupportBitmap.Clear();

	if (SlotIndices.IsEmpty())
	{
		return false;
	}

	return StartBladeSupport(SlotIndices.Rand());
}

bool btl::Character::AI_Attack(btl::ActionType InAction, bool bInUpdate)
{
	if (not Parameter->IsAutoAttackArts())
	{
		return false;
	}

	if (not IsForward())
	{
		return false;
	}

	if (not IsPlayer())
	{
		if (not IsDriver())
		{
			return false;
		}

		if (DriverType != GfDriverType_Unique)
		{
			return false;
		}
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (IsAIMove())
	{
		return false;
	}

	if (IsShackle())
	{
		return false;
	}

	if (InAction == btl::ActionType_Idle)
	{
		if (IsPlayer() and not IsControlCharacter())
		{
			if (not btl::BattleGlobal::IsMainTarget())
			{
				return false;
			}

			if (not btl::AIUtility::CheckState(TargetObjHandle, btl::AIState_Battle) and TargetObjHandle != btl::BattleGlobal::GetMainTargetObjHandle())
			{
				return false;
			}
		}

		if (IsInAttackRange(0, nullptr))
		{
			SetAction(btl::ActionType_Attack, true);

			return true;
		}
	}
	else if (InAction == btl::ActionType_Attack)
	{
		if (not bInUpdate)
		{
			return false;
		}

		if (not bAutoAttack)
		{
			return false;
		}

		if (not IsAnimationEnd())
		{
			return false;
		}

		if (AutoAttackIndex == btl::AUTO_ATTACK_MAX - 1)
		{
			return false;
		}

		if (AttackTargetObjHandle != TargetObjHandle)
		{
			return false;
		}

		if (btl::CharacterManager::IsCharacterDead(AttackTargetObjHandle))
		{
			return false;
		}

		if (IsInAttackRange(AutoAttackIndex + 1, nullptr))
		{
			SetAction(btl::ActionType_Attack, true, AutoAttackIndex + 1);

			return true;
		}
	}

	return false;
}

bool btl::Character::AI_Arts(btl::ActionType InAction, uint32 InSlotIndex)
{
	if (IsShackle())
	{
		return false;
	}

	bool bManualControl = IsManualInputCharacter();
	bool bNotifyInput = false;

	if (bManualControl)
	{
		if (InSlotIndex == NO_INDEX)
		{
			if (not btl::UIManager::IsDispHUD())
			{
				return false;
			}

			if (IsInputButton(GfPcInput_BattleArt1))
			{
				InSlotIndex = 0;
			}
			else if (IsInputButton(GfPcInput_BattleArt2))
			{
				InSlotIndex = 1;
			}
			else if (IsInputButton(GfPcInput_BattleArt3))
			{
				InSlotIndex = 2;
			}

			bNotifyInput = true;
		}
	}
	else
	{
		if (not IsForward())
		{
			return false;
		}

		if (IsPlayer() and not IsControlCharacter())
		{
			if (not btl::BattleGlobal::IsMainTarget())
			{
				return false;
			}

			if (not btl::AIUtility::CheckState(TargetObjHandle, btl::AIState_Battle) and TargetObjHandle != btl::BattleGlobal::GetMainTargetObjHandle())
			{
				return false;
			}
		}

		uint32 FirstSlotIndex;
		uint32 LastSlotIndex;

		if (InSlotIndex == NO_INDEX)
		{
			FirstSlotIndex = 0;
			LastSlotIndex = btl::REGULAR_ARTS_SLOT_MAX - 1;
		}
		else
		{
			FirstSlotIndex = InSlotIndex;
			LastSlotIndex = InSlotIndex;
		}

		mm::InlineVector<uint32, btl::REGULAR_ARTS_SLOT_MAX> SlotIndexPool;

		for (uint32 i = FirstSlotIndex; i <= LastSlotIndex; ++i)
		{
			if (not IsEnableArts(i, false, GfObjHandle()))
			{
				SlotIndexPool.Add(i);
			}
		}

		if (SlotIndexPool.IsEmpty())
		{
			return false;
		}

		InSlotIndex = SlotIndexPool.Rand();
	}

	if (InSlotIndex == NO_INDEX)
	{
		return false;
	}

	bool bChainAttack = btl::ChainAttackManager::IsProc(true);
	uint32 ChainType = 0;

	if (CancelComboRemaining > 0.0f)
	{
		switch (InAction)
		{
			case btl::ActionType_Attack:
			{
				if (AutoAttackIndex < btl::AUTO_ATTACK_MAX)
				{
					ChainType = AutoAttackIndex + 1;
				}

				break;
			}
			case btl::ActionType_Arts:
			{
				if (bCancelComboEnable)
				{
					ChainType = 4;
				}

				break;
			}
			case btl::ActionType_BladeChange:
			{
				if (bCancelComboEnable)
				{
					ChainType = 5;
				}

				break;
			}
		}
	}

	bool bSuccess = StartArts(InSlotIndex, bChainAttack, not bManualControl);

	if (bSuccess and ChainType > 0)
	{
		if (ChainType <= 3)
		{
			CancelComboAutoAttackIndex = AutoAttackIndex;
		}

		switch (ChainType)
		{
			case 1:
				SuccessCancelCombo(btl::BladeArtsRecastType_CancelAutoAttack1, true);
				break;
			case 2:
				SuccessCancelCombo(btl::BladeArtsRecastType_CancelAutoAttack2, true);
				break;
			case 3:
				SuccessCancelCombo(btl::BladeArtsRecastType_CancelAutoAttack3, true);
				break;
			default:
				SuccessCancelCombo(btl::BladeArtsRecastType_CancelCombo, false);
				break;
		}

		ActionFlags.Set(btl::ActionFlag_CancelCombo, true);
	}

	if (bNotifyInput)
	{
		btl::UIManager::NotifyInput(btl::UIInputType_Arts, InSlotIndex);
	}

	return bSuccess;
}

bool btl::Character::AI_BladeArts(btl::ActionType InAction, bool bInTest, bool bInUpdate)
{
	if (not IsDriver() and not IsBlade())
	{
		return false;
	}

	bool bManualInput = IsManualInputCharacter();
	uint32 PermitGroupIndex = btl::DataManager::GetPermitGroupIndex();

	if (PermitGroupIndex != NO_INDEX and PermitGroupIndex == GetGroupIndex())
	{
		return false;
	}

	bool bFeedback = false;

	if (bManualInput)
	{
		if (not bInUpdate)
		{
			return false;
		}

		if (not btl::UIManager::IsDispHUD())
		{
			return false;
		}

		if (btl::UIManager::IsRescueUI())
		{
			return false;
		}

		if (not IsInputButton(GfPcInput_BladeArts))
		{
			return false;
		}

		bFeedback = true;
	}
	else
	{
		if (IsPlayer())
		{
			if (not btl::BattleGlobal::IsMainTarget())
			{
				return false;
			}

			if (not btl::AIUtility::CheckState(TargetObjHandle, btl::AIState_Battle) and TargetObjHandle != btl::BattleGlobal::GetMainTargetObjHandle())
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
		}
	}

	auto ScopeExit = mm::ScopeExit([&]()
	{
		if (bFeedback and not bInTest)
		{
			btl::BattleGlobal::PlayErrorSe();
		}
	});

	if (IsForward())
	{
		if (IsPlayer())
		{
			if (not bManualInput
				and (btl::Utility::IsSatisfyCondition(btl::ConditionType_ElementalCombo) or (InAction == btl::ActionType_Arts and not bCancelComboEnable)))
			{
				return false;
			}

			if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
			{
				if (BuddyCharacter->IsHanaBusterReboot())
				{
					btl::TalkManager::NotifyTrigger(BuddyCharacter->GetHandle(), btl::TalkTriggerType_HanaBusterNoArts);

					return false;
				}
			}
		}
		else
		{
			if (bInUpdate)
			{
				return false;
			}
		}
	}

	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandle;

	if (IsDriver())
	{
		DriverObjHandle = ObjHandle;
		BladeObjHandle = GetBuddyObjHandle();
	}
	else
	{
		if (not Parameter->IsDummyBuddy())
		{
			return false;
		}

		DriverObjHandle = GetBuddyObjHandle();
		BladeObjHandle = ObjHandle;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

	if (DriverCharacter->IsBuff(btl::BuffType_ShackleDriver) or DriverCharacter->IsBuff(btl::BuffType_ShackleBlade))
	{
		return false;
	}

	btl::GroupData* Group = GetGroup();

	if (not Group)
	{
		ScopeExit.Disarm();

		return false;
	}

	if (not Group->IsArtsEnable())
	{
		return false;
	}

	uint32 SlotIndex = Group->GetArtsSlotIndex();

	if (SlotIndex == NO_INDEX)
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts)
		and (InAction != btl::ActionType_BladeChange or not bCancelComboEnable))
	{
		return false;
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle);

	if (BladeCharacter->IsActBladeArts(SlotIndex, false) == NO_INDEX)
	{
		return false;
	}

	if (BladeCharacter->CheckInvalidBladeArts())
	{
		return false;
	}

	GfObjHandle ArtsTargetObjHandle = GetForwardCharacter()->GetTargetObjHandle();

	if (not bManualInput and IsPlayer())
	{
		if (btl::Character* ArtsTargetCharacter = btl::CharacterManager::GetCharacter(ArtsTargetObjHandle))
		{
			GfAttribute Attrubute = Parameter->GetAttribute();

			if (ArtsTargetCharacter->GetElementalCombo().GetNextComboId(Attrubute, true, false))
			{
				uint32 ArtsStage = SlotIndex == btl::ARTS_SLOT_BLADE_SP_ATTACK ? 100 : (SlotIndex + 1);

				if (not ArtsTargetCharacter->GetElementalCombo().IsEnableCombo(Attrubute, ArtsStage, true, false))
				{
					return false;
				}
			}
		}
	}

	if (not IsEnableArtsHeight(false))
	{
		ScopeExit.Disarm();

		return false;
	}

	if (not bInTest)
	{
		if (SlotIndex == btl::ARTS_SLOT_BLADE_SP_ATTACK)
		{
			const btl::ArtsData& ArtsData = GetArtsSlotData(btl::ARTS_SLOT_BLADE_SP_ATTACK);

			if (not btl::SpAttackManager::Register(DriverObjHandle, BladeObjHandle, ArtsTargetObjHandle, ArtsData.IsSpAttackActMirror()))
			{
				return false;
			}
		}
		else
		{
			if (IsBlade())
			{
				DriverObjHandle = Group->GetObjHandle();
			}

			if (not btl::BladeArtsManager::Register(DriverObjHandle, BladeObjHandle, ArtsTargetObjHandle, NO_INDEX, false, false))
			{
				return false;
			}
		}

		if (CancelComboRemaining > 0.0f)
		{
			SuccessCancelCombo(btl::BladeArtsRecastType_CancelBladeArts, false);
		}

		if (bFeedback)
		{
			btl::UIManager::NotifyInput(btl::UIInputType_SpAttack);
		}
	}

	ScopeExit.Disarm();

	return true;
}

bool btl::Character::AI_BladeChange(btl::ActionType InAction, uint32 InSlotIndex)
{
	if (not IsDriver())
	{
		return false;
	}

	if (not IsPlayer())
	{
		return false;
	}

	if (not IsLanding())
	{
		return false;
	}

	if (btl::BattleGlobal::IsNoAIBladeChange() and not IsControlCharacter())
	{
		return false;
	}

	GfDataObjAcc DataAcc(ObjHandle);
	uint32 CurBladeSlot = DataAcc.GetCurrentBladeSlot();

	if (Parameter->IsDummyBuddy())
	{
		return false;
	}

	if (IsBuff(btl::BuffType_ShackleDriver))
	{
		return false;
	}

	if (IsBuff(btl::BuffType_ShackleBlade))
	{
		return false;
	}

	btl::Character* BladeCharacter = GetBuddyCharacter();

	if (not BladeCharacter)
	{
		return false;
	}

	if (not BladeCharacter->IsBattle())
	{
		return false;
	}

	btl::BladeChangeType BladeChangeType = btl::BladeChangeType_Normal;

	if (ObjId == GfDriverId_Rex)
	{
		if (CurBladeSlot == GF_DRIVER_BLADE_SLOT_PNEUMA)
		{
			if (not IsControlCharacter())
			{
				return false;
			}

			if (GetGroup()->IsArtsPermit())
			{
				BladeChangeAIPneumaElementChangeElapsed = 0.0f;

				return false;
			}

			int32 ElementalComboChangeDirection = 0;

			if (btl::BattleGlobal::IsPlayerAutoOperate())
			{
				if (BladeChangeAIPneumaElementChangeElapsed >= 1.5f)
				{
					ElementalComboChangeDirection = 1;

					BladeChangeAIPneumaElementChangeElapsed -= 1.5f;
				}
			}
			else
			{
				if (IsInputButton(GfPcInput_BattleBladeChange1))
				{
					ElementalComboChangeDirection = -1;
				}
				else if (IsInputButton(GfPcInput_BattleBladeChange3))
				{
					ElementalComboChangeDirection = 1;
				}

				BladeChangeAIPneumaElementChangeElapsed = 0.0f;
			}

			uint32 SelectElementalComboId = 0;

			if (btl::Character* TargetCharacter = GetTargetCharacter())
			{
				uint32 ElementalComboId = TargetCharacter->GetElementalCombo().GetComboId(true);

				SelectElementalComboId = TargetCharacter->GetElementalCombo().GetNextComboId(Parameter->GetAttribute(), true, true);

				if (ElementalComboChangeDirection != 0 and SelectElementalComboId)
				{
					GfAttribute SelectAttribute = GfAttribute_None;

					for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
					{
						if (SelectElementalComboId == btl::BattleGlobal::GetElementalComboNext(ElementalComboId, (GfAttribute)i))
						{
							SelectAttribute = (GfAttribute)i;

							break;
						}
					}

					if (SelectAttribute != GfAttribute_None)
					{
						GfAttribute IterAttribute = SelectAttribute;

						while (true)
						{
							IterAttribute = mm::Math::Wrap(IterAttribute + ElementalComboChangeDirection, GfAttribute_Fire, GfAttribute_Dark);

							if (IterAttribute == SelectAttribute)
							{
								break;
							}

							if (uint32 IterElementalComboId = btl::BattleGlobal::GetElementalComboNext(ElementalComboId, IterAttribute))
							{
								SelectElementalComboId = IterElementalComboId;

								break;
							}
						}
					}
				}
			}

			btl::UIManager::SetPneumaSelectElementalComboId(SelectElementalComboId);

			return false;
		}
		else
		{
			BladeChangeAIPneumaElementChangeElapsed = 0.0f;
		}
	}

	bool bMindEye = false;

	if (ObjId == GfDriverId_Sieg and Parameter->IsMindEye())
	{
		bMindEye = true;
	}
	else if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts))
	{
		if (InAction != btl::ActionType_Down or BladeTimerMode != btl::BladeTimerMode_ForceHikariEnter)
		{
			return false;
		}
	}

	uint32 NewBladeSlot = NO_INDEX;
	bool bUseCooldown = true;

	if (IsControlCharacter() and btl::BattleGlobal::IsBattle() and not btl::BattleGlobal::IsAwakeningOrder(true))
	{
		bool bAnyParty = btl::BattleGlobal::IsPlayerAutoOperate() or ObjId != GfDriverId_Rex;

		if (btl::Utility::IsEnableAwakening(bAnyParty ? btl::CharacterHandle() : Handle))
		{
			btl::UIManager::EnableAwakeningInput();

			bool bAwakeningOrder = false;

			if (btl::BattleGlobal::IsPlayerAutoOperate())
			{
				uint32 LowHpCount = 0;

				btl::CharacterManager::ForEachCharacter(
					ObjHandle,
					btl::CharacterListMode_Player,
					btl::CharacterListSkipFlag_NotBattle,
					[&](btl::Character* IterCharacter)
				{
					if (IterCharacter->IsDead())
					{
						bAwakeningOrder = true;

						return true;
					}

					if (IterCharacter->Parameter->GetHpRate() <= 0.3f)
					{
						if (LowHpCount > 0)
						{
							bAwakeningOrder = true;

							return true;
						}

						LowHpCount++;
					}

					return false;
				});
			}
			else if (btl::UIManager::IsDispHUD() and IsInputButton(GfPcInput_BattleKakusei))
			{
				btl::UIManager::NotifyInput(btl::UIInputType_Awakening);

				bAwakeningOrder = true;
			}

			if (bAwakeningOrder)
			{
				if (bAnyParty)
				{
					btl::BattleGlobal::OrderAwakening(1.3f);

					if (ObjId != GfDriverId_Rex)
					{
						NotifyTalkTrigger(btl::TalkTriggerType_Rally, 1);
					}

					return true;
				}

				NewBladeSlot = GF_DRIVER_BLADE_SLOT_PNEUMA;
				BladeChangeType = btl::BladeChangeType_Grail;
				bUseCooldown = false;
			}
		}
	}

	if (bMindEye)
	{
		return false;
	}

	bool bManualControl = IsManualInputCharacter();
	bool bFeedback = false;
	bool bForceHikari = false;
	float NewAIDelay = 0.0f;

	auto ScopeExit = mm::ScopeExit([&]()
	{
		if (bFeedback)
		{
			btl::BattleGlobal::PlayErrorSe();
		}
	});

	if (bManualControl)
	{
		if (NewBladeSlot == NO_INDEX)
		{
			if (IsInputButton(GfPcInput_BattleBladeChange1))
			{
				NewBladeSlot = btl::Utility::GetBladeSlot(GetGroupIndex(), 0);
				bFeedback = true;
			}
			else if (IsInputButton(GfPcInput_BattleBladeChange2))
			{
				NewBladeSlot = btl::Utility::GetBladeSlot(GetGroupIndex(), 1);
				bFeedback = true;
			}
			else if (IsInputButton(GfPcInput_BattleBladeChange3))
			{
				NewBladeSlot = btl::Utility::GetBladeSlot(GetGroupIndex(), 2);
				bFeedback = true;
			}
		}

		if (ObjId == GfDriverId_Rex)
		{
			if (NewBladeSlot == btl::BattleGlobal::GetHomuraSlot())
			{
				if (CurBladeSlot == NewBladeSlot)
				{
					if (btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHikariToHomura) or not btl::Utility::IsSatisfyCondition(btl::ConditionType_Hikari))
					{
						return false;
					}

					NewBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
				}
				else if (CurBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
				{
					if (btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHomuraToHikari))
					{
						return false;
					}
				}
				else if (btl::BattleGlobal::IsHikari())
				{
					NewBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
				}
			}
		}
	}
	else
	{
		if (IsAIMove())
		{
			return false;
		}

		if (ObjId == GfDriverId_Rex and btl::BattleGlobal::IsAwakeningOrder(false))
		{
			if (mm::OneOf(CurBladeSlot, GF_DRIVER_BLADE_SLOT_HIKARI, btl::BattleGlobal::GetHomuraSlot()))
			{
				NewBladeSlot = GF_DRIVER_BLADE_SLOT_PNEUMA;
				BladeChangeType = btl::BladeChangeType_Grail;
				bUseCooldown = false;
			}
			else
			{
				NewBladeSlot = btl::BattleGlobal::GetHomuraSlot();
			}
		}

		if (NewBladeSlot == NO_INDEX)
		{
			if (ObjId == GfDriverId_Sieg and btl::BattleGlobal::IsMindEyeOrder(false))
			{
				uint32 SaikaSlot = NO_INDEX;

				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
				{
					if (DataAcc.GetBladeId(i) == GfBladeId_Saika)
					{
						SaikaSlot = i;

						break;
					}
				}

				if (CurBladeSlot != SaikaSlot)
				{
					NewBladeSlot = SaikaSlot;
				}
			}
		}

		if (NewBladeSlot == NO_INDEX)
		{
			if (GetGroupIndex() == btl::BattleGlobal::GetElmaGroupIndex() and btl::BattleGlobal::IsOCGOrder(false))
			{
				uint32 ElmaSlot = NO_INDEX;

				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
				{
					if (DataAcc.GetBladeId(i) == GfBladeId_Elma)
					{
						ElmaSlot = i;

						break;
					}
				}

				if (CurBladeSlot != ElmaSlot)
				{
					NewBladeSlot = ElmaSlot;
				}
			}
		}

		if (NewBladeSlot == NO_INDEX)
		{
			if (InSlotIndex != NO_INDEX)
			{
				NewBladeSlot = InSlotIndex;
			}
		}

		if (NewBladeSlot == NO_INDEX)
		{
			if (ActionFlags.Test(btl::ActionFlag_HealArts))
			{
				return false;
			}

			if (CheckBladeChangeHealMode())
			{
				bool bCurPotionArts = false;
				bool bCurHealArts = false;

				GetArtsPalette().GetHealArtsInfo(1.0f, bCurHealArts, bCurPotionArts);

				if (bCurHealArts)
				{
					return false;
				}

				btl::GroupData* Group = GetGroup();
				mm::InlineVector<uint32, GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> SlotIndices;

				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
				{
					if (mm::OneOf(i, CurBladeSlot, GF_DRIVER_BLADE_SLOT_PNEUMA))
					{
						continue;
					}

					btl::GroupBladeData& GroupBlade = Group->GetBlade(i);

					if (not GroupBlade.IsActive())
					{
						continue;
					}

					if (ObjId == GfDriverId_Rex)
					{
						if (i == btl::BattleGlobal::GetHomuraSlot())
						{
							if (CurBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI
								or btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHomuraToHikari))
							{
								continue;
							}
						}
						else if (i == GF_DRIVER_BLADE_SLOT_HIKARI)
						{
							if (CurBladeSlot == btl::BattleGlobal::GetHomuraSlot()
								or btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHikariToHomura)
								or not btl::Utility::IsSatisfyCondition(btl::ConditionType_Hikari))
							{
								continue;
							}
						}
					}

					if (not GroupBlade.IsCoolTimeEnd()
						or GroupBlade.GetKizunaGauge().GetKizunaStage(nullptr) == 0)
					{
						continue;
					}

					bool bSlotHealArts;
					bool bSlotPotionArts;

					GetArtsPalette(i).GetHealArtsInfo(0.0f, bSlotHealArts, bSlotPotionArts);

					if (bSlotHealArts or (bSlotPotionArts and not bCurHealArts and not bCurPotionArts))
					{
						if (bSlotHealArts and not bCurHealArts)
						{
							SlotIndices.Clear();
						}

						SlotIndices.Add(i);

						bCurHealArts |= bSlotHealArts;
					}
				}

				if (not SlotIndices.IsEmpty())
				{
					NewBladeSlot = SlotIndices.Rand();
				}
			}

			if (NewBladeSlot == NO_INDEX)
			{
				if (BladeChangeAIDelayRemaining <= 0.0f and not ActionFlags.Test(btl::ActionFlag_GuardArts))
				{
					btl::GroupData* Group = GetGroup();
					GfAttribute SlotAttributes[GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO];
					btl::FightComboTypeBitmap SlotFightComboBitmaps[GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO];
					btl::FightComboType CurArtsFightComboType = btl::FightComboType_None;

					for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
					{
						btl::GroupBladeData& GroupBlade = Group->GetBlade(i);

						if (GroupBlade.IsActive())
						{
							SlotAttributes[i] = GfDataBlade::GetAttribute(DataAcc.GetBladeId(i));
							SlotFightComboBitmaps[i] = GetArtsPalette(i).GetFightComboBitmap(i == CurBladeSlot ? 0.7f : 0.0f);

							if (InAction == btl::ActionType_Arts and not bCancelComboEnable and CurBladeSlot == i)
							{
								const btl::ArtsData& ArtsData = GetArtsSlotData(ActionParamInt);

								btl::FightComboType ArtsFightComboType = ArtsData.GetFightCombo();

								if (ArtsFightComboType != btl::FightComboType_None)
								{
									SlotFightComboBitmaps[i].Set(ArtsFightComboType);
									CurArtsFightComboType = ArtsFightComboType;
								}
							}
						}
						else
						{
							SlotAttributes[i] = GfAttribute_None;
						}
					}

					if (ObjId == GfDriverId_Rex)
					{
						if (CurBladeSlot == btl::BattleGlobal::GetHomuraSlot())
						{
							SlotFightComboBitmaps[GF_DRIVER_BLADE_SLOT_HIKARI] = SlotFightComboBitmaps[CurBladeSlot];
						}
						else if (CurBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
						{
							SlotFightComboBitmaps[btl::BattleGlobal::GetHomuraSlot()] = SlotFightComboBitmaps[CurBladeSlot];
						}
					}

					for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
					{
						uint32 BladeId = Group->GetBlade(i).IsActive() ? Group->GetBlade(i).GetBladeId() : 0;

						if (GfMomoManager::GetCurrentBladeId(BladeId) != BladeId)
						{
							SlotFightComboBitmaps[i] = SlotFightComboBitmaps[GfMomoManager::GetCurrentBladeSlot(BladeId, i)];
						}
					}

					mm::InlineBitmap<GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> FightComboSlotBitmap;
					btl::FightComboType FightComboType = btl::FightComboType_None;
					uint32 ElementalComboId = 0;
					btl::ReactionTypeBitmap InvalidReactionBitmap;
					GfAttributeBitmap ResistantAttributeBitmap;

					if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(TargetObjHandle))
					{
						FightComboType = TargetCharacter->GetFightComboType();
						ElementalComboId = TargetCharacter->Parameter->GetElementalComboId();
						InvalidReactionBitmap = TargetCharacter->Parameter->GetInvalidReactionBitmap();
						ResistantAttributeBitmap = TargetCharacter->Parameter->GetResistantAttributeBitmap();
					}

					if (FightComboType < btl::FightComboType_Smash)
					{
						btl::FightComboType NextFightComboType = FightComboType + 1;

						if (CurArtsFightComboType == NextFightComboType)
						{
							BladeChangeAIDelayRemaining = 0.4f;

							NewAIDelay = 3.0f;
						}
						else
						{
							btl::ReactionType NextFightComboReactionType = btl::ReactionType_None;

							switch (NextFightComboType)
							{
								case btl::FightComboType_Break:
									NextFightComboReactionType = btl::ReactionType_Break;
									break;
								case btl::FightComboType_Down:
									NextFightComboReactionType = btl::ReactionType_Down;
									break;
								case btl::FightComboType_Rising:
									NextFightComboReactionType = btl::ReactionType_Rising;
									break;
								case btl::FightComboType_Smash:
									NextFightComboReactionType = btl::ReactionType_Smash;
									break;
							}

							if (not InvalidReactionBitmap.Test(NextFightComboReactionType))
							{
								for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
								{
									if (SlotFightComboBitmaps[i].Test(NextFightComboType))
									{
										FightComboSlotBitmap.Set(i);
									}
								}
							}
						}
					}

					if (BladeChangeAIDelayRemaining <= 0.0f)
					{
						GfAttribute ElementalComboFinishSwapAttribute = GfAttribute_None;

						if (btl::BattleGlobal::GetElementalComboStage(ElementalComboId) != btl::ELEM_COMBO_STAGE_MAX - 1)
						{
							BladeChangeAIElementalComboFinishSwapRemaining = btl::BalanceAccess::GetBladeChangeAIElementalComboFinishSwapInterval();
						}
						else if (BladeChangeAIElementalComboFinishSwapRemaining <= 0.0f)
						{
							if (btl::BattleGlobal::GetElementalComboNext(ElementalComboId, SlotAttributes[CurBladeSlot]))
							{
								for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
								{
									GfAttribute IterAttribute = (GfAttribute)i;

									if (IterAttribute != SlotAttributes[CurBladeSlot]
										and btl::BattleGlobal::GetElementalComboNext(ElementalComboId, IterAttribute))
									{
										ElementalComboFinishSwapAttribute = IterAttribute;

										break;
									}
								}
							}
						}

						mm::InlineBitmap<GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> ElementalComboSlotBitmap;
						mm::InlineBitmap<GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> ElementalComboContinueSlotBitmap;
						mm::InlineBitmap<GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> ElementalComboFinishSlotBitmap;
						mm::InlineBitmap<GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> ElementalComboDirectFinishSlotBitmap;

						for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
						{
							if (SlotAttributes[i] != GfAttribute_None)
							{
								if (uint32 NextElementalComboId = btl::BattleGlobal::GetElementalComboNext(ElementalComboId, SlotAttributes[i]))
								{
									if (ResistantAttributeBitmap)
									{
										GfAttributeBitmap FinishAttributeBitmap = btl::BattleGlobal::GetElementalComboRouteFinishAttributes(NextElementalComboId, GfAttributeBitmap::All());

										for (uint32 j = 1; j < GfAttribute_COUNT; ++j)
										{
											if (not ResistantAttributeBitmap.Test((GfAttribute)j) and FinishAttributeBitmap.Test((GfAttribute)j))
											{
												ElementalComboFinishSlotBitmap.Set(i);
												ElementalComboDirectFinishSlotBitmap.Set(i);
											}
										}
									}

									ElementalComboSlotBitmap.Set(i);

									if (btl::BattleGlobal::GetElementalComboStage(ElementalComboId) > 0)
									{
										ElementalComboContinueSlotBitmap.Set(i);
									}
								}
							}
						}

						for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
						{
							if (not ElementalComboSlotBitmap.Test(i) and SlotAttributes[i] != GfAttribute_None)
							{
								for (uint32 j = 1; j < GfAttribute_COUNT; ++j)
								{
									if (uint32 NextElementalComboId = btl::BattleGlobal::GetElementalComboNext(ElementalComboId, (GfAttribute)j))
									{
										if (uint32 NextNextElementalComboId = btl::BattleGlobal::GetElementalComboNext(NextElementalComboId, SlotAttributes[i]))
										{
											if (ResistantAttributeBitmap)
											{
												GfAttributeBitmap FinishAttributeBitmap = btl::BattleGlobal::GetElementalComboRouteFinishAttributes(NextNextElementalComboId, GfAttributeBitmap::All());

												for (uint32 k = 1; k < GfAttribute_COUNT; ++k)
												{
													if (not ResistantAttributeBitmap.Test((GfAttribute)k) and FinishAttributeBitmap.Test((GfAttribute)k))
													{
														ElementalComboFinishSlotBitmap.Set(i);
													}
												}
											}

											ElementalComboSlotBitmap.Set(i);
										}
									}
								}
							}
						}

						mm::InlineVector<uint32, GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> ElementalComboFinishSwapSlots;
						mm::InlineVector<uint32, GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO> ReadySlots;
						uint32 BladeChangePriority = 0;
						uint32 BladeChangePersonality = Parameter->GetBladeChangePersonality();
						bool bHikariPriority = ObjId == GfDriverId_Rex and btl::BattleGlobal::IsAlwaysHikari();

						for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
						{
							if (i == GF_DRIVER_BLADE_SLOT_PNEUMA)
							{
								continue;
							}

							uint32 BladeId = DataAcc.GetBladeId(i);

							if (not BladeId)
							{
								continue;
							}

							bool bSameSlot = GfMomoManager::IsMomo(BladeId);

							if (ObjId == GfDriverId_Rex)
							{
								if (bHikariPriority and (CurBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI or BladeId == GfBladeId_Hikari))
								{
									NewBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
									BladeChangePriority = 10;

									break;
								}

								if (i == btl::BattleGlobal::GetHomuraSlot())
								{
									if (CurBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
									{
										if (btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHomuraToHikari))
										{
											continue;
										}

										bSameSlot = true;
									}
								}
								else if (i == GF_DRIVER_BLADE_SLOT_HIKARI)
								{
									if (not btl::Utility::IsSatisfyCondition(btl::ConditionType_Hikari))
									{
										continue;
									}

									if (btl::Utility::IsSatisfyCondition(btl::ConditionType_NoHikariToHomura))
									{
										continue;
									}

									if (CurBladeSlot == btl::BattleGlobal::GetHomuraSlot())
									{
										bSameSlot = true;
									}
								}
							}

							if (i == CurBladeSlot)
							{
								bSameSlot = true;
							}

							btl::GroupBladeData& GroupBlade = Group->GetBlade(i);

							if (GroupBlade.GetKizunaGauge().GetKizunaStage(nullptr) == 0)
							{
								continue;
							}

							if (not bSameSlot and not GroupBlade.IsCoolTimeEnd())
							{
								continue;
							}

							if (bHikariPriority)
							{
								if (i == GF_DRIVER_BLADE_SLOT_HIKARI
									or BladeId == GfBladeId_Hikari
									or (CurBladeSlot != GF_DRIVER_BLADE_SLOT_HIKARI and i == btl::BattleGlobal::GetHomuraSlot()))
								{
									NewBladeSlot = i;
									BladeChangePriority = 10;

									break;
								}
							}

							if (ElementalComboFinishSwapAttribute != GfAttribute_None and SlotAttributes[i] == ElementalComboFinishSwapAttribute)
							{
								ElementalComboFinishSwapSlots.Add(i);
							}

							if (not bSameSlot)
							{
								ReadySlots.Add(i);
							}

							if (ElementalComboDirectFinishSlotBitmap.Test(i) and FightComboSlotBitmap.Test(i))
							{
								NewBladeSlot = i;
								BladeChangePriority = 9;

								if (not bHikariPriority and i == CurBladeSlot)
								{
									break;
								}

								continue;
							}

							mm::InlineVector<bool, 10> PriorityConditions;
							mm::InlineVector<uint8, 10> Priorities;

							if (BladeChangePersonality)
							{
								Priorities.Add(8);
								PriorityConditions.Add(ElementalComboDirectFinishSlotBitmap.Test(i));

								Priorities.Add(7);
								PriorityConditions.Add(ElementalComboContinueSlotBitmap.Test(i) and FightComboSlotBitmap.Test(i));

								Priorities.Add(6);
								PriorityConditions.Add(ElementalComboContinueSlotBitmap.Test(i));

								Priorities.Add(5);
								PriorityConditions.Add(ElementalComboFinishSlotBitmap.Test(i));

								Priorities.Add(4);
								PriorityConditions.Add(ElementalComboSlotBitmap.Test(i));

								Priorities.Add(2);
								PriorityConditions.Add(FightComboSlotBitmap.Test(i));
							}
							else
							{
								Priorities.Add(8);
								PriorityConditions.Add(ElementalComboContinueSlotBitmap.Test(i) and FightComboSlotBitmap.Test(i));

								Priorities.Add(7);
								PriorityConditions.Add(FightComboSlotBitmap.Test(i));

								Priorities.Add(6);
								PriorityConditions.Add(ElementalComboDirectFinishSlotBitmap.Test(i));

								Priorities.Add(4);
								PriorityConditions.Add(ElementalComboContinueSlotBitmap.Test(i));

								Priorities.Add(2);
								PriorityConditions.Add(ElementalComboFinishSlotBitmap.Test(i));

								Priorities.Add(1);
								PriorityConditions.Add(ElementalComboSlotBitmap.Test(i));
							}

							for (uint32 j = 0; j < Priorities.GetSize(); ++j)
							{
								uint32 IterPriority = Priorities[j];

								if (BladeChangePriority <= IterPriority and PriorityConditions[j])
								{
									if (BladeChangePriority < IterPriority or i == CurBladeSlot)
									{
										NewBladeSlot = i;
										BladeChangePriority = IterPriority;

										break;
									}
								}
							}
						}

						if (NewBladeSlot == CurBladeSlot and not ElementalComboFinishSwapSlots.IsEmpty())
						{
							NewBladeSlot = ElementalComboFinishSwapSlots.Rand();
							NewAIDelay = btl::BalanceAccess::GetBladeChangeAIElementalComboFinishSwapCooldown();
						}
						else
						{
							NewAIDelay = 3.0f;

							uint32 NotReadyPriorityThreshold = BladeChangePersonality ? 3 : 5;
							uint32 RandomPriorityThreshold = BladeChangePersonality ? 1 : 3;

							if (BladeChangePriority < NotReadyPriorityThreshold and not ReadySlots.IsEmpty())
							{
								bool bArtsReady = false;

								if (GetKizunaStage() > 0)
								{
									for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
									{
										const btl::ArtsSlotData& ArtsSlot = GetArtsSlot(i);

										if (ArtsSlot.IsValid() and ArtsSlot.IsRecastReady())
										{
											bArtsReady = true;

											break;
										}
									}
								}

								if (not bArtsReady)
								{
									NewBladeSlot = ReadySlots.Rand();
								}
								else if (BladeChangePriority < RandomPriorityThreshold and (NewBladeSlot == NO_INDEX or NewBladeSlot == CurBladeSlot))
								{
									float BuddyBladeElapsed = Group->GetBuddyBladeElapsed();

									if (BuddyBladeElapsed > 15.0f and mm::ThreadRand::Float() <= ((BuddyBladeElapsed - 15.0f) / 100.0f))
									{
										NewBladeSlot = ReadySlots.Rand();
									}
								}
							}
						}
					}
				}
			}

			if (NewBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				if (not mm::OneOf(CurBladeSlot, btl::BattleGlobal::GetHomuraSlot(), GF_DRIVER_BLADE_SLOT_HIKARI))
				{
					NewBladeSlot = btl::BattleGlobal::GetHomuraSlot();
				}
			}
		}
	}

	if (NewBladeSlot == NO_INDEX
		and ObjId == GfDriverId_Rex
		and BladeTimerMode == btl::BladeTimerMode_ForceHikariEnter
		and CurBladeSlot == btl::BattleGlobal::GetHomuraSlot())
	{
		NewBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
		bForceHikari = true;
	}

	if (NewBladeSlot == NO_INDEX)
	{
		bFeedback = false;

		if (not bManualControl and BladeChangeAIDelayRemaining <= 0.0f)
		{
			BladeChangeAIDelayRemaining = mm::ThreadRand::Float(0.17f, 0.34f);
		}

		return false;
	}

	if (ObjId == GfDriverId_Rex)
	{
		if (CurBladeSlot == btl::BattleGlobal::GetHomuraSlot())
		{
			if (NewBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				BladeChangeType = btl::BladeChangeType_Grail;
				bUseCooldown = false;
			}
		}
		else if (CurBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
		{
			if (NewBladeSlot == btl::BattleGlobal::GetHomuraSlot())
			{
				if (BladeTimerMode == btl::BladeTimerMode_ForceHikariStay)
				{
					if (bManualControl)
					{
						if (btl::Character* BuddyCharacter = GetBuddyCharacter())
						{
							BuddyCharacter->NotifyTalkTrigger(btl::TalkTriggerType_HikariRefuseChange);
						}
					}

					return false;
				}

				BladeChangeType = btl::BladeChangeType_Grail;
				bUseCooldown = false;
			}
		}
		else if (NewBladeSlot == btl::BattleGlobal::GetHomuraSlot() and btl::BattleGlobal::IsHikari())
		{
			NewBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
		}
	}

	GfObjHandle MomoObjHandle;

	if (bManualControl or CurBladeSlot != NewBladeSlot)
	{
		uint32 CurBladeId = DataAcc.GetBladeId(CurBladeSlot);
		uint32 NewBladeId = DataAcc.GetBladeId(NewBladeSlot);

		if (GfMomoManager::IsMomo(NewBladeId))
		{
			bool bMomoChange = GfMomoManager::IsMomo(CurBladeId);

			if (not bMomoChange)
			{
				NewBladeId = GfMomoManager::GetCurrentBladeId(NewBladeId);
			}
			else if (bManualControl)
			{
				NewBladeId = GfMomoManager::GetOtherBladeId(CurBladeId);
			}

			const GfMomoModeInfo* ModeInfo = GfMomoManager::GetModeInfo(NewBladeId);

			if (ModeInfo->ObjHandle)
			{
				MomoObjHandle = ModeInfo->ObjHandle;
				NewBladeSlot = ModeInfo->BladeSlot;

				if (not bManualControl)
				{
					BladeChangeType = btl::BladeChangeType_Momo;
				}

				if (bMomoChange)
				{
					bUseCooldown = false;
				}
			}
		}
	}

	if (CurBladeSlot == NewBladeSlot)
	{
		return false;
	}

	uint32 PartyIndex = btl::Utility::GetPartyIndex(ObjHandle);

	if (not GfGameParty::GetBladeId(PartyIndex, NewBladeSlot))
	{
		return false;
	}

	if (bUseCooldown)
	{
		if (not btl::DataManager::GetGroup(PartyIndex).GetBlade(NewBladeSlot).IsCoolTimeEnd())
		{
			return false;
		}
	}

	if (bForceHikari)
	{
		BladeChangeType = btl::BladeChangeType_ForceHikari;
	}
	else if (ObjId == GfDriverId_Tora)
	{
		BladeChangeType = btl::BladeChangeType_Tora;
	}

	if (not btl::BladeChangeManager::StartBladeChange(ObjHandle, GetBuddyObjHandle(), NewBladeSlot, BladeChangeType, bUseCooldown, MomoObjHandle))
	{
		return false;
	}

	if (CancelComboRemaining > 0.0)
	{
		SuccessCancelCombo(btl::BladeArtsRecastType_CancelBladeChange, false);
	}

	if (not bForceHikari)
	{
		SetAction(btl::ActionType_BladeChange);
	}

	BladeChangeAIDelayRemaining = NewAIDelay;
	BladeChangeAIElementalComboFinishSwapRemaining = btl::BalanceAccess::GetBladeChangeAIElementalComboFinishSwapInterval();

	if (bFeedback)
	{
		btl::UIManager::NotifyInput(btl::UIInputType_BladeChange, NewBladeSlot);
	}

	ScopeExit.Disarm();

	return true;
}

bool btl::Character::AI_Rescue(btl::ActionType InAction, btl::CharacterHandle InCharacterHandle)
{
	if (btl::BattleGlobal::IsGameOver())
	{
		return false;
	}

	if (not IsPlayer())
	{
		return false;
	}

	if (not IsForward())
	{
		return false;
	}

	if (IsShackle())
	{
		return false;
	}

	if (AIMoveData.Mode == btl::AIMoveMode_Goal)
	{
		if (not mm::OneOf(AIMoveData.ActionType, btl::ActionType_Idle, btl::ActionType_GetItem))
		{
			return false;
		}
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts))
	{
		return false;
	}

	bool bManualControl = IsManualInputCharacter();

	if (InAction == btl::ActionType_Arts)
	{
		if (bManualControl)
		{
			return false;
		}

		if (not ActionFlags.Test(btl::ActionFlag_GuardArts))
		{
			return false;
		}
	}

	if (btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_SEGMENT_MAX)
	{
		return false;
	}

	bool bRescueExec = false;
	bool bRescueLeaderOnly = false;

	if (bManualControl)
	{
		bRescueExec = IsInputButton(GfPcInput_Rescue);
	}
	else
	{
		if (btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
			[&](btl::Character* IterCharacter)
		{
			return IterCharacter->IsAction(btl::ActionType_Rescue, true);
		}))
		{
			return false;
		}

		bRescueExec = true;

		if (not IsControlCharacter() and not InCharacterHandle)
		{
			bRescueLeaderOnly = true;
		}
	}

	float RescueDistance = FLT_MAX;
	uint32 RescueGroupIndex = NO_INDEX;
	GfObjHandle RescueObjHandle;
	btl::Character* RescueCharacter = nullptr;

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		if (i == GetGroupIndex())
		{
			continue;
		}

		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

		if (not DriverObjHandle)
		{
			continue;
		}

		btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

		if (not DriverCharacter
			or not DriverCharacter->IsDead()
			or not DriverCharacter->IsEnableRescueTarget())
		{
			continue;
		}

		if (InCharacterHandle)
		{
			if (InCharacterHandle != DriverCharacter->GetHandle())
			{
				continue;
			}
		}

		if (bRescueLeaderOnly)
		{
			if (not DriverCharacter->IsControlCharacter())
			{
				continue;
			}
		}

		if (not bManualControl)
		{
			if (btl::TalkManager::IsTalk(DriverCharacter->GetHandle()))
			{
				continue;
			}

			if (btl::Character* BuddyCharacter = DriverCharacter->GetBuddyCharacterNoDummy())
			{
				if (btl::TalkManager::IsTalk(BuddyCharacter->GetHandle()) and btl::BattleGlobal::GetRescueGameOverRate() < 0.2f)
				{
					continue;
				}
			}
		}

		float Distance = mm::Vec3::Distance(Position, DriverCharacter->Position);

		if (Distance <= RescueDistance and (not bManualControl or Distance <= btl::RESCUE_RANGE))
		{
			if (mm::Math::Abs(Position.Y - DriverCharacter->Position.Y) <= btl::BalanceAccess::GetRescueMaxHeightDifference())
			{
				RescueGroupIndex = i;
				RescueDistance = Distance;
				RescueObjHandle = DriverObjHandle;
				RescueCharacter = DriverCharacter;
			}
		}
	}

	if (RescueGroupIndex == NO_INDEX)
	{
		return false;
	}

	if (bRescueExec and bRescueLeaderOnly)
	{
		btl::Character* BestCharacter = nullptr;
		float BestHealFactor = 0.0f;
		float BestDistanceSqr = FLT_MAX;

		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
			[&](btl::Character* IterCharacter)
		{
			if (IterCharacter != RescueCharacter)
			{
				float HealFactor = IterCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ReviveTargetHealUp);
				float DistanceSqr = mm::Vec3::DistanceSqrXZ(IterCharacter->GetPosition(), RescueCharacter->GetPosition());

				if (HealFactor > BestHealFactor or (HealFactor == BestHealFactor and DistanceSqr < BestDistanceSqr))
				{
					BestCharacter = IterCharacter;
					BestHealFactor = HealFactor;
					BestDistanceSqr = DistanceSqr;
				}
			}

			return false;
		});

		if (BestCharacter != this)
		{
			bRescueExec = false;
		}
	}

	if (not bRescueExec)
	{
		if (bManualControl and RescueDistance <= btl::RESCUE_RANGE)
		{
			btl::UIManager::RegisterRescue(RescueObjHandle);
		}

		return false;
	}

	if (RescueDistance <= btl::RESCUE_RANGE)
	{
		SetAction(btl::ActionType_Rescue, true, RescueGroupIndex);

		return true;
	}

	if (bManualControl)
	{
		return false;
	}

	mm::Vec3 RescueDirection;

	if (GetTargetDirection(RescueDirection, true, true, RescueObjHandle))
	{
		if (btl::ActionCommand* Command = GetUniqueActionCommand(btl::ActionCommandType_MoveDirRate))
		{
			InitializeMoveDirRateCommand(*Command, RescueDirection, 1.0f, false);

			btl::AIMoveGoalParams MoveGoalParams;

			MoveGoalParams.MoveType = btl::AIMoveType_Target;
			MoveGoalParams.ActionType = btl::ActionType_Rescue;
			MoveGoalParams.ActionParam = RescueGroupIndex;
			MoveGoalParams.ObjHandle = RescueObjHandle;
			MoveGoalParams.Direction = RescueDirection;
			MoveGoalParams.Range = btl::RESCUE_RANGE - Parameter->GetRadius() - RescueCharacter->Parameter->GetRadius();
			MoveGoalParams.Duration = 10.0f;

			SetAIMoveGoal(MoveGoalParams);

			bAIUseNavi = true;

			return true;
		}
	}

	return false;
}

bool btl::Character::AI_Order()
{
	if (btl::BattleGlobal::IsPlayerAutoOperate())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (ObjId == GfDriverId_Rex and WeaponTypeId == GfWeaponTypeId_Broadsword)
	{
		return false;
	}
	else if (mm::OneOf(ObjId, GfDriverId_Shin, GfDriverId_Shin_Pc, GfDriverId_Shin_Challenge))
	{
		return false;
	}

	if (not IsInputButton(GfPcInput_OrderRally))
	{
		return false;
	}

	if (btl::CharacterManager::GetCharacterCount(ObjHandle, btl::CharacterListMode_Friend, btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self) < 1)
	{
		return false;
	}

	btl::BattleGlobal::OrderRally();

	NotifyTalkTrigger(btl::TalkTriggerType_Rally);

	return true;
}

bool btl::Character::AI_ChainAttack()
{
	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (not btl::BattleGlobal::IsPlayerAutoOperate())
	{
		if (not IsInputButton(GfPcInput_ChainAttack))
		{
			return false;
		}
	}

	if (btl::BattleGlobal::IsOCG())
	{
		return false;
	}

	bool bFeedback = not btl::BattleGlobal::IsPlayerAutoOperate();

	auto ScopeExit = mm::ScopeExit([&]()
	{
		if (bFeedback)
		{
			btl::BattleGlobal::PlayErrorSe();
		}
	});

	if (mm::OneOf(ObjId, GfDriverId_Shin, GfDriverId_Metsu, GfDriverId_Shin_Pc, GfDriverId_Shin_Challenge))
	{
		return false;
	}

	if (ObjId == GfDriverId_Rex and WeaponTypeId == GfWeaponTypeId_Broadsword)
	{
		return false;
	}

	if (btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_MAX)
	{
		return false;
	}

	if (not btl::Utility::IsSatisfyCondition(btl::ConditionType_ChainAttack))
	{
		return false;
	}

	if (IsDead())
	{
		return false;
	}

	if (not IsLanding())
	{
		return false;
	}

	if (IsOnSlide())
	{
		return false;
	}

	if (GetGroupIndex() == btl::DataManager::GetPermitGroupIndex())
	{
		return false;
	}

	if (btl::UIManager::IsTutorialUI())
	{
		return false;
	}

	if (IsBanOperate())
	{
		return false;
	}

	if (btl::DataManager::GetPermitGroupIndex() != NO_INDEX
		and btl::DataManager::GetPermitElementalComboStage() == btl::ELEM_COMBO_STAGE_MAX)
	{
		return false;
	}

	btl::Character* TargetCharacter = GetTargetCharacter();

	if (not TargetCharacter)
	{
		return false;
	}

	if (not TargetCharacter->IsBattle())
	{
		return false;
	}

	if (TargetCharacter->IsReturnField() or TargetCharacter->IsExitBattle() or TargetCharacter->IsBackHome())
	{
		return false;
	}

	if (TargetCharacter->IsDead())
	{
		return false;
	}

	if (GfGameInsideBattleLock::IsActive() and not GfGameInsideBattleLock::IsInside(TargetObjHandle))
	{
		return false;
	}

	if (not Parameter->IsDummyBuddy())
	{
		btl::Character* BuddyCharacter = GetBuddyCharacter();

		if (not BuddyCharacter)
		{
			return false;
		}

		if (not BuddyCharacter->IsBattle())
		{
			return false;
		}
	}

	ScopeExit.Disarm();

	float HealRate = GetFriendEnhanceRate(btl::EnhanceType_ChainAttackHeal);

	if (btl::BattleGlobal::IsPlayerAutoOperate())
	{
		bool bRevive = GetFriendEnhanceRate(btl::EnhanceType_ChainAttackRevive) > 0.0f;

		if (btl::CharacterManager::ForEachCharacter(
			GfObjHandle(),
			btl::CharacterListMode_Player,
			btl::CharacterListSkipFlag_NotBattle,
			[&](btl::Character* IterCharacter)
		{
			if (not bRevive and IterCharacter->IsDead())
			{
				return true;
			}

			if (HealRate <= 0.0f and IterCharacter->Parameter->GetHpRate() < 0.5f)
			{
				return true;
			}

			return false;
		}))
		{
			return false;
		}

		uint32 TargetResistantAttributeCount = TargetCharacter->GetParameter()->GetResistantAttributeBitmap().GetSize();

		if (TargetResistantAttributeCount == 0)
		{
			return false;
		}
		else if (TargetResistantAttributeCount < 4)
		{
			float TargetHpRate = TargetCharacter->GetParameter()->GetHpRate();
			float HpThresholds[3];

			if (TargetCharacter->IsBossOrNamed())
			{
				HpThresholds[0] = 0.2f;
				HpThresholds[1] = 0.4f;
				HpThresholds[2] = 0.7f;
			}
			else
			{
				HpThresholds[0] = 0.12f;
				HpThresholds[1] = 0.25f;
				HpThresholds[2] = 0.5f;
			}

			if (TargetHpRate > HpThresholds[TargetResistantAttributeCount - 1])
			{
				return false;
			}
		}
	}

	if (IsPlayer())
	{
		FluctuatePartyGauge(btl::PartyGaugeFluctuateType_ChainAttack);
	}

	NotifyTalkTrigger(btl::TalkTriggerType_ChainAttack);

	if (HealRate > 0.0f)
	{
		HealFriendHpRate(mm::Math::FNext(HealRate), btl::DirectDamageType_Hp, nullptr);
	}

	btl::ChainAttackManager::Start(TargetObjHandle);

	PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_ChainAttack, nullptr, true);

	return true;
}

bool btl::Character::AI_MindEye(btl::ActionType InAction)
{
	if (btl::BattleGlobal::IsMindEyeFinished())
	{
		return false;
	}

	if (InAction == btl::ActionType_MindEye and ObjId == GfDriverId_Sieg)
	{
		btl::BattleGlobal::CancelMindEyeOrder();

		return false;
	}

	if (IsControlCharacter())
	{
		if (not btl::BattleGlobal::IsEnableBattle()
			or btl::Utility::IsCameraProc()
			or btl::ChainAttackManager::IsProc(false))
		{
			btl::BattleGlobal::CancelMindEyeOrder();

			return false;
		}

		if (not btl::BattleGlobal::IsMindEyeOrder(true))
		{
			if (IsDead())
			{
				return false;
			}

			if (IsBanOperate())
			{
				return false;
			}

			bool bOrderMindEye = false;

			if (btl::BattleGlobal::IsPlayerAutoOperate())
			{
				bOrderMindEye = btl::BattleGlobal::IsBossEnemy() or btl::BattleGlobal::IsNamedEnemy();
			}
			else
			{
				bOrderMindEye = IsInputButton(GfPcInput_MindEye);
			}

			if (bOrderMindEye and btl::Utility::IsEnableMindEye())
			{
				if (ObjId == GfDriverId_Sieg and not btl::BattleGlobal::IsPlayerAutoOperate())
				{
					btl::BattleGlobal::OrderMindEye(0.0f);
				}
				else
				{
					btl::BattleGlobal::OrderMindEye(0.7f);
				}

				if (ObjId != GfDriverId_Sieg)
				{
					NotifyTalkTrigger(btl::TalkTriggerType_Rally, 3);
				}

				return true;
			}
		}
	}

	if (ObjId != GfDriverId_Sieg)
	{
		return false;
	}

	if (not btl::BattleGlobal::IsMindEyeOrder(false))
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts, btl::ActionType_BladeChange))
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_BladeChange, btl::ActionType_Arts) or bCancelComboEnable)
	{
		if (btl::Utility::IsEnableMindEye(Handle))
		{
			SetAction(btl::ActionType_MindEye);

			btl::BattleGlobal::CancelMindEyeOrder();

			return true;
		}
	}
	else if (not btl::BattleGlobal::IsPlayerAutoOperate() and IsControlCharacter())
	{
		btl::BattleGlobal::CancelMindEyeOrder();
	}

	return false;
}

bool btl::Character::AI_OCG(btl::ActionType InAction)
{
	if (not IsPlayer())
	{
		return false;
	}

	if (not IsForward())
	{
		return false;
	}

	if (btl::BattleGlobal::IsOCG())
	{
		if (not btl::BattleGlobal::IsOCGResult()
			and IsControlCharacter()
			and not IsDead()
			and not IsBanOperate()
			and btl::BattleGlobal::IsEnableBattle()
			and not btl::ChainAttackManager::IsProc(false))
		{
			if (btl::DataManager::GetPartyGauge() >= btl::PARTY_GAUGE_MAX)
			{
				if (btl::BattleGlobal::IsPlayerAutoOperate())
				{
					if (not btl::CharacterManager::IsExistPartyDeadDriver(ObjHandle))
					{
						btl::BattleGlobal::ContinueOCG();

						return true;
					}
				}
				else if (IsInputButton(GfPcInput_OCG))
				{
					btl::BattleGlobal::ContinueOCG();

					return true;
				}
			}
		}

		return false;
	}

	uint32 ElmaGroupIndex = btl::BattleGlobal::GetElmaGroupIndex();

	if (ElmaGroupIndex == NO_INDEX)
	{
		return false;
	}

	uint32 GroupIndex = GetGroupIndex();

	if (IsControlCharacter())
	{
		if (not btl::BattleGlobal::IsEnableBattle()
			or btl::Utility::IsCameraProc()
			or btl::ChainAttackManager::IsProc(false))
		{
			btl::BattleGlobal::CancelOCGOrder();

			return false;
		}

		if (not btl::BattleGlobal::IsOCGOrder(true))
		{
			if (IsDead())
			{
				return false;
			}

			if (IsBanOperate())
			{
				return false;
			}

			bool bOrderOCG = false;

			if (btl::BattleGlobal::IsPlayerAutoOperate())
			{
				if (GroupIndex == ElmaGroupIndex and not btl::CharacterManager::IsExistPartyDeadDriver(ObjHandle))
				{
					bOrderOCG = true;
				}
			}
			else
			{
				if (IsInputButton(GfPcInput_OCG))
				{
					bOrderOCG = true;
				}
			}

			if (bOrderOCG and btl::Utility::IsEnableOCG())
			{
				if (GroupIndex != ElmaGroupIndex or btl::BattleGlobal::IsPlayerAutoOperate() or btl::Utility::IsEnableOCG(Handle))
				{
					if (GroupIndex == ElmaGroupIndex and not btl::BattleGlobal::IsPlayerAutoOperate())
					{
						btl::BattleGlobal::OrderOCG(0.0f);
					}
					else
					{
						btl::BattleGlobal::OrderOCG(0.7f);
					}

					if (GroupIndex != ElmaGroupIndex)
					{
						if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(ElmaGroupIndex)))
						{
							NotifyTalkTrigger(btl::TalkTriggerType_OCGStart, DriverCharacter->GetObjId());
						}
					}
				}

				return true;
			}
		}
	}

	if (GroupIndex != ElmaGroupIndex)
	{
		return false;
	}

	if (not btl::BattleGlobal::IsOCGOrder(false))
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts, btl::ActionType_BladeChange))
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_BladeChange, btl::ActionType_Arts) or bCancelComboEnable)
	{
		if (btl::Utility::IsEnableOCG(Handle))
		{
			btl::DataManager::FluctuatePartyGauge(btl::PartyGaugeFluctuateType_OCG);

			SetAction(btl::ActionType_OCG);

			btl::BattleGlobal::CancelOCGOrder();

			return true;
		}
	}
	else if (not btl::BattleGlobal::IsPlayerAutoOperate() and IsControlCharacter())
	{
		btl::BattleGlobal::CancelOCGOrder();
	}

	return false;
}

bool btl::Character::AI_HanaBusterReboot(btl::ActionType InAction)
{
	if (not Flags.Test(btl::CharacterFlag_HanaBusterReboot))
	{
		return false;
	}

	if (not mm::OneOf(InAction, btl::ActionType_Idle, btl::ActionType_Move))
	{
		return false;
	}

	if (IsAIMove())
	{
		return false;
	}

	if (not Parameter->IsHanaBusterRebootEnd())
	{
		return false;
	}

	SetAction(btl::ActionType_HanaBusterReboot);

	return true;
}

bool btl::Character::IsEnableTurnAI()
{
	return mm::OneOf(Action, btl::ActionType_Idle, btl::ActionType_Move);
}

bool btl::Character::IsInputButtonDirect(GfPcInput InInput)
{
	if (not IsPlayer())
	{
		return false;
	}

	GfObjHandle InputObjHandle;

	if (btl::ChainAttackManager::IsProc(false))
	{
		InputObjHandle = btl::BattleGlobal::GetPartyLeaderObjHandle();
	}
	else
	{
		InputObjHandle = ObjHandle;
	}

	return GfObjUtil::GetObj(InputObjHandle)->GetPropertyPcComponent()->IsInputFlag(InInput);
}

bool btl::Character::IsInputButton(GfPcInput InInput)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (not IsControlCharacter())
	{
		return false;
	}

	if (IsBanOperate())
	{
		if (not mm::OneOf(InInput, GfPcInput_RequestPermit1, GfPcInput_RequestPermit2, GfPcInput_SwitchAuto))
		{
			return false;
		}
	}

	if (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsSelectAction())
	{
		return false;
	}

	return IsInputButtonDirect(InInput);
}

bool btl::Character::IsInputStick(mm::Vec3* OutDir, bool bInWorldSpace)
{
	if (IsBanOperate())
	{
		return false;
	}

	if (not IsControlCharacter())
	{
		return false;
	}

	if (not IsPlayer())
	{
		return false;
	}

	GfComPropertyPc* PropertyComponent = GetObj()->GetPropertyPcComponent();

	if (not PropertyComponent->HasInputXY())
	{
		return false;
	}

	if (OutDir)
	{
		mm::Vec3 InputVector;

		if (bInWorldSpace)
		{
			InputVector = PropertyComponent->GetInputVector();

			if (mm::Vec3::IsNearlyZero(InputVector))
			{
				InputVector = PropertyComponent->GetLocalFrontDir();
			}
		}
		else
		{
			InputVector = mm::Vec3(PropertyComponent->GetInputXY(), 0.0f);
		}

		*OutDir = InputVector;
	}

	return true;
}

void btl::Character::CancelButtonChallenge()
{
	if (ButtonChallengeHandle)
	{
		btl::ButtonChallenge::Cancel(ButtonChallengeHandle);

		ButtonChallengeHandle = btl::ButtonChallengeHandle();
	}
}

void btl::Character::ResetRequestPermit()
{
	uint32 GroupIndex = GetGroupIndex();

	if (GroupIndex == NO_INDEX)
	{
		return;
	}

	btl::DataManager::ResetRequestPermit(GroupIndex);
}

void btl::Character::SetActive(bool bInActive)
{
	bActive = bInActive;
}

void btl::Character::SetWeaponType(uint32 InId)
{
	WeaponTypeId = InId;

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		AsmComponent->SetVariableInt("V_weaponselect", GfDataWeapon::GetAsmWeaponTypeId(InId));
	}

	WeaponVoiceType = ITM_PcWpnType_VoiceType(InId);
}

void btl::Character::SetAttackTarget(GfObjHandle InObjHandle)
{
	if (ForceAttackTargetCharacterHandle)
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(ForceAttackTargetCharacterHandle))
		{
			InObjHandle = Character->ObjHandle;
		}

		ForceAttackTargetCharacterHandle = btl::CharacterHandle();
	}

	AttackTargetObjHandle = InObjHandle;

	if (InObjHandle)
	{
		AttackPosition = CheckAttackPosition(InObjHandle, true, nullptr);

		CheckWeaponDistance(InObjHandle);
	}
	else
	{
		AttackPosition = btl::AttackPosition_Front;
	}

	if (IsControlCharacter() and AttackTargetObjHandle)
	{
		btl::BattleGlobal::SetControlTargetObjHandle(AttackTargetObjHandle);
	}
}

void btl::Character::SetForceAttackTargetCharacterHandle(btl::CharacterHandle InCharacterHandle)
{
	ForceAttackTargetCharacterHandle = InCharacterHandle;
}

void btl::Character::AddRecast(float InValue, bool bInRate, bool bInBladeArts)
{
	AddSlotRecast(ARTS_SLOT_ALL, InValue, bInRate, bInBladeArts);
}

void btl::Character::AddSlotRecast(int32 InSlotIndex, float InValue, bool bInRate, bool bInBladeArts)
{
	if (InValue == 0.0f)
	{
		return;
	}

	if (btl::ChainAttackManager::IsProc(true)
		and IsBlade())
	{
		return;
	}

	if (not bInRate and IsForward())
	{
		float BoostRate = 1.0f + ((BTL_Kizuna_DArtsRecastRev(GetKizunaId()) - 100) / 100.0f);

		if (IsKizunaMax())
		{
			BoostRate += SatisfyEnhanceCondition(btl::EnhanceType_KizunaMaxArtsRecastRechargeUp);
		}

		if (IsBuff(btl::BuffType_RechargeBoost))
		{
			BoostRate += GetBuffEffect(btl::BuffType_RechargeBoost) / 100.0f;
		}

		BoostRate += SatisfyEnhanceCondition(btl::EnhanceType_ArtsRecastRechargeUp);

		if (IsPlayer() and not bInBladeArts)
		{
			if (btl::BattleGlobal::IsOCG())
			{
				BoostRate += btl::BattleGlobal::GetOCGRecastRate();
			}
		}

		InValue *= BoostRate;
	}

	float ReduceRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_EnemyRecastRechargeDown);

	if (ReduceRate != 0.0f)
	{
		InValue *= ReduceRate;
	}

	if (InValue > 0.0f)
	{
		InValue *= Parameter->GetElementalAwakeRecastRate();
	}

	if (IsPlayer())
	{
		if (bInBladeArts)
		{
			InValue *= btl::BattleGlobal::GetDifficultyPlayerBladeArtsRecastRate();
		}
	}
	else if (InValue > 0.0f)
	{
		InValue *= btl::BattleGlobal::GetDifficultyEnemyRecastRate();
	}

	btl::ArtsPaletteData& ArtsPalette = GetArtsPalette();
	bool bRecastReady;

	if (InSlotIndex >= 0)
	{
		btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(InSlotIndex);

		ArtsSlot.AddRecast(InValue, bInRate);

		bRecastReady = ArtsSlot.IsRecastReady();
	}
	else
	{
		uint32 ExceptSlotIndex = NO_INDEX;

		if (~InSlotIndex < btl::ARTS_SLOT_MAX)
		{
			ExceptSlotIndex = ~InSlotIndex;
		}

		bRecastReady = ArtsPalette.AddArtsRecast(InValue, bInRate, ExceptSlotIndex);
	}

	if (bRecastReady and (not bInRate or InValue < 1.0f))
	{
		SetBladeSupportCondition(btl::BuffType_ArtsPlus);
	}
}

void btl::Character::AddBladeArtsRecast(btl::BladeArtsRecastType InRecastType, float InAddValue)
{
	if (btl::ChainAttackManager::IsProc(true))
	{
		return;
	}

	btl::Character* BladeCharacter = nullptr;

	if (IsDriver())
	{
		BladeCharacter = GetBuddyCharacter();
	}
	else if (IsBlade())
	{
		BladeCharacter = this;
	}

	if (not BladeCharacter)
	{
		return;
	}

	bool bExRate = false;

	if (IsPlayer())
	{
		if (btl::BattleGlobal::IsPlayerAutoOperate() or not IsControlCharacterGroup())
		{
			bExRate = SatisfyEnhanceCondition(btl::EnhanceType_DriverArtsCancelCombo) > 0.0f;
		}
	}

	float Rate;

	if (bExRate)
	{
		Rate = BTL_SpArtsRecast_Param2(InRecastType);
	}
	else
	{
		Rate = BTL_SpArtsRecast_Param(InRecastType);
	}

	BladeCharacter->AddSlotRecast(ARTS_SLOT_ALL, (1.0f + InAddValue) * Rate, false, true);
}

void btl::Character::RecoverNextBladeArtsRecast()
{
	for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
	{
		btl::ArtsSlotData& SlotData = GetArtsSlot(i);

		if (not SlotData.IsRecastReady())
		{
			SlotData.AddRecast(1.0f, true);

			break;
		}
	}
}

bool btl::Character::PlaySystemSe(btl::SeType InSeType, uint32 InIndex, bool bInNoSlow, bool bInStoppable)
{
	if (InIndex == 0)
	{
		return false;
	}

	if (GfMenuManager::IsHideAll())
	{
		return false;
	}

	const char* Tag = btl::BattleGlobal::GetSeTag(InSeType);

	if (not Tag)
	{
		return false;
	}

	GfComSound* SoundComponent = GetObj()->GetSoundComponent();

	if (not SoundComponent)
	{
		return false;
	}

	mm::Str32 SoundName = mm::Str32::Format("btl_%s_%03d", Tag, InIndex);

	return SoundComponent->Play2D(SoundName, 1.0f, bInNoSlow, bInStoppable);
}

bool btl::Character::PlaySe(btl::SeType InSeType, uint32 InIndex, const mm::Vec3* InPosition, bool bInNoSlow)
{
	GfAttribute Attribute = NextSeAttribute;

	if (Attribute == GfAttribute_COUNT)
	{
		Attribute = Parameter->GetAttribute();
	}
	else
	{
		NextSeAttribute = GfAttribute_COUNT;
	}

	if (InSeType == btl::SeType_None)
	{
		return false;
	}

	if (InIndex == 0)
	{
		return false;
	}

	if (GfMenuManager::IsHideAll())
	{
		return false;
	}

	const char* Tag = btl::BattleGlobal::GetSeTag(InSeType);

	if (not Tag)
	{
		return false;
	}

	GfComSound* SoundComponent = GetObj()->GetSoundComponent();

	if (not SoundComponent)
	{
		return false;
	}

	mm::Str32 SoundName = mm::Str32::Format("btl_%s_%03d", Tag, InIndex);
	mm::Vec3 SoundPosition = mm::Vec3::Zero;

	if (InPosition)
	{
		SoundPosition = *InPosition - Position;
	}

	int32 PrevAttribute;

	SoundComponent->GetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, PrevAttribute);
	SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, Attribute);

	bool bResult = SoundComponent->Play(SoundName, 1.0f, SoundPosition, bInNoSlow);

	SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, PrevAttribute);

	return bResult;
}

void btl::Character::StopSe(btl::SeType InSeType, uint32 InIndex)
{
	const char* Tag = btl::BattleGlobal::GetSeTag(InSeType);

	if (not Tag)
	{
		return;
	}

	GfComSound* SoundComponent = GetObj()->GetSoundComponent();

	if (not SoundComponent)
	{
		return;
	}

	mm::Str32 SoundName = mm::Str32::Format("btl_%s_%03d", Tag, InIndex);

	SoundComponent->Stop(SoundName);
}

void btl::Character::PlayArtsSe(uint32 InIndex)
{
	if (InIndex == 0)
	{
		return;
	}

	if (PlaySe(SeType, InIndex, nullptr, false))
	{
		ActionSeType = SeType;
		ActionSeIndex = InIndex;
	}
}

void btl::Character::PlayArtsSe(const btl::ArtsData& InArtsData)
{
	if (uint32 SeIndex = InArtsData.GetSeIndex())
	{
		PlayArtsSe(SeIndex);
	}
}

void btl::Character::PlayHitSe(uint32 InEffectType, bool bInArt, const mm::Vec3* InPosition)
{
	uint32 Index = 0;
	uint32 Material = Parameter->GetMaterial();

	if (Material == 0)
	{
		if (InEffectType == btl::HitEffectType_Slash)
		{
			Index = btl::CommonSystemSe_HitSlash;
		}
		else if (InEffectType == btl::HitEffectType_Blunt)
		{
			Index = btl::CommonSystemSe_HitBlunt;
		}
	}
	else if (Material == 1)
	{
		if (InEffectType == btl::HitEffectType_Slash)
		{
			Index = btl::CommonSystemSe_HitMechSlash;
		}
		else if (InEffectType == btl::HitEffectType_Blunt)
		{
			Index = btl::CommonSystemSe_HitMechBlunt;
		}
	}

	if (Index == 0)
	{
		return;
	}

	if (bInArt)
	{
		Index++;
	}

	PlaySe(btl::SeType_CommonSystem, Index, InPosition, true);
}

void btl::Character::PlayHitAttributeSe(GfAttribute InAttribute, const mm::Vec3* InPosition)
{
	if (InAttribute == GfAttribute_None)
	{
		return;
	}

	uint32 SeIndex = 0;

	switch (InAttribute)
	{
		case GfAttribute_Fire:
			SeIndex = btl::CommonSystemSe_HitAttributeFire;
			break;
		case GfAttribute_Water:
			SeIndex = btl::CommonSystemSe_HitAttributeWater;
			break;
		case GfAttribute_Wind:
			SeIndex = btl::CommonSystemSe_HitAttributeWind;
			break;
		case GfAttribute_Earth:
			SeIndex = btl::CommonSystemSe_HitAttributeEarth;
			break;
		case GfAttribute_Volt:
			SeIndex = btl::CommonSystemSe_HitAttributeVolt;
			break;
		case GfAttribute_Ice:
			SeIndex = btl::CommonSystemSe_HitAttributeIce;
			break;
		case GfAttribute_Light:
			SeIndex = btl::CommonSystemSe_HitAttributeLight;
			break;
		case GfAttribute_Dark:
			SeIndex = btl::CommonSystemSe_HitAttributeDark;
			break;
	}

	PlaySe(btl::SeType_CommonSystem, SeIndex, InPosition, true);
}

void btl::Character::PlayHitBulletSe(GfAttribute InAttribute, const mm::Vec3* InPosition)
{
	if (InAttribute == GfAttribute_None)
	{
		return;
	}

	uint32 SeIndex = 0;

	switch (InAttribute)
	{
		case GfAttribute_Fire:
			SeIndex = btl::CommonSystemSe_HitBulletFire;
			break;
		case GfAttribute_Water:
			SeIndex = btl::CommonSystemSe_HitBulletWater;
			break;
		case GfAttribute_Wind:
			SeIndex = btl::CommonSystemSe_HitBulletWind;
			break;
		case GfAttribute_Earth:
			SeIndex = btl::CommonSystemSe_HitBulletEarth;
			break;
		case GfAttribute_Volt:
			SeIndex = btl::CommonSystemSe_HitBulletVolt;
			break;
		case GfAttribute_Ice:
			SeIndex = btl::CommonSystemSe_HitBulletIce;
			break;
		case GfAttribute_Light:
			SeIndex = btl::CommonSystemSe_HitBulletLight;
			break;
		case GfAttribute_Dark:
			SeIndex = btl::CommonSystemSe_HitBulletDark;
			break;
	}

	PlaySe(btl::SeType_CommonSystem, SeIndex, InPosition, true);
}

void btl::Character::SetupCustomVoiceData()
{
	ResetCustomVoiceData();

	if (IsBlade())
	{
		GfDataObjAcc BladeDataAcc(ObjHandle);
		uint32 PersonalityId = BladeDataAcc.GetPersonality();

		if (PersonalityId)
		{
			for (uint32 i = 0; i < btl::CUSTOM_VOICE_MAX; ++i)
			{
				CustomVoiceTypes[i] = (btl::CustomVoiceType)BTL_Bl_Personality_Custom(PersonalityId, i);
				CustomVoiceParams[i] = BTL_Bl_Personality_CustomParam(PersonalityId, i);
				CustomVoiceEnableBitmap.Set(CustomVoiceTypes[i]);
			}
		}
	}
}

void btl::Character::ResetCustomVoiceData()
{
	CustomVoiceEnableBitmap.Clear();
	CustomVoiceEndBitmap.Clear();

	for (uint32 i = 0; i < btl::CUSTOM_VOICE_MAX; ++i)
	{
		CustomVoiceTypes[i] = btl::CustomVoiceType_None;
		CustomVoiceParams[i] = 0;
	}
}

bool btl::Character::PlayCustomVoice(btl::CustomVoiceType InType)
{
	if (not CanPlayCustomVoice(InType))
	{
		return false;
	}

	uint8 CustomVoiceIndex = NO_INDEX;

	for (uint32 i = 0; i < btl::CUSTOM_VOICE_MAX; ++i)
	{
		if (CustomVoiceTypes[i] == InType)
		{
			CustomVoiceIndex = i;

			break;
		}
	}

	if (CustomVoiceIndex == NO_INDEX)
	{
		return false;
	}

	if (not NotifyTalkTrigger(btl::TalkTriggerType_CustomVoice1 + CustomVoiceIndex))
	{
		return false;
	}

	CustomVoiceEndBitmap.Set(InType);

	return true;
}

bool btl::Character::CanPlayCustomVoice(btl::CustomVoiceType InType)
{
	return CustomVoiceEnableBitmap.Test(InType) and not CustomVoiceEndBitmap.Test(InType);
}

void btl::Character::UpdateCustomVoiceEndFlag()
{
	if (not CustomVoiceEndBitmap.TestAny())
	{
		return;
	}

	if (not btl::BattleGlobal::IsBattle())
	{
		CustomVoiceEndBitmap.Clear();

		return;
	}

	btl::CustomVoiceBitmap ClearBitmap;

	ClearBitmap.Set(btl::CustomVoiceType_FriendDead);
	ClearBitmap.Set(btl::CustomVoiceType_DropHealPotion);
	ClearBitmap.Set(btl::CustomVoiceType_GetHateTarget);
	ClearBitmap.Set(btl::CustomVoiceType_LostHateTarget);
	ClearBitmap.Set(btl::CustomVoiceType_EnemyAngry);
	ClearBitmap.Set(btl::CustomVoiceType_BladeArtsKill);
	ClearBitmap.Set(btl::CustomVoiceType_BackAttack);
	ClearBitmap.Set(btl::CustomVoiceType_FightCombo);
	ClearBitmap.Set(btl::CustomVoiceType_SufferFightCombo);
	ClearBitmap.Set(btl::CustomVoiceType_ElementalCombo);
	ClearBitmap.Set(btl::CustomVoiceType_SufferElementalCombo);

	if (CustomVoiceEndBitmap.Test(btl::CustomVoiceType_FullElementalValue))
	{
		btl::Character* DriverCharacter = GetBuddyCharacterNoDummy();

		if (not DriverCharacter or not DriverCharacter->GetElementalCombo().IsFullElementalValue())
		{
			ClearBitmap.Set(btl::CustomVoiceType_FullElementalValue);
		}
	}

	if (CustomVoiceEndBitmap.Test(btl::CustomVoiceType_Avoid))
	{
		bool bClear = true;

		for (uint32 i = 0; i < btl::CUSTOM_VOICE_MAX; ++i)
		{
			if (CustomVoiceTypes[i] == btl::CustomVoiceType_Avoid)
			{
				if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
				{
					bClear = BuddyCharacter->AvoidCount < CustomVoiceParams[i];
				}

				break;
			}
		}

		if (bClear)
		{
			ClearBitmap.Set(btl::CustomVoiceType_Avoid);
		}
	}

	if (CustomVoiceEndBitmap.Test(btl::CustomVoiceType_RescueReady))
	{
		bool bClear = true;

		if (btl::DataManager::GetPartyGauge() >= btl::PARTY_GAUGE_SEGMENT_MAX)
		{
			uint32 PartyDeadCount = btl::CharacterManager::GetCharacterCount(
				ObjHandle,
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Alive | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self);

			if (PartyDeadCount != 0)
			{
				bClear = false;
			}
		}

		if (bClear)
		{
			ClearBitmap.Set(btl::CustomVoiceType_RescueReady);
		}
	}

	if (CustomVoiceEndBitmap.Test(btl::CustomVoiceType_BladeArtsMaxReady))
	{
		if (not GetArtsSlot(btl::REGULAR_ARTS_SLOT_MAX - 1).IsRecastReady())
		{
			ClearBitmap.Set(btl::CustomVoiceType_BladeArtsMaxReady);
		}
	}

	CustomVoiceEndBitmap.Clear(ClearBitmap);
}

uint8 btl::Character::GetCustomVoiceParam(btl::CustomVoiceType InType)
{
	for (uint32 i = 0; i < btl::CUSTOM_VOICE_MAX; ++i)
	{
		if (CustomVoiceTypes[i] == InType)
		{
			return CustomVoiceParams[i];
		}
	}

	return 0;
}

void btl::Character::ResetChangeActionStopSeData()
{
	ActionSeType = btl::SeType_None;
	ActionSeIndex = 0;
}

void btl::Character::DispReactionUI(btl::ReactionType InReactionType, btl::ReactionResistType InResistType, const mm::Vec3* InPosition)
{
	if (not mm::OneOf(InReactionType, btl::ReactionType_Knockback, btl::ReactionType_Blow))
	{
		return;
	}

	if (IsDead())
	{
		return;
	}

	GfMenuObjBuffOpenParams OpenParams;

	OpenParams.Type = GfMenuObjBuffType_Combo;
	OpenParams.TextSheet = btl_buff_ms;
	OpenParams.TextId = BTL_Reaction_Name(InReactionType);

	if (InResistType == btl::ReactionResistType_Resist)
	{
		OpenParams.bResist = true;
	}
	else if (InResistType == btl::ReactionResistType_Nullify)
	{
		OpenParams.bNullify = true;
	}

	if (InPosition)
	{
		OpenParams.Position = *InPosition;
	}
	else
	{
		OpenParams.Position = GetCenterPosition();
	}

	GfMenuObjBuff::Open(OpenParams);
}

void btl::Character::RegisterAlphaAnimation(btl::AlphaType InType, float InAlpha, float InDuration, bool bInGroup)
{
	btl::AlphaType FirstAnimationType;
	btl::AlphaType LastAnimationType;

	if (bInGroup)
	{
		switch (InType)
		{
			case btl::AlphaType_Main:
			case btl::AlphaType_Sub:
				FirstAnimationType = btl::AlphaType_Main;
				LastAnimationType = btl::AlphaType_Sub;
				break;
			case btl::AlphaType_MainEx:
			case btl::AlphaType_SubEx:
				FirstAnimationType = btl::AlphaType_MainEx;
				LastAnimationType = btl::AlphaType_SubEx;
				break;
			case btl::AlphaType_ALL:
				FirstAnimationType = btl::AlphaType_Main;
				LastAnimationType = btl::AlphaType_WeaponAction;
				break;
			default:
				return;
		}
	}
	else
	{
		FirstAnimationType = InType;
		LastAnimationType = InType;
	}

	for (uint32 i = FirstAnimationType; i <= LastAnimationType; ++i)
	{
		btl::AlphaInfo& AlphaInfo = AlphaInfos[i];

		if (InDuration > 0.0f)
		{
			float StartAlpha = AlphaInfo.Alpha;

			if (AlphaInfo.Duration <= 0.0f and StartAlpha < 0.0f)
			{
				StartAlpha = btl::Utility::GetVolumeFadeAlphaRate(ObjHandle);
			}

			if (StartAlpha == InAlpha)
			{
				InDuration = 0.001f;
			}

			AlphaInfo.StartAlpha = StartAlpha;
			AlphaInfo.EndAlpha = InAlpha;
			AlphaInfo.Alpha = StartAlpha;
			AlphaInfo.Duration = InDuration;
			AlphaInfo.Elapsed = 0.0f;
		}
		else
		{
			AlphaInfo.Alpha = InAlpha;
			AlphaInfo.StartAlpha = InAlpha;
			AlphaInfo.EndAlpha = InAlpha;
			AlphaInfo.Duration = 0.0f;
			AlphaInfo.Elapsed = 0.0f;

			AlphaAnimation((btl::AlphaType)i);
		}
	}
}

void btl::Character::ResetAlphaAnimation()
{
	for (uint32 i = 0; i < btl::AlphaType_COUNT; ++i)
	{
		AlphaInfos[i] = btl::AlphaInfo();
	}
}

void btl::Character::AlphaAnimation(btl::AlphaType InType)
{
	btl::AlphaSetType FirstSetType;
	btl::AlphaSetType LastSetType;
	btl::AlphaType FirstType;
	btl::AlphaType LastType;
	float DeltaTime;

	if (InType == btl::AlphaType_ALL)
	{
		FirstSetType = btl::AlphaSetType_Main;
		LastSetType = btl::AlphaSetType_Weapon;
		FirstType = btl::AlphaType_Main;
		LastType = btl::AlphaType_WeaponAction;
		DeltaTime = GetDeltaTime(false, true);
	}
	else
	{
		FirstSetType = GetAlphaSetType(InType);
		LastSetType = GetAlphaSetType(InType);
		FirstType = InType;
		LastType = InType;
		DeltaTime = 0.0f;
	}

	float AlphaAccum[btl::AlphaSetType_COUNT];

	for (uint32 i = FirstSetType; i <= LastSetType; ++i)
	{
		AlphaAccum[i] = 1.0f;
	}

	for (uint32 i = FirstType; i <= LastType; ++i)
	{
		btl::AlphaInfo& AlphaInfo = AlphaInfos[i];

		if (IsPlayer() and not IsBlade() and InType == btl::AlphaType_ALL and Action == btl::ActionType_Dead)
		{
			if (AlphaInfo.Duration > 0.0f or (AlphaInfo.Alpha >= 0.0f and AlphaInfo.Alpha != 1.0f))
			{
				AlphaInfo = btl::AlphaInfo();
			}
		}

		if (AlphaInfo.Duration > 0.0f)
		{
			AlphaInfo.Elapsed += DeltaTime;

			float Progress = mm::Math::Min(AlphaInfo.Elapsed / AlphaInfo.Duration, 1.0f);

			if (Progress < 1.0f)
			{
				AlphaInfo.Alpha = mm::Math::LerpStable(AlphaInfo.StartAlpha, AlphaInfo.EndAlpha, Progress);
			}
			else
			{
				AlphaInfo.Duration = 0.0f;
				AlphaInfo.Elapsed = 0.0f;
				AlphaInfo.Alpha = AlphaInfo.EndAlpha;
				AlphaInfo.StartAlpha = AlphaInfo.EndAlpha;
			}
		}

		if (AlphaInfo.Alpha >= 0.0f)
		{
			AlphaAccum[GetAlphaSetType((btl::AlphaType)i)] *= AlphaInfo.Alpha;
		}
	}

	for (uint32 i = FirstSetType; i <= LastSetType; ++i)
	{
		bool bForceUpdate = Flags.Test(btl::CharacterFlag_ForceAlphaUpdateOnce);

		if (i == btl::AlphaSetType_Main)
		{
			if (IsPlayer() and IsBlade() and not btl::BladeChangeManager::IsRegister(ObjHandle))
			{
				AlphaSetRate[i] = btl::Utility::GetVolumeFadeAlphaRate(ObjHandle);
			}

			bForceUpdate |= Flags.Test(btl::CharacterFlag_HanaBusterReboot);
		}

		float NewAlpha = AlphaAccum[i];
		float PrevAlpha = AlphaSetRate[i];

		if (InType == btl::AlphaType_ALL or i == btl::AlphaSetType_Weapon or bForceUpdate)
		{
			if (i == btl::AlphaSetType_Weapon)
			{
				if (NewAlpha != PrevAlpha
					or bForceUpdate
					or Flags.Test(btl::CharacterFlag_WeaponAlphaUpdate)
					or (IsPlayer() and IsForward() and Action == btl::ActionType_Dead))
				{
					if (Flags.Test(btl::CharacterFlag_WeaponMount) or Flags.Test(btl::CharacterFlag_ExWeaponAlphaProc))
					{
						if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon))
						{
							for (uint32 j = 0; j < GF_APPEND_MAX; ++j)
							{
								if (GfObjHandle AppendObjHandle = AppendHandles->GetObjHandle(j))
								{
									btl::Utility::SetVolumeFadeRate(AppendObjHandle, NewAlpha, NO_INDEX);
								}
							}
						}
					}
				}
			}
			else
			{
				if (NewAlpha != PrevAlpha or bForceUpdate)
				{
					btl::Utility::SetVolumeFadeRate(ObjHandle, NewAlpha, i);
				}
			}
		}

		AlphaSetRate[i] = NewAlpha;
	}

	Flags.Clear(btl::CharacterFlag_ForceAlphaUpdateOnce);
}

btl::AlphaSetType btl::Character::GetAlphaSetType(btl::AlphaType InType)
{
	switch (InType)
	{
		case btl::AlphaType_Main:
		case btl::AlphaType_MainEx:
			return btl::AlphaSetType_Main;
		case btl::AlphaType_Sub:
		case btl::AlphaType_SubEx:
			return btl::AlphaSetType_Sub;
		default:
			return btl::AlphaSetType_Weapon;
	}
}

float btl::Character::GetAlphaSetRate(btl::AlphaSetType InSetType)
{
	return AlphaSetRate[InSetType];
}

void btl::Character::ResetAlphaRate(btl::AlphaSetType InSetType)
{
	btl::AlphaSetType FirstSetType;
	btl::AlphaSetType LastSetType;

	if (InSetType == btl::AlphaSetType_ALL)
	{
		FirstSetType = btl::AlphaSetType_Main;
		LastSetType = btl::AlphaSetType_Weapon;
	}
	else
	{
		FirstSetType = InSetType;
		LastSetType = InSetType;
	}

	for (uint32 i = FirstSetType; i <= LastSetType; ++i)
	{
		AlphaSetRate[i] = -1.0f;
	}
}

void btl::Character::DelayResetWeaponAlpha(float InDelay)
{
	WeaponAlphaResetRemaining = InDelay;
}

void btl::Character::SetAttributeRimBloom(GfAttribute InAttribute)
{
	ClearAttributeRimBloom();

	uint32 RimBloomId = GfRimBloomId_Attribute_Start + (InAttribute - GfAttribute_Fire);

	if (RimBloomId)
	{
		RimBloomIdBitmap.Set(RimBloomId);
	}
}

void btl::Character::ClearAttributeRimBloom()
{
	for (uint32 i = GfRimBloomId_Attribute_Start; i <= GfRimBloomId_Attribute_End; ++i)
	{
		RimBloomIdBitmap.Clear(i);
	}
}

void btl::Character::SetKizunaMaxRimBloom(bool bInEnable)
{
	RimBloomIdBitmap.Set(GfRimBloomId_KizunaMax, bInEnable);
}

void btl::Character::SetOneShotRimBloom(GfAttribute InAttribute)
{
	if (InAttribute == GfAttribute_None)
	{
		return;
	}

	if (GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent())
	{
		GfMsgFxRimBloom RimBloomMsg;

		RimBloomMsg.RimBloomId = GfRimBloomId_OneShotAttribute_Start + InAttribute;
		RimBloomMsg.bOverride = true;

		EffectCasterComponent->ReceiveMessage(GetObj(), RimBloomMsg);

		Flags.Set(btl::CharacterFlag_OneShotRimBloom);
	}
}

void btl::Character::InitializeHanaBusterAlpha(bool bInInstant)
{
	if (bInInstant)
	{
		Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);

		RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, 0.0f, false);
	}
	else
	{
		RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, 0.5f, false);
	}

	Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);

	RegisterAlphaAnimation(btl::AlphaType_SubEx, 0.0f, 0.0f, false);

	GfSmallComObjVolumeFade::CreateBattleParts(ObjHandle, 0.0f, 1.0f, 2);
	GfSmallComObjVolumeFade::CreateBattleParts(ObjHandle, 0.0f, 1.0f, 3);
	GfSmallComObjVolumeFade::CreateBattleParts(ObjHandle, 0.0f, 1.0f, 4);
	GfSmallComObjVolumeFade::CreateBattleParts(ObjHandle, 0.0f, 1.0f, 5);

	Flags.Clear(btl::CharacterFlag_HanaBusterReboot);
}

void btl::Character::DropItem(btl::DropItemType InType, btl::BattleChallengeScoreType InScoreType)
{
	bool bDropItem = false;
	bool bDropPrecious = false;
	bool bDropGold = false;
	bool bDropEtherCube = false;
	GfDataObjAcc DataAcc(ObjHandle);
	GfEnemyData* EnemyData = DataAcc.GetEnemyData();

	if (btl::BattleChallengeManager::IsProc())
	{
		if (btl::BattleChallengeManager::IsResult())
		{
			return;
		}

		bDropEtherCube = mm::OneOf(InType, btl::DropItemType_Dead, btl::DropItemType_FallOut, btl::DropItemType_EtherCube);
	}
	else
	{
		if (not EnemyData)
		{
			return;
		}

		bDropItem = mm::OneOf(InType, btl::DropItemType_Dead, btl::DropItemType_Item, btl::DropItemType_Strike);
		bDropPrecious = mm::OneOf(InType, btl::DropItemType_Dead, btl::DropItemType_Item, btl::DropItemType_FallOut);
		bDropGold = mm::OneOf(InType, btl::DropItemType_Dead, btl::DropItemType_Gold, btl::DropItemType_Strike);
	}

	btl::Character* DamageCharacter = btl::CharacterManager::GetCharacter(DamageCharacterHandle);

	if (bDropPrecious)
	{
		uint32 PreciousId = EnemyData->PreciousId;

		if (PreciousId and GfItemUtil::IsPrecious(PreciousId) and not AttackFlags.Test(btl::AttackFlag_DropPrecious))
		{
			if (btl::Utility::IsEnablePreciousDrop())
			{
				GfSmallComAddItem::CreateForBattle(PreciousId, 1);
			}
			else
			{
				btl::BattleGlobal::AddDropPreciousItem(PreciousId);
			}

			AttackFlags.Set(btl::AttackFlag_DropPrecious);
		}
	}

	float BonusDropRate = 0.0f;

	if (btl::ChainAttackManager::IsProc(true) and IsDead())
	{
		BonusDropRate = btl::ChainAttackManager::GetBonusRate(ObjHandle);
	}

	uint32 DropGold = 0;
	uint32 DropGoldGoldCount = 0;

	if (bDropGold)
	{
		uint32 Gold = mm::Math::Trunc(BTL_Grow_EnemyGold(DataAcc.GetLevel()) * (EnemyData->GoldRev / 100.0f));
		float GoldDropRate = BonusDropRate;

		GoldDropRate += mm::Math::Clamp(1.0f + (GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_GoldRate] / 100.0f), 1.0f, 2.0f);

		if (DamageCharacter)
		{
			GoldDropRate += DamageCharacter->GetFriendEnhanceRate(btl::EnhanceType_GoldDropRateUp);
		}

		if (InType == btl::DropItemType_Strike)
		{
			GoldDropRate *= btl::BalanceAccess::GetStrikeGoldDropRate();
		}

		DropGold = mm::Math::Trunc(Gold * GoldDropRate);

		if (DropGold != 0)
		{
			DropGoldGoldCount = BTL_Grow_GoldDivide(DataAcc.GetLevel());

			if (EnemyData)
			{
				DropGoldGoldCount += RSC_En_GoldDivideRev(EnemyData->ResourceId);
			}

			if (IsNamed())
			{
				float GoldCount = DropGoldGoldCount * btl::BalanceAccess::GetNamedGoldDropRate();

				DropGoldGoldCount = mm::Math::Trunc(GoldCount);

				if (mm::Math::Frac(GoldCount) >= 0.3f)
				{
					DropGoldGoldCount++;
				}
			}
		}

		if (DropGold != 0)
		{
			DropGoldGoldCount = mm::Math::Clamp(DropGoldGoldCount, 1, DropGold);
		}
	}

	mm::InlineVector<uint32, 20> DropItemIds;

	if (bDropItem)
	{
		float ItemDropRate = BonusDropRate;

		ItemDropRate += mm::Math::Clamp(1.0f + (GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_ItemDropRate] / 100.0f), 1.0f, 2.0f);

		if (DamageCharacter)
		{
			ItemDropRate += DamageCharacter->GetFriendEnhanceRate(btl::EnhanceType_ItemDropRateUp);
		}

		ItemDropRate += SatisfyEnhanceCondition(btl::EnhanceType_SelfItemDropRateUp);

		if (InType == btl::DropItemType_Strike)
		{
			ItemDropRate *= btl::BalanceAccess::GetStrikeItemDropRate();
		}

		bool bDropCrystal = btl::Utility::IsSatisfyCondition(btl::ConditionType_DropCrystal);
		bool bDropEmptyOrb = btl::Utility::IsSatisfyCondition(btl::ConditionType_DropEmptyOrb);
		bool bAwakening = btl::BattleGlobal::IsAwakening();
		bool bDefeat = mm::OneOf(InType, btl::DropItemType_Dead, btl::DropItemType_FallOut);
		bool bFirstDefeat = bDefeat and GfDataEnemyBook::GetDefeatCount(ObjId) == 0;

		for (uint32 i = 0; i < 2; ++i)
		{
			uint32 DropTableId;
			float TableDropRate = 1.0f;

			if (i == 0)
			{
				DropTableId = EnemyData->DropTableId;
			}
			else
			{
				if (not bDropCrystal)
				{
					continue;
				}

				DropTableId = EnemyData->CrystalDropTableId;

				uint32 Luck = 0;

				btl::CharacterManager::ForEachCharacter(
					ObjHandle,
					btl::CharacterListMode_Foe,
					btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
					[&](btl::Character* IterCharacter)
				{
					Luck += IterCharacter->GetParameter()->GetLuck();

					return false;
				});

				if (Luck != 0)
				{
					TableDropRate = mm::Math::Max(((mm::Math::Sqrt(Luck) * 2.0f) / 100.0f) + 0.85f, 1.0f);
				}
			}

			if (not DropTableId)
			{
				continue;
			}

			struct DropCandidate
			{
				uint32 ItemId;
				float Probability;
			};

			mm::InlineVector<DropCandidate, 8> Candidates;

			for (uint32 j = 0; j < BTL_EnDropItem_ItemID_COUNT; ++j)
			{
				uint32 ItemId = BTL_EnDropItem_ItemID(DropTableId, j);

				if (not ItemId)
				{
					break;
				}

				if (i == 0 and not bDropEmptyOrb and GfDataItem::GetItemType(ItemId) == GfItemType_EmptyOrb)
				{
					continue;
				}

				DropCandidate& Candidate = Candidates.Add();

				Candidate.ItemId = ItemId;

				if (bFirstDefeat and BTL_EnDropItem_FirstNamed(DropTableId, j))
				{
					Candidate.Probability = -1.0f;
				}
				else
				{
					Candidate.Probability = BTL_EnDropItem_DropProb(DropTableId, j) / 1000.0f;
				}

				if (Candidates.IsFull())
				{
					break;
				}
			}

			uint32 LimitCount = BTL_EnDropItem_LimitNum(DropTableId);
			bool bOverLimit = LimitCount != 0 and Candidates.GetSize() > LimitCount;
			bool bRandomOrder = false;

			if (bOverLimit)
			{
				bRandomOrder = BTL_EnDropItem_SelectType(DropTableId) == 1;
			}

			for (uint32 j = 0; j < Candidates.GetSize(); ++j)
			{
				const DropCandidate& Candidate = Candidates[j];

				if (bRandomOrder)
				{
					uint32 Remaining = Candidates.GetSize() - j;

					if (Remaining > 1)
					{
						uint32 SwapIndex = mm::ThreadRand::IntExc(Remaining);

						if (SwapIndex != 0)
						{
							mm::Swap(Candidates[j], Candidates[j + SwapIndex]);
						}
					}
				}

				if (Candidate.Probability >= 0.0f)
				{
					float DropRate = Candidate.Probability * TableDropRate * ItemDropRate;

					if (bAwakening)
					{
						DropRate = mm::Math::Min(DropRate * 1.5f, (DropRate + 1.0f) * 0.5f);
					}

					if (DropRate < mm::ThreadRand::Float())
					{
						continue;
					}
				}

				DropItemIds.Add(Candidate.ItemId);

				if (DropItemIds.IsFull())
				{
					break;
				}

				if (LimitCount != 0 and DropItemIds.GetSize() >= LimitCount)
				{
					break;
				}
			}
		}

		if (not DropItemIds.IsFull() and EnemyData->QuestDropTableId)
		{
			for (uint32 i = 0; i < BTL_EnDropQuest_ItemID_COUNT; ++i)
			{
				uint32 ItemId = BTL_EnDropQuest_ItemID(EnemyData->QuestDropTableId, i);

				if (not ItemId)
				{
					break;
				}

				uint32 ConditionId = BTL_EnDropQuest_GetConditon(EnemyData->QuestDropTableId, i);

				if (ConditionId and not GfGameCondition::IsCondition(ConditionId))
				{
					continue;
				}

				float DropRate = BTL_EnDropQuest_DropProb(EnemyData->QuestDropTableId, i) * ItemDropRate;

				if (bAwakening)
				{
					DropRate = mm::Math::Min(DropRate * 1.5f, (DropRate + 1.0f) * 0.5f);
				}

				if (DropRate < mm::ThreadRand::Float())
				{
					continue;
				}

				DropItemIds.Add(ItemId);

				if (DropItemIds.IsFull())
				{
					break;
				}
			}
		}
	}

	uint32 DropEtherCube = 0;
	uint32 DropEtherCubeCount = 0;

	if (bDropEtherCube)
	{
		if (InType == btl::DropItemType_EtherCube)
		{
			DropEtherCube = BTL_ChBtlScore_Cube(InScoreType);
			DropEtherCubeCount = BTL_ChBtlScore_CubeDiv(InScoreType);
		}
		else
		{
			if (uint32 DeadEtherCube = Parameter->GetChallengeEtherCube())
			{
				DropEtherCube = mm::Math::Trunc(mm::Math::FNext(DeadEtherCube * mm::Math::FNext(btl::BattleChallengeManager::GetEtherCubeDropRate())));

				if (IsPlayer())
				{
					DropEtherCubeCount = mm::Math::Clamp(DropEtherCube / 2, 1, 3);
				}
				else
				{
					DropEtherCubeCount = BTL_Grow_GoldDivide(DataAcc.GetLevel());

					if (EnemyData)
					{
						DropEtherCubeCount += RSC_En_GoldDivideRev(EnemyData->ResourceId);
					}

					if (IsNamed())
					{
						float EtherCubeCount = DropEtherCubeCount * btl::BalanceAccess::GetNamedGoldDropRate();

						DropEtherCubeCount = mm::Math::Trunc(EtherCubeCount);

						if (mm::Math::Frac(EtherCubeCount) >= 0.3f)
						{
							DropEtherCubeCount++;
						}
					}
				}
			}
		}

		if (DropEtherCube != 0)
		{
			DropEtherCubeCount = mm::Math::Clamp(DropEtherCubeCount, 1, DropEtherCube);
		}
	}

	uint32 DropAllCount = DropItemIds.GetSize();

	if (DropGold != 0)
	{
		DropAllCount++;
	}

	if (DropEtherCube != 0)
	{
		DropAllCount++;
	}

	if (DropAllCount == 0)
	{
		return;
	}

	uint32 DropParamIndex = 0;

	if (Parameter->IsInvalidWarp())
	{
		DropParamIndex = 3;
	}
	else
	{
		switch (Parameter->GetSize())
		{
			case GfCharSize_S:
				DropParamIndex = 0;
				break;
			case GfCharSize_M:
				DropParamIndex = 1;
				break;
			default:
				DropParamIndex = 2;
				break;
		}
	}

	mm::Vec3 DropPosition = GetCenterPosition();
	float DropRotation = 0.0f;
	float DropAngle = 0.0f;
	bool bDropFront = false;

	if (InType != btl::DropItemType_EtherCube and EnemyData and CHR_EnArrange_DropFront(EnemyData->ArrangeId))
	{
		if (btl::Character* PartyLeaderCharacter = btl::CharacterManager::GetCharacter(btl::BattleGlobal::GetPartyLeaderObjHandle()))
		{
			mm::Vec3 PartyLeaderDirection;

			if (btl::Utility::CalcDirectionXZ(Position, PartyLeaderCharacter->Position, PartyLeaderDirection))
			{
				DropRotation = btl::Utility::CalcYaw(PartyLeaderDirection);
				bDropFront = true;
			}
		}
	}

	if (not bDropFront)
	{
		DropRotation = mm::ThreadRand::Float(-MM_PI, MM_PI);

		if (DropAllCount < 2)
		{
			DropAngle = MM_PI;
		}
		else
		{
			DropAngle = mm::Math::Min(mm::Math::Max(mm::ThreadRand::Float(MM_PI), DropAllCount * mm::Math::DegToRad(30.0f)), MM_PI);
		}
	}

	if (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsResult())
	{
		btl::ChainAttackManager::AddDropData(
			ObjHandle,
			DropGold,
			DropGoldGoldCount,
			DropItemIds.GetData(),
			DropItemIds.GetSize(),
			DropEtherCube,
			DropEtherCubeCount,
			DropParamIndex,
			DropPosition,
			DropRotation,
			DropAngle);
	}
	else
	{
		GfDropItemEmitParams DropEmitParams;

		DropEmitParams.Position = DropPosition;
		DropEmitParams.Rotation = DropRotation;
		DropEmitParams.Angle = DropAngle;
		DropEmitParams.ParamIndex = DropParamIndex;
		DropEmitParams.ItemInfos.Initialize(fw::Mem_Proc, DropAllCount);

		if (DropGold != 0)
		{
			GfDropItemInfo& DropItemInfo = DropEmitParams.ItemInfos.Add();

			DropItemInfo.PopCount = DropGoldGoldCount;
			DropItemInfo.Gold = DropGold;
		}

		for (uint32 i = 0; i < DropItemIds.GetSize(); ++i)
		{
			GfDropItemInfo& DropItemInfo = DropEmitParams.ItemInfos.Add();

			DropItemInfo.PopCount = 1;
			DropItemInfo.ItemId = DropItemIds[i];
			DropItemInfo.ItemChance = 100;
		}

		if (DropEtherCube != 0)
		{
			GfDropItemInfo& DropItemInfo = DropEmitParams.ItemInfos.Add();

			DropItemInfo.PopCount = DropEtherCubeCount;
			DropItemInfo.EtherCube = DropEtherCube;

			btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeEtherCube);
		}

		GfFieldObjDropItem::EmitDropItems(DropEmitParams);
	}
}

void btl::Character::DropHealPotion(btl::DropHealPotionType InType)
{
	if (IsPlayer())
	{
		return;
	}

	const GfEnemyData* EnemyData = GfDataObjAcc(ObjHandle).GetEnemyData();

	if (not EnemyData or not EnemyData->HealPotionDropId)
	{
		return;
	}

	if (InType == btl::DropHealPotionType_Dead and not btl::CharacterManager::IsExistBattleEnemy(nullptr, ObjHandle))
	{
		return;
	}

	uint32 DropId = EnemyData->HealPotionDropId;

	switch (InType)
	{
		case btl::DropHealPotionType_Dead:
			DropHealPotion(BTL_Drop_Heal_RatioDeath(DropId) / 100.0f, BTL_Drop_Heal_PotNumMin1(DropId), BTL_Drop_Heal_PotNumMax1(DropId), BTL_Drop_Heal_PotLvMin1(DropId), BTL_Drop_Heal_PotLvMax1(DropId));
			break;
		case btl::DropHealPotionType_Down:
			DropHealPotion(BTL_Drop_Heal_RatioStumbled(DropId) / 100.0f, BTL_Drop_Heal_PotNumMin2(DropId), BTL_Drop_Heal_PotNumMax2(DropId), BTL_Drop_Heal_PotLvMin2(DropId), BTL_Drop_Heal_PotLvMax2(DropId));
			break;
		case btl::DropHealPotionType_Rising:
			DropHealPotion(BTL_Drop_Heal_RatioLaunch(DropId) / 100.0f, BTL_Drop_Heal_PotNumMin3(DropId), BTL_Drop_Heal_PotNumMax3(DropId), BTL_Drop_Heal_PotLvMin3(DropId), BTL_Drop_Heal_PotLvMax3(DropId));
			break;
		case btl::DropHealPotionType_Strike:
			DropHealPotion(BTL_Drop_Heal_RatioStrike(DropId) / 100.0f, BTL_Drop_Heal_PotNumMin4(DropId), BTL_Drop_Heal_PotNumMax4(DropId), BTL_Drop_Heal_PotLvMin4(DropId), BTL_Drop_Heal_PotLvMax4(DropId));
			break;
	}
}

void btl::Character::DropHealPotion(float InRatio, uint32 InCountMin, uint32 InCountMax, uint32 InLevelMin, uint32 InLevelMax, uint32 InFallbackCount)
{
	float Ratio = InRatio;

	if (btl::BattleGlobal::IsAwakening())
	{
		Ratio = mm::Math::Min(InRatio * 1.5f, (InRatio + 1.0f) * 0.5f);
	}

	uint32 Count = InFallbackCount;

	if (Ratio >= 1.0f or (Ratio > 0.0f and mm::ThreadRand::Float() <= Ratio))
	{
		Count = mm::ThreadRand::Int(InCountMin, InCountMax);
	}

	if (Count == 0)
	{
		return;
	}

	uint32 ParamIndex = 0;

	if (Parameter->IsInvalidWarp())
	{
		ParamIndex = 3;
	}
	else
	{
		switch (Parameter->GetSize())
		{
			case GfCharSize_S:
				ParamIndex = 0;
				break;
			case GfCharSize_M:
				ParamIndex = 1;
				break;
			default:
				ParamIndex = 2;
				break;
		}
	}

	mm::Vec3 DropPosition = GetCenterPosition();
	float DropRotation = 0.0f;
	float DropAngle = MM_PI;

	if (not IsPlayer())
	{
		bool bDropFront = false;
		const GfEnemyData* EnemyData = GfDataObjAcc(ObjHandle).GetEnemyData();

		if (EnemyData and CHR_EnArrange_DropFront(EnemyData->ArrangeId))
		{
			if (btl::Character* PartyLeaderCharacter = btl::CharacterManager::GetCharacter(btl::BattleGlobal::GetPartyLeaderObjHandle()))
			{
				mm::Vec3 PartyLeaderDirection;

				if (btl::Utility::CalcDirectionXZ(Position, PartyLeaderCharacter->Position, PartyLeaderDirection))
				{
					DropRotation = btl::Utility::CalcYaw(PartyLeaderDirection);
					DropAngle = 0.0f;
					bDropFront = true;
				}
			}
		}

		if (not bDropFront)
		{
			DropRotation = mm::ThreadRand::Float(-MM_PI, MM_PI);

			if (Count > 1)
			{
				DropAngle = mm::Math::Min(mm::Math::Max(mm::ThreadRand::Float(MM_PI), Count * mm::Math::DegToRad(30.0f)), MM_PI);
			}
		}
	}

	if (btl::ChainAttackManager::IsProc(false) and not btl::ChainAttackManager::IsResult())
	{
		btl::ChainAttackManager::AddDropHealPotionData(ObjHandle, Count, InLevelMin, InLevelMax, ParamIndex, DropPosition, DropRotation, DropAngle);
	}
	else
	{
		GfDropItemEmitParams EmitParams;

		EmitParams.Position = DropPosition;
		EmitParams.Rotation = DropRotation;
		EmitParams.Angle = DropAngle;
		EmitParams.ParamIndex = ParamIndex;
		EmitParams.ItemInfos.Initialize(fw::Mem_Proc, Count);

		for (uint32 i = 0; i < Count; ++i)
		{
			uint32 Level = mm::ThreadRand::Int(InLevelMin, InLevelMax);
			GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

			ItemInfo.PopCount = 1;
			ItemInfo.ItemId = GfHealPotionItemId_START + Level - 1;
			ItemInfo.ExtraLife = btl::BattleGlobal::GetHealPotionExtraDuration();
		}

		GfFieldObjDropItem::EmitDropItems(EmitParams);

		btl::CharacterManager::ForEachCharacter(
			btl::BattleGlobal::GetPartyLeaderObjHandle(),
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
			[](btl::Character* IterCharacter)
		{
			IterCharacter->PlayCustomVoice(btl::CustomVoiceType_DropHealPotion);

			return false;
		});

		btl::BattleGlobal::Tutorial(btl::TutorialType_HealPotionDrop);
	}
}

GfObjHandle btl::Character::GetNearHealPotionPosition(mm::Vec3& OutPosition, float InDistance) const
{
	GfObjHandle BestObjHandle;
	float BestDistance = FLT_MAX;

	for (GfObjHandle IterObjHandle : *GfGameObjManager::GetObjList(GfObjType_FieldObj))
	{
		GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(IterObjHandle);
		mm::Vec3 ItemPosition;

		if (ObjSetup->ItemType == GfItemType_HealPotion and btl::Utility::GetObjectPosition(IterObjHandle, ItemPosition))
		{
			float Distance = mm::Vec3::DistanceSqr(Position, ItemPosition);

			if (Distance < BestDistance and (InDistance < 0.0f or Distance <= mm::Math::Sqr(InDistance)))
			{
				BestDistance = Distance;
				BestObjHandle = IterObjHandle;

				OutPosition = ItemPosition;
			}
		}
	}

	return BestObjHandle;
}

void btl::Character::SetFightCombo(btl::FightComboType InFightComboType, btl::CharacterHandle InAttackerHandle, bool bInSetReaction, btl::ReactionResistType InResistType, const mm::Vec3* InPosition, btl::AttackHandle InAttackHandle)
{
	if (not IsForward())
	{
		return;
	}

	if (btl::ChainAttackManager::IsProc(true))
	{
		return;
	}

	if (InFightComboType == btl::FightComboType_None)
	{
		Parameter->ClearFightCombo();

		return;
	}

	if (bInSetReaction)
	{
		InResistType = btl::ReactionResistType_None;

		btl::ReactionType ReactionType = (btl::ReactionType)BTL_FightCombo_Reaction(InFightComboType);
		uint32 ReactionLevel = BTL_FightCombo_ReactionLv(InFightComboType);

		if (ReactionType != btl::ReactionType_None and ReactionLevel != 0)
		{
			btl::ReactionFightComboData FightComboData;

			FightComboData.FightComboType = InFightComboType;
			FightComboData.AttackerHandle = InAttackerHandle;
			FightComboData.AttackHandle = InAttackHandle;

			if (not SetReaction(ReactionType, ReactionLevel, nullptr, true, &InResistType, &FightComboData, true))
			{
				if (InResistType == btl::ReactionResistType_None)
				{
					return;
				}
			}
		}
		else
		{
			Parameter->SetFightCombo(InFightComboType, InAttackerHandle, InAttackHandle);

			return;
		}
	}
	else
	{
		if (InResistType == btl::ReactionResistType_None)
		{
			Parameter->SetFightCombo(InFightComboType, InAttackerHandle, InAttackHandle);
		}
	}

	if (not IsDead())
	{
		if (uint32 NameTextId = BTL_FightCombo_Name(InFightComboType))
		{
			GfMenuObjBuffOpenParams OpenParams;

			OpenParams.Type = GfMenuObjBuffType_Combo;
			OpenParams.TextSheet = btl_fightcombo_ms;
			OpenParams.TextId = NameTextId;

			if (InResistType == btl::ReactionResistType_Resist)
			{
				OpenParams.bResist = true;
			}
			else if (InResistType == btl::ReactionResistType_Nullify)
			{
				OpenParams.bNullify = true;
			}

			if (InPosition)
			{
				OpenParams.Position = *InPosition;
			}
			else
			{
				OpenParams.Position = GetCenterPosition();
			}

			GfMenuObjBuff::Open(OpenParams);
		}
	}
}

btl::FightComboType btl::Character::CheckFightCombo(GfObjHandle InTargetObjHandle, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::ReactionResistType& OutResistType)
{
	OutResistType = btl::ReactionResistType_None;

	if (btl::SpAttackManager::IsRegister(InTargetObjHandle))
	{
		return btl::FightComboType_None;
	}

	if (InArtsData.GetFightCombo() == btl::FightComboType_None)
	{
		return btl::FightComboType_None;
	}

	btl::FightComboType FightComboType = btl::FightComboType_None;

	switch (InArtsData.GetTimingEffect(InTimingIndex))
	{
		case btl::ArtsTimingEffectType_Break:
			FightComboType = btl::FightComboType_Break;
			break;
		case btl::ArtsTimingEffectType_Down:
			FightComboType = btl::FightComboType_Down;
			break;
		case btl::ArtsTimingEffectType_Rising:
			FightComboType = btl::FightComboType_Rising;
			break;
		case btl::ArtsTimingEffectType_Smash:
			FightComboType = btl::FightComboType_Smash;
			break;
	}

	if (FightComboType == btl::FightComboType_None)
	{
		return btl::FightComboType_None;
	}

	if (not CheckFightCombo(InTargetObjHandle, FightComboType, InArtsData.IsAlwaysFightCombo(), OutResistType))
	{
		return btl::FightComboType_None;
	}

	return FightComboType;
}

bool btl::Character::CheckFightCombo(GfObjHandle InTargetObjHandle, btl::FightComboType InFightComboType, bool bInForce, btl::ReactionResistType& OutResistType)
{
	if (btl::ChainAttackManager::IsProc(true))
	{
		return false;
	}

	btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(InTargetObjHandle);

	if (not bInForce)
	{
		if (SatisfyEnhanceCondition(btl::EnhanceType_FightComboIgnorePrereq) <= 0.0f)
		{
			if (BTL_FightCombo_PreCombo(InFightComboType) != TargetCharacter->GetFightComboType())
			{
				return false;
			}
		}
	}

	btl::ReactionType ReactionType = (btl::ReactionType)BTL_FightCombo_Reaction(InFightComboType);

	if (ReactionType != btl::ReactionType_None)
	{
		OutResistType = TargetCharacter->CheckResistReaction(ReactionType, this, true);
	}
	else
	{
		OutResistType = btl::ReactionResistType_None;
	}

	return true;
}

bool btl::Character::SetReaction(btl::ReactionType InReactionType, uint32 InLevel, btl::Character* InSourceCharacter, bool bInCanPrevent, btl::ReactionResistType* OutResistType, const btl::ReactionFightComboData* InReactionData, bool bInDispUI)
{
	if (OutResistType)
	{
		*OutResistType = btl::ReactionResistType_None;
	}

	if (not IsBattle())
	{
		return false;
	}

	if (InReactionType == btl::ReactionType_None)
	{
		return false;
	}

	if (InLevel == 0)
	{
		return false;
	}

	if (not IsForward())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (not IsPriorityReaction(InReactionType, ActionReactionType))
	{
		return false;
	}

	if (IsPlayer() and InReactionType == btl::ReactionType_Blow and btl::DataManager::GetElementalEffectType() == btl::ElementalEffectType_SealBlow)
	{
		if (InSourceCharacter)
		{
			InSourceCharacter->DispElementalEffectUI(btl::ElementalEffectType_SealBlow);
		}

		return false;
	}

	btl::ReactionResistType ResistType = CheckResistReaction(InReactionType, InSourceCharacter, bInCanPrevent);

	if (OutResistType)
	{
		*OutResistType = ResistType;
	}

	if (ResistType == btl::ReactionResistType_None and IsBattle())
	{
		if (InReactionData)
		{
			Parameter->SetFightCombo(InReactionData->FightComboType, InReactionData->AttackerHandle, InReactionData->AttackHandle);
		}

		if (mm::OneOf(InReactionType, btl::ReactionType_Knockback, btl::ReactionType_Blow))
		{
			if (InSourceCharacter)
			{
				TurnToObject(InSourceCharacter->ObjHandle, false, false);
			}
		}

		if (InReactionType != btl::ReactionType_Break)
		{
			float BlowStrengthHorz;
			float BlowStrengthVert;

			if (GetReactionBlowParam(InReactionType, InLevel, BlowStrengthHorz, BlowStrengthVert))
			{
				SetBlow(mm::Vec3(-TurnDirection.X, TurnDirection.Y, -TurnDirection.Z), BlowStrengthHorz, BlowStrengthVert);
			}
		}

		btl::ActionType ActionType;

		switch (InReactionType)
		{
			case btl::ReactionType_Break:
				ActionType = btl::ActionType_Break;
				break;
			case btl::ReactionType_Knockback:
				ActionType = btl::ActionType_Knockback;
				break;
			default:
				ActionType = btl::ActionType_Down;
				break;
		}

		SetAction(ActionType, true, BTL_ACTION_PARAM_REACT(InReactionType, InLevel));
		SetBladeSupportCondition(btl::BuffType_NullifyReaction);

		if (InReactionType == btl::ReactionType_Down)
		{
			DropHealPotion(btl::DropHealPotionType_Down);
		}
		else if (InReactionType == btl::ReactionType_Rising)
		{
			DropHealPotion(btl::DropHealPotionType_Rising);
		}

		NotifyTalkTrigger(btl::TalkTriggerType_SufferReaction, InReactionType);

		if (btl::BattleChallengeManager::IsProc())
		{
			if (not InSourceCharacter and InReactionData)
			{
				InSourceCharacter = btl::CharacterManager::GetCharacter(InReactionData->AttackerHandle);
			}

			if (InSourceCharacter and not IsPlayer() and InSourceCharacter->IsPlayer())
			{
				btl::BattleChallengeScoreType ScoreType = btl::BattleChallengeScoreType_None;

				switch (InReactionType)
				{
					case btl::ReactionType_Break:
						ScoreType = btl::BattleChallengeScoreType_Break;
						break;
					case btl::ReactionType_Down:
						ScoreType = btl::BattleChallengeScoreType_Down;
						break;
					case btl::ReactionType_Rising:
						ScoreType = btl::BattleChallengeScoreType_Rising;
						break;
					case btl::ReactionType_Smash:
						ScoreType = btl::BattleChallengeScoreType_Smash;
						break;
				}

				if (ScoreType != btl::BattleChallengeScoreType_None)
				{
					btl::BattleChallengeManager::AddScore(ScoreType, this);
				}
			}
		}
	}

	if (bInDispUI)
	{
		DispReactionUI(InReactionType, ResistType, nullptr);
	}

	return ResistType == btl::ReactionResistType_None;
}

bool btl::Character::IsPriorityReaction(btl::ReactionType InReactionType, btl::ReactionType InPrevReactionType)
{
	if (InPrevReactionType == InReactionType)
	{
		return mm::OneOf(InReactionType, btl::ReactionType_Knockback, btl::ReactionType_Blow);
	}

	uint8 PrevPriority = 0;
	uint8 NewPriority = 0;

	if (InPrevReactionType != btl::ReactionType_None)
	{
		PrevPriority = BTL_Reaction_Priority(InPrevReactionType);
	}

	if (InReactionType != btl::ReactionType_None)
	{
		NewPriority = BTL_Reaction_Priority(InReactionType);
	}

	return NewPriority >= PrevPriority;
}

bool btl::Character::IsEnableCancelReaction()
{
	if (IsBlade())
	{
		return false;
	}

	if (not IsPlayer())
	{
		if (not IsDriver() or GetDriverType() != GfDriverType_Unique)
		{
			return false;
		}
	}

	return BladeActionType != btl::BladeActionType_Arts and BladeActionType != btl::BladeActionType_Change;
}

void btl::Character::SetSuperArmorTime(float InTime)
{
	SuperArmorRemaining = mm::Math::Max(SuperArmorRemaining, InTime);
}

bool btl::Character::IsSuperArmor(uint32 InLevel) const
{
	if (IsNoDamage(false) or SuperArmorRemaining > 0.0f or btl::SpAttackManager::IsRegister(ObjHandle))
	{
		return true;
	}

	if (IsPlayer())
	{
		if (btl::ChainAttackManager::IsProc(false) or IsAwakening())
		{
			return true;
		}

		if (Action == btl::ActionType_OCG and not btl::BattleGlobal::IsOCG())
		{
			return true;
		}
	}

	btl::ArtsEffectType ArtsEffect = Parameter->GetArtsEffect();

	if (mm::OneOf(ArtsEffect, btl::ArtsEffectType_SuperArmor, btl::ArtsEffectType_Guard))
	{
		return true;
	}

	if (Parameter->IsMindEye() or Action == btl::ActionType_MindEye)
	{
		return true;
	}

	uint32 SuperArmorLevel = Parameter->GetSuperArmorLevel();

	if (SuperArmorLevel != 0 and SuperArmorLevel >= InLevel)
	{
		return true;
	}

	return false;
}

btl::ReactionResistType btl::Character::CheckResistReaction(btl::ReactionType InReactionType, btl::Character* InSourceCharacter, bool bInCanPrevent)
{
	uint32 NullifySuperArmorLevel;

	if (mm::OneOf(InReactionType, btl::ReactionType_Knockback, btl::ReactionType_Blow))
	{
		NullifySuperArmorLevel = 1;
	}
	else
	{
		NullifySuperArmorLevel = 2;
	}

	if (IsSuperArmor(NullifySuperArmorLevel))
	{
		return btl::ReactionResistType_Nullify;
	}

	if (Parameter->GetInvalidReactionBitmap().Test(InReactionType))
	{
		return btl::ReactionResistType_Nullify;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return btl::ReactionResistType_Nullify;
	}

	if (IsBuff(btl::BuffType_NullifyReaction))
	{
		ClearBuff(btl::BuffType_NullifyReaction);

		return btl::ReactionResistType_Nullify;
	}

	if (not bInCanPrevent)
	{
		return btl::ReactionResistType_None;
	}

	if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_PreventReaction))
	{
		return btl::ReactionResistType_Resist;
	}

	if (not InSourceCharacter)
	{
		return btl::ReactionResistType_None;
	}

	float ReactionRate = 1.0f;

	if (Parameter->GetResistReactionBitmap().Test(InReactionType))
	{
		ReactionRate = btl::BalanceAccess::GetResistReactionRate();

		if (not IsPlayer())
		{
			if (InReactionType == btl::ReactionType_Break and btl::BattleGlobal::IsDifficultyAngryBuff() and IsAngry())
			{
				ReactionRate -= btl::BalanceAccess::GetAngryBreakResistRate();
			}

			if ((IsBossOrNamed() or btl::BattleChallengeManager::IsProc())
				and Action == btl::ActionType_Arts
				and not AttackFlags.Test(btl::AttackFlag_ArtsDamageTiming))
			{
				ReactionRate *= btl::BattleGlobal::GetDifficultyBossReactionRate();
			}
		}
	}

	if (not IsPlayer() and btl::BattleGlobal::IsOCG())
	{
		ReactionRate += btl::BattleGlobal::GetOCGResistRate();
	}

	ReactionRate += mm::Math::Sqrt(InSourceCharacter->Parameter->GetLuck()) / 100.0f;

	if (not IsPlayer() or IsBattle())
	{
		ReactionRate -= mm::Math::Sqrt(Parameter->GetLuck()) / 100.0f;
	}

	if (InSourceCharacter->IsPlayer())
	{
		int32 SizeDiff = (int32)InSourceCharacter->Parameter->GetSize() - (int32)Parameter->GetSize();

		if (SizeDiff != 0)
		{
			float SizeRate = 0.0f;

			if (mm::OneOf(InReactionType, btl::ReactionType_Knockback, btl::ReactionType_Blow))
			{
				SizeRate = 0.1f;
			}
			else if (InReactionType == btl::ReactionType_Break and not btl::BattleGlobal::IsDifficultyEasy())
			{
				SizeRate = btl::BattleGlobal::GetDifficultyEnemyPower() * 0.02f;
			}

			ReactionRate += SizeDiff * SizeRate;
		}

		uint32 Level = Parameter->GetLevel();

		if (not Parameter->IsEnableLevelDiffDamage())
		{
			if (btl::BattleGlobal::IsDifficultyEasyOrNormal() and not btl::BattleChallengeManager::IsProc())
			{
				Level = 0;
			}
			else if (Level >= GF_DRIVER_LEVEL_MAX)
			{
				Level = GF_DRIVER_LEVEL_MAX;
			}
		}

		uint32 SourceLevel = InSourceCharacter->Parameter->GetLevel();

		if (Level > SourceLevel)
		{
			uint32 LevelDiff = Level - SourceLevel;
			uint32 RevId = mm::Math::Clamp(LevelDiff, BTL_Lv_Rev->GetFirstRowId(), BTL_Lv_Rev->GetLastRowId());

			ReactionRate -= BTL_Lv_Rev_ReactRevHigh(RevId) / 100.0f;
		}
	}

	switch (InReactionType)
	{
		case btl::ReactionType_Break:
			ReactionRate += InSourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_EnemyBreakResistDown);
			break;
		case btl::ReactionType_Down:
			ReactionRate += InSourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_EnemyDownResistDown);
			break;
		case btl::ReactionType_Rising:
			ReactionRate += InSourceCharacter->SatisfyEnhanceCondition(btl::EnhanceType_EnemyRisingResistDown);
			break;
	}

	switch (InReactionType)
	{
		case btl::ReactionType_Knockback:
			ReactionRate -= SatisfyEnhanceCondition(btl::EnhanceType_KnockbackResistUp);
			break;
		case btl::ReactionType_Blow:
			ReactionRate -= SatisfyEnhanceCondition(btl::EnhanceType_BlowResistUp);
			break;
		case btl::ReactionType_Break:
			ReactionRate -= SatisfyEnhanceCondition(btl::EnhanceType_BreakResistUp);
			break;
		case btl::ReactionType_Down:
			ReactionRate -= SatisfyEnhanceCondition(btl::EnhanceType_DownResistUp);
			break;
		case btl::ReactionType_Rising:
			ReactionRate -= SatisfyEnhanceCondition(btl::EnhanceType_RisingResistUp);
			break;
		case btl::ReactionType_Smash:
			ReactionRate -= SatisfyEnhanceCondition(btl::EnhanceType_SmashResistUp);
			break;
	}

	if (IsBuff(btl::BuffType_ResistanceDown))
	{
		ReactionRate += GetBuffEffect(btl::BuffType_ResistanceDown) / 100.0f;
	}

	if (mm::OneOf(InReactionType, btl::ReactionType_Break, btl::ReactionType_Down, btl::ReactionType_Rising, btl::ReactionType_Smash))
	{
		if (InSourceCharacter->IsAwakeningParty())
		{
			ReactionRate += 0.5f;
		}
	}

	if (ReactionRate >= mm::ThreadRand::Float())
	{
		return btl::ReactionResistType_None;
	}

	return btl::ReactionResistType_Resist;
}

btl::ReactionType btl::Character::GetReactionType() const
{
	return ActionReactionType;
}

bool btl::Character::GetReactionBlowParam(btl::ReactionType InReactionType, uint32 InLevel, float& OutStrengthHorz, float& OutStrengthVert)
{
	switch (InReactionType)
	{
		case btl::ReactionType_Knockback:
			OutStrengthHorz = 0.3f;
			OutStrengthVert = 0.6f;
			break;
		case btl::ReactionType_Blow:
			OutStrengthHorz = 0.1f;
			OutStrengthVert = 4.5f;
			break;
		case btl::ReactionType_Down:
			OutStrengthHorz = 0.0f;
			OutStrengthVert = 1.05f;
			break;
		case btl::ReactionType_Rising:
			OutStrengthHorz = 0.0f;
			OutStrengthVert = 6.0f;
			break;
		case btl::ReactionType_Smash:
			OutStrengthHorz = 0.0f;
			OutStrengthVert = -9.0f;
			break;
		default:
			OutStrengthHorz = 0.0f;
			OutStrengthVert = 0.0f;
			return false;
	}

	uint32 PowerLevel = 0;

	switch (Parameter->GetSize())
	{
		case GfCharSize_S:
			PowerLevel = BTL_Reaction_PowLv_S(InReactionType, InLevel);
			break;
		case GfCharSize_M:
			PowerLevel = BTL_Reaction_PowLv_M(InReactionType, InLevel);
			break;
		case GfCharSize_L:
			PowerLevel = BTL_Reaction_PowLv_L(InReactionType, InLevel);
			break;
		case GfCharSize_LL:
			PowerLevel = BTL_Reaction_PowLv_LL(InReactionType, InLevel);
			break;
	}

	if (PowerLevel)
	{
		OutStrengthHorz *= PowerLevel / 100.0f;
		OutStrengthVert *= PowerLevel / 100.0f;
	}

	return true;
}

void btl::Character::SetBlow(const mm::Vec3& InDirection, float InStrengthHorz, float InStrengthVert, float InBounceForce)
{
	mm::Vec3 BlowForce;
	mm::Vec3 DirectionXZ = mm::Vec3::NormalizeXZ(InDirection);

	BlowForce.X = DirectionXZ.X * InStrengthHorz;
	BlowForce.Z = DirectionXZ.Z * InStrengthHorz;

	bool bLandingBounce = false;

	if (InStrengthVert != 0.0f)
	{
		float LandHeight = GetLandHeight();
		float HeightDiff = Position.Y - LandHeight;
		float Force;

		if (HeightDiff < 2.7f)
		{
			Force = 1.0f;
		}
		else if (HeightDiff >= 10.0f)
		{
			Force = 0.1f;
		}
		else
		{
			Force = mm::Math::Lerp(1.0f, 0.125f, mm::Math::Alpha(Position.Y - LandHeight, 2.7f, 10.0f)) * 0.9f;
		}

		BlowForce.Y = Force * InStrengthVert;

		if (BlowForce.Y < 0.0f)
		{
			bLandingBounce = Flags.Test(btl::CharacterFlag_Landing);
		}
	}
	else
	{
		BlowForce.Y = InDirection.Y;
	}

	if (BlowForce.Y > 0.0f)
	{
		BlowForce.Y = mm::Math::Max(BlowForce.Y, ExternalForce.Y);
	}
	else
	{
		BlowForce.Y = mm::Math::Min(BlowForce.Y, ExternalForce.Y);
	}

	ExternalForce = BlowForce;

	if (InBounceForce >= 0.0f)
	{
		BounceForce = InBounceForce;
	}
	else
	{
		BounceForce = DEFAULT_BOUNCE_FORCE;
	}

	Flags.Clear(btl::CharacterFlag_Bounce);

	if (bLandingBounce)
	{
		LandingProc(true, true);
	}

	if (BlowForce.Y > 0.0f)
	{
		float ThresholdHeight = GetLandHeight() + btl::BalanceAccess::GetNotOnLandOffset();

		if (ThresholdHeight >= NotOnLandCachedHeight)
		{
			NotOnLandCachedHeight = ThresholdHeight;
			NotOnLandRemaining = 3.0f;
		}
	}
}

void btl::Character::CalcDownAnimationStepFrame(float InTarget)
{
	float Gravity = btl::GRAVITY * GravityStrength;
	float Force;

	if (InTarget < 1000.0f)
	{
		Force = ml::FrameToTime(-InTarget);
	}
	else
	{
		float LandHeight = GetLandHeight();

		if (not btl::Utility::IsValidLandHeight(Position, LandHeight))
		{
			return;
		}

		Force = mm::Math::Sqrt(mm::Math::Sqr(ExternalForce.Y) - (Gravity * 2.0f * (LandHeight - Position.Y)));
	}

	float ForceFrame = mm::Math::Max(ml::TimeToFrame((ExternalForce.Y + Force) / Gravity), 0.001f);
	float AnimationFrame = GetAnimationFrame();
	float AnimationLengthFrame = GetAnimationLengthFrame();

	AnimationSpeed = mm::Math::Max((AnimationLengthFrame - AnimationFrame) / ForceFrame, MM_SMALL_FLOAT);
}

void btl::Character::CreateDeadEffect()
{
	if (not IsPlayer())
	{
		return;
	}

	if (not IsForward())
	{
		return;
	}

	if (btl::BattleGlobal::IsSpPlayerZombieEnemy())
	{
		return;
	}

	if (btl::BattleGlobal::IsEvent())
	{
		return;
	}

	if (EffectHandles[btl::EffectType_Dead])
	{
		return;
	}

	if (Parameter->IsDummy())
	{
		return;
	}

	EffectHandles[btl::EffectType_Dead] = fw::EffectManager::Get().Create("cmn_000_022");

	fw::EffectManager::Get().SetPosition(EffectHandles[btl::EffectType_Dead], Position);
	fw::EffectManager::Get().SetScale(EffectHandles[btl::EffectType_Dead], Parameter->GetScale());

	ExternalForce.X = 0.0f;
	ExternalForce.Z = 0.0f;
}

bool btl::Character::SetFallOutDead()
{
	if (IsPlayer())
	{
		bool bInvalidDead = IsInvalidDead(false);

		if (bInvalidDead)
		{
			if (not IsControlCharacter() or btl::BattleGlobal::IsFallDead())
			{
				return false;
			}
		}

		bool bWasDead = IsDead();

		if (IsForward() and (Parameter->GetHp() != 0 or IsControlCharacter()))
		{
			GfObjUtil::SetInvincible(ObjHandle, false, false);
			GfObjUtil::SetLimitHp(ObjHandle, 0);

			GfMsgObjDamage DamageMsg;

			DamageMsg.Type = GfDamageType_FallOut;
			DamageMsg.HpDamage = Parameter->GetMaxHp();
			DamageMsg.DisplayDamage = DamageMsg.HpDamage;
			DamageMsg.bEnterBattle = true;

			GetObj()->ReceiveMessage(DamageMsg);

			DeadProc();
		}

		if (not bWasDead)
		{
			SetAction(btl::ActionType_Dead, true, 1);
		}

		if (bInvalidDead)
		{
			return false;
		}

		if (not IsControlCharacter())
		{
			if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
			{
				mm::Vec3 NewPosition = ControlCharacter->IsWarp() ? ControlCharacter->PendingWarpPosition : ControlCharacter->Position;

				NewPosition.Y = GetPositionLandHeight(NewPosition, 0.5f);

				btl::CheckPositionParams Params;

				Params.StartPosition = NewPosition;
				Params.EndPosition = NewPosition;
				Params.LandDistanceMax = 1.5f;
				Params.RangeMin = 0.5f;
				Params.DistanceStart = 2.0f;
				Params.DistanceStep = 0.5f;
				Params.DistanceStepCount = 8;
				Params.AngleStepCount = 10;

				mm::Vec3 CameraPosition = fw::CameraManager::Get().GetLayer(0).GetPosition();
				mm::Vec3 CameraDirection;

				if (btl::Utility::CalcDirectionXZ(NewPosition, CameraPosition, CameraDirection))
				{
					mm::Vec3 Axis = btl::Utility::GetCrossDirection(CameraDirection, true);
					float Angle = GetGroupIndex() == 1 ? 25.0f : -25.0f;

					btl::Utility::TurnDirectionAngle(CameraDirection, Axis, mm::Math::DegToRad(Angle), true);

					Params.Direction = CameraDirection;
					Params.bDepthFirstSearch = true;
				}

				if (CheckValidPosition(Params))
				{
					NewPosition = Params.ValidPosition;
				}

				SetWarpPosition(NewPosition, true);
			}
		}
	}
	else
	{
		if (IsForward())
		{
			if (IsBattle() and not btl::BattleGlobal::IsGameOver())
			{
				DropItem(btl::DropItemType_FallOut);
			}

			Flags.Set(btl::CharacterFlag_FallOutDead);
		}
		else
		{
			if (btl::Character* BuddyCharacter = GetBuddyCharacter())
			{
				mm::Vec3 NewPosition = BuddyCharacter->Position;

				NewPosition.Y = BuddyCharacter->GetLandHeight();

				float Radius = BuddyCharacter->Parameter->GetRadius();

				if (not SetWarp(NewPosition, false, Radius))
				{
					mm::Vec3 Offset = btl::Utility::RandomVectorXZ() * mm::Math::Max(Radius * 0.42f, 0.5f);

					NewPosition.X = BuddyCharacter->Position.X + Offset.X;
					NewPosition.Y = BuddyCharacter->Position.Y + BuddyCharacter->Parameter->GetCapsuleHeight() + 2.0f;
					NewPosition.Z = BuddyCharacter->Position.Z + Offset.Z;

					SetWarpDirect(NewPosition);
				}
			}

			return false;
		}
	}

	return true;
}

void btl::Character::SetEscape()
{
	if (not btl::ChainAttackManager::IsProc(false))
	{
		Flags.Set(btl::CharacterFlag_Escape);
		KillerAttribute = GfAttribute_None;
	}
}

void btl::Character::StartBackHome()
{
	Flags.Set(btl::CharacterFlag_BackHome);
}

void btl::Character::SetExitBattle(bool bInExit, bool bInForce)
{
	Flags.Set(btl::CharacterFlag_ExitBattle, bInExit);
	Flags.Set(btl::CharacterFlag_ExitBattleForce, bInForce);

	if (bInForce and IsControlCharacter())
	{
		btl::BattleGlobal::SetExitBattle(true);
	}
}

void btl::Character::LeverReduceProc(btl::ActionType InAction)
{
	if (btl::BattleGlobal::IsPlayerAutoOperate())
	{
		return;
	}

	const btl::FightComboData& FightCombo = Parameter->GetFightCombo();

	if (InAction != btl::ActionType_Down
		or not mm::OneOf(FightCombo.Type, btl::FightComboType_Down, btl::FightComboType_Rising))
	{
		btl::BattleGlobal::ResetLeverGacha();

		return;
	}

	const fw::PadData& PadData = fw::PadManager::GetControlPadData();
	mm::Vec3 StickDirection(PadData.ALX, 0.0f, PadData.ALY);

	if (mm::Vec3::LengthXZ(StickDirection) >= 0.7f and btl::Utility::NormalizeXZ(StickDirection))
	{
		btl::BattleGlobal::InputLeverGachaStick(btl::Utility::CalcAngle(mm::Vec3::UnitX, StickDirection, true) + MM_PI);
	}

	if (PadData.Down.Test(ml::PadButton_X))
	{
		btl::BattleGlobal::InputLeverGachaButton(0);
	}

	if (PadData.Down.Test(ml::PadButton_B))
	{
		btl::BattleGlobal::InputLeverGachaButton(2);
	}

	if (PadData.Down.Test(ml::PadButton_Y))
	{
		btl::BattleGlobal::InputLeverGachaButton(3);
	}

	if (PadData.Down.Test(ml::PadButton_A))
	{
		btl::BattleGlobal::InputLeverGachaButton(1);
	}
}

bool btl::Character::CheckForceExit(btl::ActionType InAction)
{
	if (not Flags.Test(btl::CharacterFlag_ExitBattle) or not Flags.Test(btl::CharacterFlag_ExitBattleForce))
	{
		return false;
	}

	if (btl::BladeChangeManager::IsRegister(ObjHandle))
	{
		if (btl::BladeChangeManager::IsDisableCancel(ObjHandle))
		{
			return false;
		}

		btl::BladeChangeManager::FinishBladeChange(ObjHandle);
	}

	if (IsBlade() and ObjId == GfBladeId_Pneuma)
	{
		if (not btl::BladeChangeManager::IsRegister(ObjHandle))
		{
			btl::BladeChangeManager::StartBladeChange(GetBuddyObjHandle(), ObjHandle, btl::BattleGlobal::GetHomuraHikariSlot(), btl::BladeChangeType_AwakeningEndReset, false);
		}

		return true;
	}

	if (mm::OneOf(InAction, btl::ActionType_KizunaMax, btl::ActionType_SpAttack, btl::ActionType_HanaBusterReboot))
	{
		return false;
	}

	Flags.Set(btl::CharacterFlag_ReturnField);

	return true;
}

bool btl::Character::CheckRequestPermit()
{
	if (not IsControlCharacter())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	if (btl::BattleGlobal::IsShift())
	{
		return false;
	}

	bool bFeedback = false;
	uint32 Selection = NO_INDEX;

	if (not btl::BattleGlobal::IsPlayerAutoOperate())
	{
		if (IsInputButton(GfPcInput_BladeArts))
		{
			if (btl::UIManager::IsRescueUI())
			{
				return false;
			}

			Selection = 0;
			bFeedback = true;
		}
		else if (IsInputButton(GfPcInput_RequestPermit1))
		{
			Selection = 1;
			bFeedback = true;
		}
		else if (IsInputButton(GfPcInput_RequestPermit2))
		{
			Selection = 2;
			bFeedback = true;
		}
	}
	else
	{
		btl::Character* TargetCharacter = GetTargetCharacter();

		if (not TargetCharacter)
		{
			return false;
		}

		GfAttribute GroupAttributes[btl::PLAYER_GROUP_MAX] = {};
		GfAttributeBitmap GroupAllAttributes[btl::PLAYER_GROUP_MAX];
		GfAttributeBitmap AllAttributes;
		uint32 GroupArtsSlots[btl::PLAYER_GROUP_MAX] = {};

		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			btl::GroupData& Group = btl::DataManager::GetGroup(i);

			if (Group.IsDummy())
			{
				continue;
			}

			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(Group.GetObjHandle());

			if (not DriverCharacter)
			{
				continue;
			}

			if (DriverCharacter->IsDead())
			{
				continue;
			}

			uint32 ActiveBladeSlot = Group.GetBuddyBladeIndex();

			if (ActiveBladeSlot == NO_INDEX)
			{
				continue;
			}

			GroupArtsSlots[i] = Group.GetArtsSlotIndex();

			GfDataObjAcc DriverDataAcc(Group.GetObjHandle());

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++j)
			{
				btl::GroupBladeData& BladeData = Group.GetBlade(j);

				if (BladeData.IsActive())
				{
					GfAttribute Attribute;

					if (j == ActiveBladeSlot and BladeData.GetBladeId() == GfBladeId_Pneuma)
					{
						Attribute = btl::BattleGlobal::GetElementalComboAttribute(btl::UIManager::GetPneumaSelectElementalComboId());
					}
					else
					{
						Attribute = GfDataBlade::GetAttribute(DriverDataAcc.GetBladeId(j));
					}

					if (j == ActiveBladeSlot)
					{
						GroupAttributes[i] = Attribute;
					}

					GroupAllAttributes[i].Set(Attribute);
					AllAttributes.Set(Attribute);
				}
			}
		}

		uint32 ElementalComboStage = btl::BattleGlobal::GetElementalComboStage(TargetCharacter->Parameter->GetElementalComboId());
		GfAttributeBitmap ResistantAttributeBitmap = TargetCharacter->Parameter->GetResistantAttributeBitmap();
		GfAttributeBitmap PriorityAttributeBitmaps[3];

		for (uint32 i = 1; i < GfAttribute_COUNT; ++i)
		{
			if (uint32 NextElementalComboId = btl::BattleGlobal::GetElementalComboNext(TargetCharacter->Parameter->GetElementalComboId(), (GfAttribute)i))
			{
				GfAttribute NextElementalComboAttribute = btl::BattleGlobal::GetElementalComboAttribute(NextElementalComboId);
				uint32 NextElementalComboStage = btl::BattleGlobal::GetElementalComboStage(NextElementalComboId);

				if (AllAttributes.Test(NextElementalComboAttribute))
				{
					uint32 Priority = 2;

					if (NextElementalComboStage < btl::ELEM_COMBO_STAGE_MAX)
					{
						GfAttributeBitmap FinishAttributeBitmap = btl::BattleGlobal::GetElementalComboRouteFinishAttributes(NextElementalComboId, AllAttributes);

						if (FinishAttributeBitmap)
						{
							mm::InlineBitmap<btl::PLAYER_GROUP_MAX> AttributeGroupBitmap;
							mm::InlineBitmap<btl::PLAYER_GROUP_MAX> FinishAttributeGroupBitmap;

							for (uint32 j = 0; j < btl::PLAYER_GROUP_MAX; ++j)
							{
								if (GroupAllAttributes[j].Test(NextElementalComboAttribute))
								{
									AttributeGroupBitmap.Set(j);
								}

								if (GroupAllAttributes[j].TestAny(FinishAttributeBitmap))
								{
									FinishAttributeGroupBitmap.Set(j);
								}
							}

							if (FinishAttributeGroupBitmap.GetSize() > 1
								or FinishAttributeGroupBitmap != AttributeGroupBitmap)
							{
								Priority = FinishAttributeBitmap.Except(ResistantAttributeBitmap) ? 0 : 1;
							}
						}
					}
					else
					{
						Priority = ResistantAttributeBitmap.Test(NextElementalComboAttribute) ? 1 : 0;
					}

					PriorityAttributeBitmaps[Priority].Set(NextElementalComboAttribute);
				}
			}
		}

		mm::InlineVector<uint32, btl::PLAYER_GROUP_MAX> Selections;
		bool bCheckArtsSlot = TargetCharacter->GetElementalCombo().GetRemainingTimeRatio() < 0.15f;

		for (uint32 i = 0; i < mm::CountOf(PriorityAttributeBitmaps); ++i)
		{
			GfAttributeBitmap PriorityAttributeBitmap = PriorityAttributeBitmaps[i];

			if (not PriorityAttributeBitmap)
			{
				continue;
			}

			for (uint32 j = 0; j < btl::PLAYER_GROUP_MAX; ++j)
			{
				if (not PriorityAttributeBitmap.Test(GroupAttributes[j]))
				{
					continue;
				}

				if (j == 0 and btl::UIManager::IsRescueUI())
				{
					continue;
				}

				if (bCheckArtsSlot and (GroupArtsSlots[j] == NO_INDEX or GroupArtsSlots[j] < ElementalComboStage))
				{
					continue;
				}

				Selections.Add(j);
			}

			if (not bCheckArtsSlot or not Selections.IsEmpty())
			{
				break;
			}
		}

		if (not Selections.IsEmpty())
		{
			Selection = Selections.Rand();
		}
	}

	if (Selection == NO_INDEX)
	{
		return false;
	}

	auto ScopeExit = mm::ScopeExit([&]()
	{
		if (bFeedback)
		{
			btl::BattleGlobal::PlayErrorSe();
		}
	});

	if (btl::DataManager::IsExistRequestPermit())
	{
		return false;
	}

	static constexpr uint32 GroupTable[][3] =
	{
		{ 0, 1, 2, },
		{ 1, 0, 2, },
		{ 2, 0, 1, },
	};

	uint32 RequestGroupIndex = GroupTable[GetGroupIndex()][Selection];

	btl::GroupData& RequestGroup = btl::DataManager::GetGroup(RequestGroupIndex);

	if (not RequestGroup.IsActive())
	{
		return false;
	}

	if (not RequestGroup.IsArtsEnable())
	{
		return false;
	}

	if (not RequestGroup.IsNeedArtsPermit())
	{
		return false;
	}

	GfObjHandle RequestObjHandle = RequestGroup.GetObjHandle();
	btl::Character* RequestCharacter = btl::CharacterManager::GetCharacter(RequestGroup.GetObjHandle());

	if (not RequestCharacter)
	{
		return false;
	}

	if (RequestCharacter->IsShackle())
	{
		return false;
	}

	if (btl::BladeChangeManager::IsRegister(RequestObjHandle) and not btl::BladeChangeManager::IsReceiveLater(RequestObjHandle))
	{
		return false;
	}

	btl::Character* TargetCharacter = GetTargetCharacter();

	if (not TargetCharacter)
	{
		return false;
	}

	if (not TargetCharacter->GetElementalCombo().IsEnableStart())
	{
		return false;
	}

	ScopeExit.Disarm();

	btl::DataManager::RequestPermit(RequestGroupIndex, TargetObjHandle);

	return true;
}

void btl::Character::FinishRisingRotate()
{
	if (not ActionFlags.Test(btl::ActionFlag_RisingRotate))
	{
		return;
	}

	GfObjUtil::SetEnableBlowRotateIk(ObjHandle, false, 0.3f);

	ActionFlags.Clear(btl::ActionFlag_RisingRotate);
	RisingRotateAngle = 0.0f;
	RisingRotateElapsed = 0.0f;

	DeleteEffect(btl::EffectType_RisingRotate, 0);
}

void btl::Character::TurnToObject(GfObjHandle InObjHandle, bool bInInstant, bool bInWithAnimation)
{
	if (not InObjHandle)
	{
		InObjHandle = TargetObjHandle;
	}

	mm::Vec3 TargetPosition;

	if (not btl::Utility::GetObjectPosition(InObjHandle, TargetPosition))
	{
		return;
	}

	Flags.Clear(btl::CharacterFlag_NaviFail);

	mm::Vec3 Direction;

	if (not btl::Utility::CalcDirectionXZ(Position, TargetPosition, Direction))
	{
		return;
	}

	TurnToDirection(Direction, bInInstant, bInWithAnimation);
}

void btl::Character::TurnToTarget(bool bInInstant, bool bInWithAnimation)
{
	TurnToObject(TargetObjHandle, bInInstant, bInWithAnimation);
}

void btl::Character::TurnToAttackTarget(bool bInInstant, bool bInWithAnimation)
{
	if (AttackTargetObjHandle)
	{
		TurnToObject(AttackTargetObjHandle, bInInstant, bInWithAnimation);
	}
	else
	{
		TurnToTarget(bInInstant, bInWithAnimation);
	}
}

void btl::Character::TurnToDirection(const mm::Vec3& InDirection, bool bInInstant, bool bInWithAnimation)
{
	if (not bInInstant and bInWithAnimation and TurnAnimationAngles[0] > 0.0f)
	{
		if (TurnState >= 0)
		{
			NextTurnDirectionXZ = mm::Vec2(mm::Vec3::VecXZ(InDirection));
			bNextTurn = true;

			return;
		}

		float Angle = btl::Utility::CalcAngle(Direction, InDirection, true);
		float AngleAbs = mm::Math::Abs(Angle);

		static constexpr float AngleThresholds[] =
		{
			mm::Math::DegToRad(15.0f),
			mm::Math::DegToRad(30.0f),
			mm::Math::DegToRad(60.0f),
			mm::Math::DegToRad(90.0f),
			mm::Math::DegToRad(360.0f),
		};

		int8 ThresholdIndex = -1;

		for (uint32 i = 0; i < mm::CountOf(AngleThresholds); ++i)
		{
			if (AngleAbs < AngleThresholds[i])
			{
				ThresholdIndex = i;

				break;
			}
		}

		static constexpr uint8 TurnTable[][5] =
		{
			{ 0, 0, 0, 0, 0 },
			{ 0, 0, 0, 1, 1 },
			{ 0, 0, 1, 1, 1 },
			{ 0, 1, 1, 1, 1 },
		};

		if (ThresholdIndex >= 0 and TurnTable[TurnSize][ThresholdIndex])
		{
			TurnDirectionXZ = mm::Vec2(mm::Vec3::VecXZ(InDirection));
			TurnState = 0;
			TurnAngle = Angle;
			Flags.Clear(btl::CharacterFlag_TurnNoAnim);
			Flags.Clear(btl::CharacterFlag_TurnInstant);

			return;
		}
	}

	TurnDirection = InDirection;
	TurnAngleMin = mm::Math::DegToRad(3.0f);
	TurnAngleMax = mm::Math::DegToRad(18.0f);
	Flags.Set(btl::CharacterFlag_TurnNoAnim);
	Flags.Set(btl::CharacterFlag_TurnInstant, bInInstant);
}

void btl::Character::StopTurn()
{
	TurnState = -1;
	bNextTurn = false;
}

bool btl::Character::IsEnableSpeakVoice(bool bInAllowDead) const
{
	if (not bInAllowDead and IsDead())
	{
		return false;
	}

	if (ActionReactionType != btl::ReactionType_None)
	{
		return false;
	}

	if (IsHanaBusterReboot())
	{
		return false;
	}

	return true;
}

void btl::Character::StartAngryArts(const btl::ArtsData& InArtsData)
{
	if (Parameter->IsAngry()
		and Parameter->IsAngryArts()
		and InArtsData.IsArt()
		and InArtsData.GetNameId()
		and mm::OneOf(InArtsData.GetArtsType(), GfArtsType_Physical, GfArtsType_Ether))
	{
		if (btl::Character* ForwardCharacter = GetForwardCharacter())
		{
			mm::Vec3 BuffPosition = GetCenterPosition();

			ForwardCharacter->SetBuff(btl::BuffType_AngryArts, btl::CharacterHandle(), &BuffPosition, 1.0f, 1.0f);

			Parameter->UseAngryArts();
		}
	}
}

void btl::Character::SpeakArtsVoice(const btl::ArtsData& InArtsData)
{
	btl::ReactionType ArtsReactionType = InArtsData.GetReaction();
	bool bReaction = false;

	if (mm::OneOf(ArtsReactionType, btl::ReactionType_Break, btl::ReactionType_Down, btl::ReactionType_Rising, btl::ReactionType_Smash))
	{
		if (btl::Character* AttackTargetCharacter = btl::CharacterManager::GetCharacter(AttackTargetObjHandle))
		{
			if (IsPriorityReaction(ArtsReactionType, AttackTargetCharacter->GetReactionType()))
			{
				btl::FightComboType ArtsFightComboType = btl::FightComboType_None;

				switch (ArtsReactionType)
				{
					case btl::ReactionType_Break:
						ArtsFightComboType = btl::FightComboType_Break;
						break;
					case btl::ReactionType_Down:
						ArtsFightComboType = btl::FightComboType_Down;
						break;
					case btl::ReactionType_Rising:
						ArtsFightComboType = btl::FightComboType_Rising;
						break;
					case btl::ReactionType_Smash:
						ArtsFightComboType = btl::FightComboType_Smash;
						break;
				}

				if (AttackTargetCharacter->GetFightComboType() == BTL_FightCombo_PreCombo(ArtsFightComboType))
				{
					bReaction = true;
				}
			}
		}
	}

	RegisterDelayVoice(btl::DelayVoiceType_Arts, InArtsData.GetVoiceDelayFrame(), btl::TalkTriggerType_Arts, bReaction ? ArtsReactionType : 0, InArtsData.GetVoiceIndex());
}

void btl::Character::ApplyArtsGravity(const btl::ArtsData& InArtsData)
{
	uint32 OffStage = InArtsData.GetGravityOffStage();
	uint32 OffFrame = InArtsData.GetGravityOffFrame();
	uint32 OnStage = InArtsData.GetGravityOnStage();
	uint32 OnFrame = InArtsData.GetGravityOnFrame();

	if (OffStage == 0 and OnStage == 0 and OffFrame == 0 and OnFrame == 0)
	{
		return;
	}

	Flags.Clear(btl::CharacterFlag_AutoGravity);

	float Frame = GetAnimationFrame();

	if (AnimationParam2 > OnStage or (AnimationParam2 == OnStage and Frame >= OnFrame))
	{
		Flags.Set(btl::CharacterFlag_ArtsGravity);
	}
	else if (AnimationParam2 > OffStage or (AnimationParam2 == OffStage and Frame >= OffFrame))
	{
		Flags.Clear(btl::CharacterFlag_ArtsGravity);
	}
}

void btl::Character::ApplyArtsNoWeapon(const btl::ArtsData& InArtsData)
{
	ActionFlags.Set(btl::ActionFlag_NoWeapon, InArtsData.IsNoWeapon());
}

void btl::Character::ApplyArtsIK(const btl::ArtsData& InArtsData)
{
	bIK = InArtsData.IsIK();
	IKStartStage = InArtsData.GetIKStartStage();
	IKStartFrame = InArtsData.GetIKStartFrame();
	IKEndStage = InArtsData.GetIKEndStage();
	IKEndFrame = InArtsData.GetIKEndFrame();
}

void btl::Character::ApplyArtsMove(const btl::ArtsData& InArtsData)
{
	if (not InArtsData.IsNoMove())
	{
		CalcLocomotionMoveRate(1.0f + (InArtsData.GetMoveRev() / 10.0f));
	}
}

bool btl::Character::NotifyTalkTrigger(btl::TalkTriggerType InType, int32 InParam1, int32 InParam2)
{
	return btl::TalkManager::NotifyTrigger(Handle, InType, InParam1, InParam2);
}

void btl::Character::InitializeMoveDirRateCommand(btl::ActionCommand& InCommand, const mm::Vec3& InDir, float InRate, bool bInFieldRun)
{
	InCommand.Type = btl::ActionCommandType_MoveDirRate;
	InCommand.bExecuted = false;
	InCommand.ActionBitmap.Set(btl::ActionType_Idle);
	InCommand.ActionBitmap.Set(btl::ActionType_Move);
	InCommand.ActionBitmap.Set(btl::ActionType_Attack);
	InCommand.ActionBitmap.Set(btl::ActionType_Arts);
	InCommand.ActionBitmap.Set(btl::ActionType_BladeArts);
	InCommand.MoveDirRate.Dir = mm::Vec2::Normalize(mm::Vec2(InDir));
	InCommand.MoveDirRate.Rate = InRate * mm::Vec3::LengthXZ(InDir);
	InCommand.MoveDirRate.bFieldRun = bInFieldRun;
}

void btl::Character::InitializeMoveLockCommand(btl::ActionCommand& InCommand, float InInputX, float InInputY, bool bInFieldRun, bool bInTurnTarget, bool bInSatellite)
{
	InCommand.Type = btl::ActionCommandType_MoveLock;
	InCommand.bExecuted = false;
	InCommand.ActionBitmap.Set(btl::ActionType_Idle);
	InCommand.ActionBitmap.Set(btl::ActionType_Move);
	InCommand.ActionBitmap.Set(btl::ActionType_Attack);
	InCommand.ActionBitmap.Set(btl::ActionType_Arts);
	InCommand.ActionBitmap.Set(btl::ActionType_BladeArts);
	InCommand.MoveLock.Input.X = InInputX;
	InCommand.MoveLock.Input.Y = InInputY;
	InCommand.MoveLock.bFieldRun = bInFieldRun;
	InCommand.MoveLock.bTurnTarget = bInTurnTarget;
	InCommand.MoveLock.bSatellite = bInSatellite;
}

void btl::Character::InitializeSufferDamageCommand(btl::ActionCommand& InCommand)
{
	InCommand.Type = btl::ActionCommandType_SufferDamage;
	InCommand.ActionBitmap.Set(btl::ActionType_Idle);
}

void btl::Character::InitializeAttackRepelledCommand(btl::ActionCommand& InCommand)
{
	InCommand.Type = btl::ActionCommandType_AttackRepelled;
	InCommand.ActionBitmap.Set(btl::ActionType_Attack);
	InCommand.ActionBitmap.Set(btl::ActionType_Arts);
}

void btl::Character::InitializeBladeGuardCommand(btl::ActionCommand& InCommand)
{
	InCommand.Type = btl::ActionCommandType_BladeGuard;
	InCommand.ActionBitmap.Set(btl::ActionType_Idle);
	InCommand.ActionBitmap.Set(btl::ActionType_Move);
}

void btl::Character::ResetActionCommand(btl::ActionCommand& InCommand)
{
	InCommand.Type = btl::ActionCommandType_None;
	InCommand.bExecuted = false;
	InCommand.ActionBitmap.Clear();
}

void btl::Character::RemoveActionCommandsOfType(btl::ActionCommandType InType)
{
	for (uint32 i = 0; i < ActionCommandCount; ++i)
	{
		if (ActionCommands[i].Type == InType)
		{
			ActionCommands[i] = ActionCommands[ActionCommandCount - 1];

			ResetActionCommand(ActionCommands[ActionCommandCount - 1]);

			ActionCommandCount--;

			i--;
		}
	}
}

void btl::Character::ClearActionCommands()
{
	for (uint32 i = 0; i < ActionCommandCount; ++i)
	{
		ResetActionCommand(ActionCommands[i]);
	}

	ActionCommandCount = 0;
}

btl::ActionCommand* btl::Character::GetFreeActionCommand()
{
	if (ActionCommandCount >= mm::CountOf(ActionCommands))
	{
		return nullptr;
	}

	btl::ActionCommand& Command = ActionCommands[ActionCommandCount];

	ResetActionCommand(Command);

	ActionCommandCount++;

	return &Command;
}

btl::ActionCommand* btl::Character::GetUniqueActionCommand(btl::ActionCommandType InType)
{
	RemoveActionCommandsOfType(InType);

	return GetFreeActionCommand();
}

bool btl::Character::HasActionCommand(btl::ActionCommandType InType)
{
	for (uint32 i = 0; i < ActionCommandCount; ++i)
	{
		if (ActionCommands[i].Type == InType)
		{
			return true;
		}
	}

	return false;
}

void btl::Character::SetAction(btl::ActionType InAction, bool bInRestart, int32 InParamInt, float InParamFloat)
{
	if (Action == InAction and not bInRestart)
	{
		return;
	}

	btl::ReactionType ReactionType = btl::ReactionType_None;

	switch (InAction)
	{
		case btl::ActionType_PutAwayWeapon:
		{
			if (Flags.Test(btl::CharacterFlag_ExitBattleForce))
			{
				InAction = btl::ActionType_Idle;

				Flags.Set(btl::CharacterFlag_ReturnField);
			}

			break;
		}
		case btl::ActionType_Down:
		{
			ReactionType = (btl::ReactionType)BTL_ACTION_PARAM_REACT_TYPE(InParamInt);

			break;
		}
		case btl::ActionType_Knockback:
		{
			ReactionType = btl::ReactionType_Knockback;

			break;
		}
		case btl::ActionType_Break:
		{
			ReactionType = btl::ReactionType_Break;

			break;
		}
	}

	if (BladeActionType != btl::BladeActionType_None)
	{
		if (btl::ChainAttackManager::IsProc(false))
		{
			BladeActionType = btl::BladeActionType_None;
		}
		else if (ActionReactionType == btl::ReactionType_None)
		{
			if (not mm::OneOf(InAction, btl::ActionType_None, btl::ActionType_Dead))
			{
				if (BladeActionType == btl::BladeActionType_Arts and InAction != btl::ActionType_BladeArts)
				{
					SetAction(btl::ActionType_BladeArts);

					if (not btl::BladeArtsManager::IsRegister(ObjHandle))
					{
						ActionState = 7;
					}
					else if (not btl::BladeArtsManager::IsBladeStart(ObjHandle))
					{
						ActionState = 11;
					}
					else
					{
						ActionState = 6;
					}

					return;
				}
				else if (BladeActionType == btl::BladeActionType_Change and InAction != btl::ActionType_BladeChange)
				{
					SetAction(btl::ActionType_BladeChange);

					ActionState = 6;

					return;
				}
			}
		}
	}

	if (Action == btl::ActionType_Arts and not IsPlayer())
	{
		if (ActionFlags.Test(btl::ActionFlag_EnemyArtsInterrupt) or btl::ChainAttackManager::IsProc(true))
		{
			if (IsNamed() or btl::BattleChallengeManager::IsProc())
			{
				float EnemyRecastSpeed = btl::BattleGlobal::GetDifficultyEnemyRecastRate();

				if (EnemyRecastSpeed >= 1.0f)
				{
					GetArtsSlot(ActionParamInt).AddRecast(mm::Math::Min(EnemyRecastSpeed * 0.28f, 0.6f), true);
				}
			}
		}
	}

	btl::ActionType PrevAction = Action;
	uint8 PrevActionState = ActionState;

	InitializeActionData(InAction, false);

	ActionParamInt = InParamInt;
	ActionParamFloat = InParamFloat;
	ActionFlags.Set(btl::ActionFlag_Changed);
	ActionReactionType = ReactionType;

	if (IsBlade())
	{
		if (not IsSendPower()
			or mm::OneOf(InAction, btl::ActionType_BladeGuard, btl::ActionType_PutOutWeapon)
			or ReactionType != btl::ReactionType_None
			or btl::BladeChangeManager::IsRegister(ObjHandle))
		{
			SendPowerState = NO_INDEX;
			SendPowerExitSpeed = 1.0f;
			SendPowerTurnElapsedFrame = 0.0f;
			ActionFlags.Clear(btl::ActionFlag_ExitSendPower);
		}
		else
		{
			ActionFlags.Set(btl::ActionFlag_ExitSendPower);

			float ExitSpeed = 1.0f;

			if (InAction == btl::ActionType_Move)
			{
				ExitSpeed = 2.0f;
			}
			else if (IsAttackAction(InAction, true))
			{
				ExitSpeed = 4.0f;
			}

			ExitSendPowerProc(ExitSpeed);
		}
	}

	DispBladeSkinLine(false, 1.0f);

	if (bArtsEffect)
	{
		FinalizeArtsEffect(PrevAction != btl::ActionType_SpAttack or IsForward());
	}

	if (BladeActionType != btl::BladeActionType_Change)
	{
		Parameter->SetProgressCoolTime(true);
	}

	InitializeAttackData(false);

	Flags.Clear(btl::CharacterFlag_CheckFall);
	Flags.Clear(btl::CharacterFlag_AttackTargetPlane);
	bNoDead = false;

	if (InAction == btl::ActionType_Idle or PrevAction != btl::ActionType_None)
	{
		CancelComboAutoAttackIndex = NO_INDEX;
		ActionFlags.Clear(btl::ActionFlag_CancelCombo);

		if (AlphaInfos[btl::AlphaType_WeaponAttack].Alpha >= 0.0f and AlphaInfos[btl::AlphaType_WeaponAttack].Alpha < 1.0f)
		{
			RegisterAlphaAnimation(btl::AlphaType_WeaponAttack, 1.0f, ml::FrameToTime(1.0f), false);
		}
	}

	InitializeAIData(InAction == btl::ActionType_None);

	if (InAction != btl::ActionType_Repelled and (InAction != btl::ActionType_Attack or PrevAction != btl::ActionType_Attack))
	{
		SetAttackTarget(GfObjHandle());
	}

	switch (PrevAction)
	{
		case btl::ActionType_PutAwayWeapon:
		{
			Flags.Clear(btl::CharacterFlag_PutAwayWeapon);

			break;
		}
		case btl::ActionType_Arts:
		{
			if (Flags.Test(btl::CharacterFlag_ExWeaponAlphaProc))
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponSpAttack, 1.0f, ml::FrameToTime(3.0f), false);
			}

			break;
		}
		case btl::ActionType_BladeArts:
		{
			if (IsDriver())
			{
				if (BladeActionType != btl::BladeActionType_Arts or not btl::BladeArtsManager::IsBladeStart(ObjHandle))
				{
					btl::BladeArtsManager::FinishBladeArts(ObjHandle);

					ResetRequestPermit();
					CancelButtonChallenge();
					SetBanOperateFlag(btl::BanOperateFlag_BladeArts, false);

					if (DriverType != GfDriverType_Monster and IsBattle())
					{
						GfSmallComMount::Create(ObjHandle, GfObjMountType_Out);
					}

					RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(4.0f), false);
				}

				ElementalComboDirectorState = 0;
				ElementalComboDirectorComboId = 0;
				ElementalComboDirectorUIHandle = 0;
				ElementalComboDirectorSlowHandle = btl::SlowHandle();
			}
			else
			{
				if (GetDriverType() == GfDriverType_Monster)
				{
					Flags.Clear(btl::CharacterFlag_WeaponMount);
				}

				ResetRequestPermit();
				SetBanOperateFlag(btl::BanOperateFlag_BladeArts, false);

				if (ElementalComboDirectorState != 0)
				{
					ElementalComboDirectorFinalize();
				}

				if (ObjId == GfBladeId_Hanabuster)
				{
					InitializeHanaBusterAlpha(false);
				}
				else if (ObjId == GfBladeId_KOS_MOS)
				{
					GfGameUtil::SetKosMosArts3EnableBothWeapon(ObjHandle, false);
				}
				else if (ObjId == GfBladeId_Hikari)
				{
					SetCharacterCollisionEnable(true);
				}
			}

			break;
		}
		case btl::ActionType_BladeChange:
		{
			if (IsBlade())
			{
				SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
			}
			else if (BladeActionType != btl::BladeActionType_Change)
			{
				btl::BladeChangeManager::FinishBladeChange(ObjHandle);

				SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

				if (IsBattle())
				{
					GfSmallComMount::Create(ObjHandle, GfObjMountType_Out);
				}

				RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);
				RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(4.0f), false);
			}

			break;
		}
		case btl::ActionType_SpAttack:
		{
			SetCharacterCollisionEnable(true);

			if (IsDriver())
			{
				ResetRequestPermit();
			}

			CancelButtonChallenge();
			SetBanOperateFlag(btl::BanOperateFlag_SpAttack, false);

			break;
		}
		case btl::ActionType_Down:
		{
			DeleteSlow(btl::SlowType_Rising);
			FinishRisingRotate();

			break;
		}
	}

	bool bForceIdle = false;

	switch (InAction)
	{
		case btl::ActionType_Idle:
		{
			bForceIdle = not Flags.Test(btl::CharacterFlag_FieldReaction) and not ActionFlags.Test(btl::ActionFlag_ExitSendPower);

			if (ReactionType == btl::ReactionType_None)
			{
				BladeActionType = btl::BladeActionType_None;
			}

			break;
		}
		case btl::ActionType_Arts:
		{
			Parameter->UpdateLadyTarget();

			break;
		}
		case btl::ActionType_BladeChange:
		{
			if (IsDriver())
			{
				BladeActionType = btl::BladeActionType_Change;
			}

			break;
		}
		case btl::ActionType_Down:
		case btl::ActionType_Knockback:
		case btl::ActionType_Break:
		{
			StopTurn();

			break;
		}
		case btl::ActionType_Dead:
		{
			if (InParamInt)
			{
				ActionStorage.Dead.Type = 3;
				AttackFlags.Set(btl::AttackFlag_NotifyDead);
			}
			else if (mm::Vec3::Distance(Position, PrevPosition) >= 3.0f)
			{
				ActionStorage.Dead.Type = 3;
			}
			else if (IsForward() and not Flags.Test(btl::CharacterFlag_DeadMotion))
			{
				if (PrevAction == btl::ActionType_Down)
				{
					if (PrevActionState < 100)
					{
						ActionStorage.Dead.Type = 1;
					}
					else if (PrevActionState < 150)
					{
						ActionStorage.Dead.Type = 2;
					}
				}
				else if (Flags.Test(btl::CharacterFlag_FlyEnable) and not Flags.Test(btl::CharacterFlag_Landing))
				{
					ActionStorage.Dead.Type = 1;
				}
			}

			StopTurn();

			if (IsBlade() and Flags.Test(btl::CharacterFlag_WeaponMount))
			{
				GfSmallComMount::Create(ObjHandle, GfObjMountType_Out);
			}

			BladeActionType = btl::BladeActionType_None;

			break;
		}
	}

	if (ActionFlags.Test(btl::ActionFlag_Return))
	{
		SetWarpPosition(ActionStartPosition, true);
		SetWarpDirectionFaceBuddy();

		ActionFlags.Clear(btl::ActionFlag_Return);
	}

	if (ReactionType != btl::ReactionType_None or (PrevAction != InAction and IsAttackAction(PrevAction, true)))
	{
		if (Flags.Test(btl::CharacterFlag_WeaponMount))
		{
			GfObjUtil::ResetWeaponMotion(ObjHandle);
		}
		else if (IsBlade() and not IsPlayer() and GetDriverType() == GfDriverType_Monster)
		{
			GfObjUtil::ResetWeaponMotion(ObjHandle, GfObjMountType_Blade);
		}
	}

	if (IsAttackAction(PrevAction, true))
	{
		if (not IsAnimationEnd())
		{
			ForceDeleteEffect();

			Flags.Set(btl::CharacterFlag_ForceDeleteEffect);
		}
	}

	if (ActionSeType != btl::SeType_None and ActionSeIndex != 0)
	{
		StopSe(ActionSeType, ActionSeIndex);
	}

	Flags.Set(btl::CharacterFlag_Flying, Flags.Test(btl::CharacterFlag_FlyEnable));
	Flags.Set(btl::CharacterFlag_ArtsGravity);

	ResetCollisionPriority();

	if (IsControlCharacter())
	{
		btl::BattleGlobal::SetSuspendCombo(false);
	}

	ElementalComboManager.SetPauseBallMove(false);
	ActionStartPosition = Position;

	if (bForceIdle)
	{
		if (SetAnimation(btl::AnimationType_WeaponOutIdle) == btl::AnimationResult_Error)
		{
			SetAnimation(btl::AnimationType_WeaponInIdle);
		}

		Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
		Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

		if (ObjId == GfBladeId_Hanabuster)
		{
			Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);
		}
	}
}

void btl::Character::ClearActionChanged()
{
	ActionFlags.Clear(btl::ActionFlag_Changed);
}

btl::ActionType btl::Character::GetAction() const
{
	return Action;
}

uint32 btl::Character::GetActionState() const
{
	return ActionState;
}

bool btl::Character::IsActionChanged() const
{
	return ActionFlags.Test(btl::ActionFlag_Changed);
}

bool btl::Character::ProgressActionState(btl::ActionType InAction, uint32 InState, bool bInTest)
{
	if (InAction != Action)
	{
		return false;
	}

	if (InAction == btl::ActionType_BladeChange)
	{
		if (InState == 1)
		{
			if (IsDriver() and ActionState == 3)
			{
				if (not bInTest)
				{
					ActionState = 4;
				}

				return true;
			}
		}
		else if (InState == 2)
		{
			if (IsBlade() and ActionState == 9)
			{
				if (not bInTest)
				{
					ActionState = 10;
				}

				return true;
			}
		}
	}
	else if (InAction == btl::ActionType_BladeArts)
	{
		if (InState == 1)
		{
			if (IsDriver() and ActionState == 8)
			{
				if (not bInTest)
				{
					ActionState = 9;
				}

				return true;
			}
		}
	}
	else if (InAction == btl::ActionType_SpAttack)
	{
		if (InState == 1)
		{
			if (ActionState == 2)
			{
				if (not bInTest)
				{
					ActionState = 3;
				}

				return true;
			}
		}
		else if (InState == 2)
		{
			if (ActionState == 11)
			{
				if (not bInTest)
				{
					ActionState = 12;
				}

				return true;
			}
		}
		else if (InState == 3)
		{
			if (ActionState == 8)
			{
				if (not bInTest)
				{
					ActionState = 9;
				}

				return true;
			}
		}
	}

	return false;
}

int32 btl::Character::GetAnimationParam1() const
{
	return AnimationParam1;
}

int32 btl::Character::GetAnimationParam2() const
{
	return AnimationParam2;
}

float btl::Character::GetAnimationSpeed(bool bInTimeScale) const
{
	if (bInTimeScale)
	{
		return AnimationSpeed * TimeScale;
	}
	else
	{
		return AnimationSpeed;
	}
}

btl::AnimationType btl::Character::GetAnimation() const
{
	return Animation;
}

btl::AnimationResult btl::Character::SetAnimation(btl::AnimationType InAnimation, bool bInSkipSame, uint32 InParam1, uint32 InParam2, bool bInDirectFallback)
{
	if (bInSkipSame and Animation == InAnimation)
	{
		return btl::AnimationResult_Skip;
	}

	GfComAsm* AsmComponent = GetAsmComponent();

	if (not AsmComponent)
	{
		return btl::AnimationResult_Error;
	}

	const char* Command = GetAnimationCommand(InAnimation, InParam1, InParam2);

	if (bInSkipSame and IsAnimationState(Command))
	{
		return btl::AnimationResult_Skip;
	}

	if (AsmComponent->ExecCommand(Command))
	{
		SetAnimationCallback(InAnimation, InParam1, InParam2, Command);

		return btl::AnimationResult_Ok;
	}

	if (not bInDirectFallback)
	{
		return btl::AnimationResult_Error;
	}

	return SetAnimationDirect(InAnimation, InParam1, InParam2);
}

btl::AnimationResult btl::Character::SetAnimationDirect(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2)
{
	GfComAsm* AsmComponent = GetAsmComponent();

	if (not AsmComponent)
	{
		return btl::AnimationResult_Error;
	}

	const char* State = GetAnimationState(InAnimation, InParam1, InParam2);

	if (not AsmComponent->SetState(State))
	{
		return btl::AnimationResult_Error;
	}

	SetAnimationCallback(InAnimation, InParam1, InParam2, State);

	return btl::AnimationResult_Ok;
}

void btl::Character::SetAnimationCallback(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2, const char* InName)
{
	GfComAsm* AsmComponent = GetAsmComponent();

	btl::AnimationType PrevAnimation = Animation;
	uint32 PrevAnimationParam1 = AnimationParam1;

	Animation = InAnimation;
	AnimationParam1 = InParam1;
	AnimationParam2 = InParam2;
	AnimationName = AsmComponent->GetState();
	AnimationSpeed = 1.0f;
	AnimationLoopIndex = 0;
	LocomotionForwardRate = 1.0f;
	LocomotionUpRate = 1.0f;
	PrevAnimationTime = 0.0f;

	Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
	Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
	Flags.Clear(btl::CharacterFlag_AnimationLoopEnd);
	Flags.Set(btl::CharacterFlag_AnimationLoop, AsmComponent->IsLoop());

	if (Flags.Test(btl::CharacterFlag_WeaponMount))
	{
		bool bShowWeapon = false;

		if (PrevAnimation == btl::AnimationType_PutAwayWeapon)
		{
			if (not IsReturnField())
			{
				bShowWeapon = true;
			}
		}
		else if (PrevAnimation == btl::AnimationType_PutOutWeapon)
		{
			if (InAnimation == btl::AnimationType_WeaponOutIdle or btl::ChainAttackManager::IsProc(false))
			{
				bShowWeapon = true;
			}
		}

		if (bShowWeapon)
		{
			GfObjHandle RightWeaponObjHandle = GetWeaponObjHandle(GF_HAND_RIGHT);
			GfObjHandle LeftWeaponObjHandle = GetWeaponObjHandle(GF_HAND_LEFT);

			if (RightWeaponObjHandle)
			{
				if (GfObj* RightWeaponObj = GfObjUtil::GetObj(RightWeaponObjHandle))
				{
					if (GfObj* RightWeaponParentObj = GfObjUtil::GetParentObj(RightWeaponObj))
					{
						if (RightWeaponParentObj->GetObjHandle() == ObjHandle)
						{
							GfSmallComObjAlpha::Create(RightWeaponObjHandle, 0.5f, 1.0f);
						}
					}
				}
			}

			if (LeftWeaponObjHandle and LeftWeaponObjHandle != RightWeaponObjHandle)
			{
				if (GfObj* LeftWeaponObj = GfObjUtil::GetObj(LeftWeaponObjHandle))
				{
					if (GfObj* LeftWeaponParentObj = GfObjUtil::GetParentObj(LeftWeaponObj))
					{
						if (LeftWeaponParentObj->GetObjHandle() == ObjHandle)
						{
							GfSmallComObjAlpha::Create(LeftWeaponObjHandle, 0.5f, 1.0f);
						}
					}
				}
			}
		}
	}

	bool bBattleFace = false;

	if (Action == btl::ActionType_MindEye)
	{
		AnimationWeaponMountType = btl::AnimationWeaponMountType_Out;

		bBattleFace = true;
	}
	else
	{
		switch (InAnimation)
		{
			case btl::AnimationType_WeaponInIdle:
			case btl::AnimationType_Run:
			case btl::AnimationType_DamageField:
				AnimationWeaponMountType = btl::AnimationWeaponMountType_In;
				break;
			case btl::AnimationType_PutOutWeapon:
			case btl::AnimationType_PutAwayWeapon:
			case btl::AnimationType_SpAttack:
			case btl::AnimationType_BladeArts:
			case btl::AnimationType_Cheer:
			case btl::AnimationType_WeaponChangeStart:
			case btl::AnimationType_WeaponChangeOut:
			case btl::AnimationType_WeaponChangeIn:
			case btl::AnimationType_BladeLeave:
			case btl::AnimationType_BladeAppear:
			case btl::AnimationType_HomuraHikariChange:
				AnimationWeaponMountType = btl::AnimationWeaponMountType_None;
				break;
			case btl::AnimationType_Knockback:
			case btl::AnimationType_DownStart:
			case btl::AnimationType_DownFall:
			case btl::AnimationType_Bounce:
			case btl::AnimationType_Down:
			case btl::AnimationType_Rise:
			case btl::AnimationType_Dead:
				AnimationWeaponMountType = IsFieldReaction() ? btl::AnimationWeaponMountType_In : btl::AnimationWeaponMountType_None;
				break;
			default:
				AnimationWeaponMountType = btl::AnimationWeaponMountType_Out;
				break;
		}

		if (not mm::OneOf(InAnimation, btl::AnimationType_PutAwayWeapon, btl::AnimationType_Cheer) and not Flags.Test(btl::CharacterFlag_ReturnField))
		{
			if (const char* Appendix = GetAnimationAppendix(InName + 2))
			{
				bBattleFace = not mm::String::Contains(Appendix, "face");
			}
			else
			{
				bBattleFace = true;
			}
		}
	}

	SetBattleFace(bBattleFace, ml::FrameToTime(10.0f));
	DeleteAnimSpecialProc();
	RegisterAnimSpecialProc(InAnimation, InParam1, InParam2);

	if (PrevAnimation == btl::AnimationType_WeaponChangeIn)
	{
		RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(5.0f), false);
	}
	else if (PrevAnimation == btl::AnimationType_PassWeapon and PrevAnimationParam1 == 1)
	{
		RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(5.0f), false);
	}

	if (InAnimation == btl::AnimationType_Run)
	{
		AsmComponent->SetVariableFloat("V_speed", mm::Math::MpsToKmph(ml::TimeToFrame(Parameter->GetRunSpeed())));
	}
}

const char* btl::Character::GetAnimationCommand(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2)
{
	const char* Command = AnimationTable[InAnimation];

	switch (InAnimation)
	{
		case btl::AnimationType_Attack:
		case btl::AnimationType_DriverArts:
		case btl::AnimationType_SpAttack:
		case btl::AnimationType_PassWeapon:
		case btl::AnimationType_BladeArts:
		case btl::AnimationType_HomuraHikariChange:
			AnimationCommandBuffer = mm::Str32::Format(Command, InParam1, InParam2);
			Command = AnimationCommandBuffer;
			break;
	}

	return Command;
}

const char* btl::Character::GetAnimationState(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2)
{
	const char* Command = GetAnimationCommand(InAnimation, InParam1, InParam2);
	bool bUseWeaponType = false;

	if (IsDriver() and (IsPlayer() or DriverType == GfDriverType_Unique))
	{
		switch (InAnimation)
		{
			case btl::AnimationType_WeaponInIdle:
			case btl::AnimationType_Run:
			case btl::AnimationType_Cheer:
			case btl::AnimationType_DamageField:
			case btl::AnimationType_Knockback:
			case btl::AnimationType_DownStart:
			case btl::AnimationType_DownFall:
			case btl::AnimationType_Bounce:
			case btl::AnimationType_Down:
			case btl::AnimationType_Rise:
			case btl::AnimationType_Dead:
				bUseWeaponType = false;
				break;
			default:
				bUseWeaponType = true;
				break;
		}
	}
	else
	{
		switch (InAnimation)
		{
			case btl::AnimationType_SpAttack:
			case btl::AnimationType_BladeArts:
				bUseWeaponType = true;
				break;
			default:
				bUseWeaponType = false;
				break;
		}
	}

	if (bUseWeaponType)
	{
		AnimationStateBuffer = mm::Str32::Format("S_%02d%s", GetWeaponType(true), Command + 1);
	}
	else
	{
		AnimationStateBuffer = mm::Str32::Format("S%s", Command + 1);
	}

	return AnimationStateBuffer;
}

bool btl::Character::IsWireAnimSpecialProc(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2) const
{
	if (not IsPlayer())
	{
		return false;
	}

	if (ObjId != GfDriverId_Rex)
	{
		return false;
	}

	if (Action != btl::ActionType_Arts)
	{
		return false;
	}

	if (Animation != btl::AnimationType_DriverArts)
	{
		return false;
	}

	if (InParam2 != 1)
	{
		return false;
	}

	return true;
}

bool btl::Character::IsBallThrowAnimSpecialProc(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2) const
{
	if (GetWeaponType(true) != GfWeaponTypeId_Ball)
	{
		return false;
	}

	if (Action == btl::ActionType_Arts)
	{
		if (Animation != btl::AnimationType_DriverArts)
		{
			return false;
		}
	}
	else if (Action == btl::ActionType_BladeArts)
	{
		if (Animation != btl::AnimationType_BladeArts)
		{
			return false;
		}
	}
	else
	{
		return false;
	}

	if (InParam2 != 1)
	{
		return false;
	}

	return true;
}

void btl::Character::RegisterAnimSpecialProc(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2)
{
	AnimSpecialProcType = btl::AnimSpecialProcType_None;

	if (IsWireAnimSpecialProc(InAnimation, InParam1, InParam2))
	{
		const btl::ArtsData& ArtsData = GetArtsSlotData(ActionParamInt, false);

		if (ArtsData.GetType() == btl::ArtsDataType_Driver and ArtsData.GetDriverId() == GfDriverId_Rex)
		{
			if (mm::OneOf(ArtsData.GetWeaponTypeId(), GfWeaponTypeId_GrailSword, GfWeaponTypeId_Broadsword))
			{
				if (ArtsData.GetActIndex() == 4)
				{
					AnimSpecialProcStartFrame = 6;
					AnimSpecialProcEndFrame = 40;
					AnimSpecialProcType = btl::AnimSpecialProcType_Wire;
					AnimSpecialProcAnimation = InAnimation;
					AnimSpecialProcParam1 = InParam1;
					AnimSpecialProcParam2 = InParam2;
					AnimSpecialProcState = 0;
				}
			}
		}
	}
	else if (IsBallThrowAnimSpecialProc(InAnimation, InParam1, InParam2))
	{
		const btl::ArtsData& ArtsData = GetArtsSlotData(ActionParamInt, false);

		if (uint32 BulletId = ArtsData.GetBulletId())
		{
			if (BTL_Bullet_Ball(BulletId))
			{
				mm::Str32 AppendixName = mm::Str32::Format("%02d_arts_%02d_01", GfWeaponTypeId_Ball, InParam1);

				if (const char* Appendix = GetAnimationAppendix(AppendixName))
				{
					uint32 StartFrameIndex = mm::String::FindFront(Appendix, "st=");

					if (StartFrameIndex != NO_INDEX)
					{
						AnimSpecialProcStartFrame = mm::String::ToInt(Appendix + StartFrameIndex + 3);
					}

					uint32 EndFrameIndex = mm::String::FindFront(Appendix, "ed=");

					if (EndFrameIndex != NO_INDEX)
					{
						AnimSpecialProcEndFrame = mm::String::ToInt(Appendix + EndFrameIndex + 3);
					}
				}

				AnimSpecialProcType = btl::AnimSpecialProcType_BallThrow;
				AnimSpecialProcAnimation = InAnimation;
				AnimSpecialProcParam1 = InParam1;
				AnimSpecialProcParam2 = InParam2;
				AnimSpecialProcState = 0;
			}
		}
	}
}

void btl::Character::DeleteAnimSpecialProc()
{
	if (AnimSpecialProcType == btl::AnimSpecialProcType_Wire)
	{
		GfGameUtil::EndWire(ObjHandle, 0.0f);

		AnimSpecialProcType = btl::AnimSpecialProcType_None;
	}
	else if (AnimSpecialProcType == btl::AnimSpecialProcType_BallThrow)
	{
		if (Flags.Test(btl::CharacterFlag_WeaponMount))
		{
			RegisterAlphaAnimation(btl::AlphaType_WeaponAttack, 1.0f, ml::FrameToTime(3.0f), false);

			GfObjMountType MountType;

			if (IsBlade())
			{
				MountType = GfObjMountType_Blade;
			}
			else
			{
				MountType = GfObjMountType_Out;
			}

			GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, MountType);
		}

		AnimSpecialProcType = btl::AnimSpecialProcType_None;
	}
}

void btl::Character::AnimSpecialProc()
{
	if (AnimSpecialProcType == btl::AnimSpecialProcType_None)
	{
		return;
	}

	if (AnimSpecialProcAnimation != Animation or AnimSpecialProcParam1 != AnimationParam1 or AnimSpecialProcParam2 != AnimationParam2)
	{
		DeleteAnimSpecialProc();

		return;
	}

	if (AnimSpecialProcType == btl::AnimSpecialProcType_Wire)
	{
		if (AnimSpecialProcState == 0)
		{
			if (GetAnimationFrame() >= AnimSpecialProcStartFrame - 5)
			{
				TurnToAttackTarget();

				AnimSpecialProcState = 1;
			}
		}
		else if (AnimSpecialProcState == 1)
		{
			if (GetAnimationFrame() >= AnimSpecialProcStartFrame)
			{
				GfGameUtil::StartWire(ObjHandle, AttackTargetObjHandle, 0.1f);

				AnimSpecialProcState = 2;
			}
		}
		else if (AnimSpecialProcState == 2)
		{
			if (GetAnimationFrame() >= AnimSpecialProcEndFrame)
			{
				GfGameUtil::EndWire(ObjHandle, 0.1f);

				AnimSpecialProcState = 3;
			}
		}
	}
	else if (AnimSpecialProcType == btl::AnimSpecialProcType_BallThrow)
	{
		if (AnimSpecialProcState == 0)
		{
			if (GetAnimationFrame() >= AnimSpecialProcStartFrame - 5)
			{
				TurnToAttackTarget();

				AnimSpecialProcState = 1;
			}
		}
		else if (AnimSpecialProcState == 1)
		{
			if (GetAnimationFrame() >= AnimSpecialProcStartFrame)
			{
				AnimSpecialProcState = 2;
			}
		}
		else if (AnimSpecialProcState == 2)
		{
			if (GetAnimationFrame() >= AnimSpecialProcEndFrame)
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponAttack, 1.0f, ml::FrameToTime(3.0f), false);

				GfObjMountType MountType;

				if (IsBlade())
				{
					MountType = GfObjMountType_Blade;
				}
				else
				{
					MountType = GfObjMountType_Out;
				}

				GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, MountType);

				AnimSpecialProcState = 3;
			}
		}
	}
}

uint32 btl::Character::GetAnimSpecialProcFrames() const
{
	if (AnimSpecialProcType == btl::AnimSpecialProcType_None)
	{
		return 0;
	}

	return AnimSpecialProcEndFrame - AnimSpecialProcStartFrame;
}

void btl::Character::SetBattleFace(bool bInEnable, float InFadeDuration)
{
	if (not IsEnableBattleFace())
	{
		return;
	}

	if (Flags.Test(btl::CharacterFlag_BattleFace) == bInEnable)
	{
		return;
	}

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		if (bInEnable)
		{
			AsmComponent->EaseInAdditiveState("S_eye_battle", InFadeDuration, GfAnimLayer_Eye);
		}
		else
		{
			AsmComponent->EaseOutAdditiveState("S_eye_battle", InFadeDuration, GfAnimLayer_Eye);
		}

		Flags.Set(btl::CharacterFlag_BattleFace, bInEnable);
	}
}

void btl::Character::DispBladeSkinLine(bool bInEnable, float InFadeDuration)
{
	if (not IsBlade())
	{
		return;
	}

	if (not bInEnable and not Flags.Test(btl::CharacterFlag_BladeSkinLine))
	{
		return;
	}

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		if (bInEnable)
		{
			AsmComponent->EaseInAdditiveState("S_skinline", InFadeDuration, GfAnimLayer_SkinLine);
		}
		else
		{
			AsmComponent->EaseOutAdditiveState("S_skinline", InFadeDuration, GfAnimLayer_SkinLine);
		}

		Flags.Set(btl::CharacterFlag_BladeSkinLine, bInEnable);
	}
}

void btl::Character::SetKillerCharacter(btl::CharacterHandle InCharacterHandle, const btl::ArtsData* InArtsData, GfAttribute InAttribute)
{
	if (InCharacterHandle)
	{
		KillerCharacterHandle = InCharacterHandle;
	}

	if (InAttribute != GfAttribute_None and InArtsData and InArtsData->IsArt())
	{
		KillerAttribute = InAttribute;
	}
}

void btl::Character::SetBanOperateFlag(btl::BanOperateFlag InFlag, bool bInEnable)
{
	BanOperateFlags.Set(InFlag, bInEnable);
}

void btl::Character::SetCollisionPriority(uint32 InPriority)
{
	if (InPriority == NO_INDEX)
	{
		return;
	}

	GfObj* Obj = GetObj();

	if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
	{
		if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
		{
			if (SavedCollisionPriority == btl::COLLISION_PRIO_INVALID)
			{
				SavedCollisionPriority = ColiObj->GetPriority();
			}

			ColiObj->SetPriority(InPriority);
		}
	}

	if (GfObjInfo* ObjInfo = Obj->GetInfo())
	{
		if (SavedDefaultCollisionPriority == btl::COLLISION_PRIO_INVALID)
		{
			SavedDefaultCollisionPriority = ObjInfo->DefaultColiPriority;
		}

		ObjInfo->DefaultColiPriority = InPriority;
	}
}

void btl::Character::ResetCollisionPriority()
{
	GfObj* Obj = GetObj();

	if (SavedCollisionPriority != btl::COLLISION_PRIO_INVALID)
	{
		if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				ColiObj->SetPriority(SavedCollisionPriority);
			}
		}

		SavedCollisionPriority = btl::COLLISION_PRIO_INVALID;
	}

	if (SavedDefaultCollisionPriority != btl::COLLISION_PRIO_INVALID)
	{
		if (GfObjInfo* ObjInfo = Obj->GetInfo())
		{
			ObjInfo->DefaultColiPriority = SavedDefaultCollisionPriority;
		}

		SavedDefaultCollisionPriority = btl::COLLISION_PRIO_INVALID;
	}
}

void btl::Character::SetUpperCollisionPriority(uint32 InPriority)
{
	uint32 Priority = InPriority + 80;
	uint32 GroupIndex = GetGroupIndex();

	if (GroupIndex != NO_INDEX)
	{
		if (IsForward())
		{
			Priority++;
		}

		Priority += 2 * GroupIndex - 1;
	}

	SetCollisionPriority(Priority);
}

void btl::Character::SetCharacterCollisionEnable(bool bInEnable)
{
	if (Flags.Test(btl::CharacterFlag_CollisionEnable) != bInEnable)
	{
		Flags.Set(btl::CharacterFlag_CollisionEnable, bInEnable);
		Flags.Set(btl::CharacterFlag_CollisionEnableDirty);

		ApplyCharacterCollisionEnable();
	}
}

void btl::Character::ApplyCharacterCollisionEnable()
{
	if (Flags.Test(btl::CharacterFlag_CollisionEnableDirty))
	{
		if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				if (Flags.Test(btl::CharacterFlag_CollisionEnable))
				{
					if (IsDead())
					{
						return;
					}

					ColiObj->SetState(fw::ColiObjState_CollisionChar, true);
				}
				else
				{
					ColiObj->SetState(fw::ColiObjState_CollisionChar, false);
				}

				Flags.Clear(btl::CharacterFlag_CollisionEnableDirty);
			}
		}
	}
}

float btl::Character::GetAnimationMoveLength(float InStart, float InEnd, bool bInExact)
{
	float MoveLength = 0.0f;
	bool bCache = false;

	if (InStart == 0.0f and InEnd == 1.0f and bInExact)
	{
		auto IterCache = AnimationMoveDistanceCache.FindWhere([this](const btl::AnimationMoveDistanceCache& IterCacheEntry)
		{
			return IterCacheEntry.Type == Animation and IterCacheEntry.Param1 == AnimationParam1 and IterCacheEntry.Param2 == AnimationParam2;
		});

		if (IterCache)
		{
			btl::AnimationMoveDistanceCache CacheEntry = *IterCache;

			MoveLength = CacheEntry.Length / 100.0f;

			AnimationMoveDistanceCache.Remove(IterCache);
			AnimationMoveDistanceCache.PushFront(CacheEntry);

			return MoveLength;
		}

		bCache = true;
	}

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		const char* AnimationState = GetAnimationState();
		float AnimationLengthSec = GetAnimationLengthSec();

		if (bInExact)
		{
			uint32 AnimationLengthFrame = GetAnimationLengthFrame();

			if (AnimationLengthFrame > 0)
			{
				float StartFrame = mm::Math::Trunc(AnimationLengthFrame * mm::Math::Sat(InStart));
				float EndFrame = mm::Math::Trunc(AnimationLengthFrame * mm::Math::Sat(InEnd));
				float Length = 0.0f;

				for (uint32 i = StartFrame; i < EndFrame; ++i)
				{
					float StartTime = AnimationLengthSec * mm::Math::FDiv(i, AnimationLengthFrame);
					float EndTime = AnimationLengthSec * mm::Math::FDiv(i + 1, AnimationLengthFrame);
					anm::Transform LocomotionTransform;

					if (not AsmComponent->GetLocomotionDeltaReference(AnimationState, StartTime, EndTime, LocomotionTransform))
					{
						break;
					}

					Length += LocomotionTransform.Position.Z;
					MoveLength = mm::Math::Max(MoveLength, Length);
				}
			}
		}
		else
		{
			anm::Transform LocomotionTransform;

			if (InStart > 0.0f)
			{
				if (not AsmComponent->GetLocomotionDeltaReference(AnimationState, InStart * AnimationLengthSec, InEnd * AnimationLengthSec, LocomotionTransform))
				{
					return 0.0f;
				}
			}
			else
			{
				if (not AsmComponent->GetLocomotionReference(AnimationState, AnimationLengthSec, LocomotionTransform))
				{
					return 0.0f;
				}
			}

			MoveLength = LocomotionTransform.Position.Z;
		}

		if (bCache)
		{
			if (AnimationMoveDistanceCache.IsFull())
			{
				AnimationMoveDistanceCache.PopBack();
			}

			btl::AnimationMoveDistanceCache& CacheEntry = AnimationMoveDistanceCache.PushFront();

			CacheEntry.Type = Animation;
			CacheEntry.Param1 = AnimationParam1;
			CacheEntry.Param2 = AnimationParam2;
			CacheEntry.Length = mm::Math::Trunc(MoveLength * 100.0f);
		}
	}

	return MoveLength;
}

void btl::Character::CalcLocomotionMoveRate(float InMaxRate)
{
	float AnimationMoveLength = GetAnimationMoveLength(0.0f, 1.0f, true);
	mm::Vec3 NearPosition;

	if (AnimationMoveLength > 0.0f and GetObjectNearPosition(AttackTargetObjHandle, &NearPosition, nullptr, nullptr))
	{
		float Rate = (mm::Vec3::DistanceXZ(Position, NearPosition) - Parameter->GetRadius()) / AnimationMoveLength;

		if (InMaxRate < 0.0f)
		{
			InMaxRate = 1.0f;
		}

		LocomotionUpRate = 1.0f;
		LocomotionForwardRate = mm::Math::Clamp(Rate, 0.15f, InMaxRate);
	}
}

float btl::Character::GetKizunaMoveSpeedRate()
{
	if (not IsPlayer() and not IsDriver() and not IsBlade())
	{
		return 1.0f;
	}

	return BTL_Kizuna_MoveSpeedRev(GetKizunaId()) / 100.0f;
}

float btl::Character::GetGuardRate()
{
	float Rate = Parameter->GetGuardRate() / 100.0f;
	uint32 HpLevel = 9 - mm::Math::Min(mm::Math::Trunc(Parameter->GetHpRate() * 10.0f), 9);

	for (uint32 i = 0; i <= HpLevel; ++i)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_HpLessEqualGuardRateUp + i);
	}

	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		if (Parameter->IsDummyBuddy())
		{
			return 0.0f;
		}

		if (not BuddyCharacter->IsBattle())
		{
			return 0.0f;
		}

		if (IsBuff(btl::BuffType_ShackleBlade))
		{
			return 0.0f;
		}

		if (not IsKizunaLink())
		{
			Rate *= 0.5f;
		}

		if (btl::BladeArtsManager::IsBladeAttack(ObjHandle))
		{
			Rate += 0.5f;
		}
	}

	return Rate;
}

float btl::Character::GetGuardDamageRate(GfAttribute InAttribute)
{
	if (SatisfyEnhanceCondition(btl::EnhanceType_GuardHealAttribute + (uint32)InAttribute) > 0.0f)
	{
		return -1.0f;
	}

	if (SatisfyEnhanceCondition(btl::EnhanceType_GuardReflectAttribute + (uint32)InAttribute) > 0.0f)
	{
		return 1.0f;
	}

	if (IsAwakening())
	{
		return 1.0f;
	}

	if (CheckRandSatisfyEnhanceCondition(btl::EnhanceType_GuardNoDamage))
	{
		return 0.0f;
	}

	return 0.5f;
}

float btl::Character::GetDamageEnhanceRate(btl::Character* InHitCharacter, const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, GfAttribute InAttribute, btl::AttackPosition InAttackPosition, bool& bOutAttackUI)
{
	float Rate = 1.0f;
	float EnhanceRate;
	uint32 EnhanceValue;
	btl::GroupData* Group = GetGroup();
	bool bKizunaMax = IsKizunaMax();
	uint32 HitFamily = InHitCharacter->GetParameter()->GetFamily();

	Rate += GetEnhanceRate(btl::EnhanceType_FamilyDamageUp + HitFamily, &bOutAttackUI);

	if (InAttackPosition == btl::AttackPosition_Front)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_FrontDamageUp, &bOutAttackUI);
	}
	else if (InAttackPosition == btl::AttackPosition_Back)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_BackDamageUp, &bOutAttackUI);
	}
	else
	{
		Rate += GetEnhanceRate(btl::EnhanceType_SideDamageUp, &bOutAttackUI);
	}

	if (InHitCharacter->GetFightComboType() == btl::FightComboType_Down)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_DownDamageUp, &bOutAttackUI);
	}
	else if (InHitCharacter->GetFightComboType() == btl::FightComboType_Rising)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_RisingDamageUp, &bOutAttackUI);
	}

	if (InHitCharacter->GetLevel() > GetLevel())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_HigherLevelDamageUp, &bOutAttackUI);
	}

	if (btl::CharacterManager::GetCharacterCount(ObjHandle, btl::CharacterListMode_Friend, btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Alive | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self) > 0)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_FriendDeadDamageUp, &bOutAttackUI);
	}

	if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_BattleStartDamageUp, &bOutAttackUI))
	{
		if (btl::BattleGlobal::GetRealTimeElapsed() <= EnhanceValue)
		{
			Rate += EnhanceRate;
		}
	}

	float HpRate = Parameter->GetHpRate();
	uint32 HpLevel = 9 - mm::Math::Min(mm::Math::Trunc(HpRate * 10.0f), 9);

	for (uint32 i = 0; i < 10; ++i)
	{
		if (i <= HpLevel)
		{
			Rate += GetEnhanceRate(btl::EnhanceType_HpLessEqualDamageUp + i, &bOutAttackUI);
		}

		if (i > HpLevel or HpRate >= 1.0f)
		{
			Rate += GetEnhanceRate(btl::EnhanceType_HpGreaterEqualDamageUp + i, &bOutAttackUI);
		}
	}

	if (IsPlayer())
	{
		if (uint32 EnemyDeadCount = btl::BattleGlobal::GetEnemyDeadCount())
		{
			if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_EnemyDeadCountDamageUp, &bOutAttackUI))
			{
				Rate += mm::Math::Min(EnhanceRate * EnemyDeadCount, EnhanceValue / 100.0f);
			}
		}
	}

	if (InArtsData.IsAutoAttack())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_AutoAttackDamageUp, &bOutAttackUI);
	}

	if (InHitCharacter->IsBattle())
	{
		GfObjHandle HitTargetObjHandle = InHitCharacter->GetTargetObjHandle();

		if (HitTargetObjHandle and mm::OneOf(HitTargetObjHandle, ObjHandle, GetBuddyObjHandle()))
		{
			Rate += GetEnhanceRate(btl::EnhanceType_BeingTargetDamageUp, &bOutAttackUI);
		}
	}

	if (IsPlayer())
	{
		if (btl::BattleGlobal::IsRoom())
		{
			Rate += GetEnhanceRate(btl::EnhanceType_IndoorsDamageUp, &bOutAttackUI);
		}
		else
		{
			Rate += GetEnhanceRate(btl::EnhanceType_OutdoorsDamageUp, &bOutAttackUI);
		}
	}

	if (Group)
	{
		if (uint32 BladeChangeCount = Group->GetBladeChangeCount())
		{
			if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_BladeChangeCountDamageUp, &bOutAttackUI))
			{
				Rate += mm::Math::Min(BladeChangeCount * EnhanceRate, EnhanceValue / 100.0f);
			}
		}
	}

	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		if (Parameter->GetGender() != BuddyCharacter->Parameter->GetGender())
		{
			Rate += GetEnhanceRate(btl::EnhanceType_BladeOppositeGenderDamageUp, &bOutAttackUI);
		}
	}

	if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_EnemyCountDamageUp, &bOutAttackUI))
	{
		if (uint32 EnemyHpRateCount = btl::AIUtility::GetPartyCountByHpRate(100, ObjHandle, btl::CharacterListMode_Foe))
		{
			Rate += mm::Math::Min(EnemyHpRateCount * EnhanceRate, EnhanceValue / 100.0f);
		}
	}

	if (bKizunaMax)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxDamageUp, &bOutAttackUI);
	}

	if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
	{
		uint32 Level = mm::Math::Min(InArtsSlot.GetIndex(), 3);

		Rate += GetEnhanceRate(btl::EnhanceType_BladeArtsDamageUp + Level + 1, &bOutAttackUI);
	}

	if (mm::OneOf(InHitCharacter->GetFightComboType(), btl::FightComboType_Down, btl::FightComboType_Rising))
	{
		Rate += GetEnhanceRate(btl::EnhanceType_DownRisingDamageUp, &bOutAttackUI);
	}

	bool bFriendLowHp = btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->IsDead() or IterCharacter->Parameter->GetHpRate() <= btl::BalanceAccess::GetLowHpRate();
	});

	if (bFriendLowHp)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_FriendLowHpDamageUpDamageTakenDown, &bOutAttackUI);
	}

	if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
	{
		if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_LowHpBladeArtsDamageUp, &bOutAttackUI))
		{
			float InvHpPct = (100.0f - (Parameter->GetHpRate() * 100.0f));

			Rate += (InvHpPct + mm::Math::Pow(EnhanceRate, (InvHpPct * 0.5f) + 1.0f)) / 100.0f;
		}
	}

	if (IsPlayer())
	{
		if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_GoldCollectedAttackPowerUp, &bOutAttackUI))
		{
			Rate += btl::BattleGlobal::GetMoneyDamageBonusRate();
		}
	}

	if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_FemaleCountDamageUp, &bOutAttackUI))
	{
		uint32 FemaleCount = 0;

		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
			[&](btl::Character* IterCharacter)
		{
			if (IterCharacter->Parameter->GetGender() == GfGender_Female
				and (not IterCharacter->IsBlade() or IterCharacter->ObjId != GfBladeId_Rinne))
			{
				FemaleCount++;
			}

			return false;
		});

		Rate += EnhanceRate * FemaleCount;
	}

	if (btl::BattleGlobal::IsNamedEnemy() or btl::BattleGlobal::IsBossEnemy())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_BossNamedEnemyBattleDamageUp, &bOutAttackUI);
	}

	if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
	{
		Rate += GetEnhanceRate(btl::EnhanceType_PierceArtsDamageUp, &bOutAttackUI);
	}

	if (bKizunaMax)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxDamageUpDamageTakenDown, &bOutAttackUI);
	}

	if (bKizunaMax)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxDamageUpDamageTakenUp, &bOutAttackUI);
	}

	if (InArtsData.IsAutoAttack())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_AutoAttackRepeatDamageUp, &bOutAttackUI);
	}

	if (InHitCharacter->GetFightComboType() == btl::FightComboType_Down)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_DownEnemyDamageUpDurationUp, &bOutAttackUI);
	}

	if (uint32 EatCount = Parameter->GetEatCount())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_EatCountDamageUp, &bOutAttackUI) * EatCount;
	}

	if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_FoeCountDamageUp, &bOutAttackUI))
	{
		Rate += EnhanceRate * btl::CharacterManager::GetCharacterCount(ObjHandle, btl::CharacterListMode_Friend, btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self);
	}

	Rate += GetEnhanceRate(btl::EnhanceType_InvHpRateDamageUp, &bOutAttackUI) * (1.0f - Parameter->GetHpRate());

	if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_DeadCountDamageUp, &bOutAttackUI))
	{
		uint32 DeadCount = IsPlayer() ? btl::BattleGlobal::GetPlayerDeadCount() : btl::BattleGlobal::GetEnemyDeadCount();

		Rate += mm::Math::Min(EnhanceRate * DeadCount, EnhanceValue / 100.0f);
	}

	Rate += GetEnhanceRate(btl::EnhanceType_DamageDealtUpDamageTakenUp, &bOutAttackUI);
	Rate -= GetEnhanceValue(btl::EnhanceType_DamageUpDamageTakenDown, &bOutAttackUI) / 100.0f;

	if (bKizunaMax)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxDamageCriticalRateUp, &bOutAttackUI);
	}

	if (bKizunaMax)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxDamageUpAvoidUp, &bOutAttackUI);
	}

	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyAttackRangeDamageUp);
	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_EvadeDamageUp);
	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_ArtsDamageUp);
	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyDamageUp);
	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyRangeDamageUp);

	if (InArtsData.GetType() == btl::ArtsDataType_SpAttack)
	{
		Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_SpAttackDamageUp);
	}

	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_CriticalDamageUp);

	if (InHitCharacter->GetFightComboType() == btl::FightComboType_Rising)
	{
		Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyDamageUpRising);
	}

	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_HealPotionDamageUp);
	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_CancelComboDamageUp);

	if (InAttackPosition == btl::AttackPosition_Back and IsBuff(btl::BuffType_BackAttackUp))
	{
		Rate += GetBuffEffect(btl::BuffType_BackAttackUp) / 100.0f;
	}

	if (IsBuff(btl::BuffType_SuperStrength))
	{
		Rate += GetBuffEffect(btl::BuffType_SuperStrength) / 100.0f;
	}

	Rate += btl::EffectManager::GetCircleDamageBonusRate(Handle);

	if (IsPlayer())
	{
		if (mm::OneOf(InArtsData.GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
		{
			Rate += btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_BladeArtsDamageUp, GetGroupIndex()) / 100.0f;
		}

		if (btl::BattleGlobal::IsAlwaysHikari())
		{
			if (IsAlwaysHikari())
			{
				Rate += btl::BalanceAccess::GetAlwaysHikariDamageBonusRate();
			}
		}
		else if (btl::BattleGlobal::IsAlwaysAwakening())
		{
			Rate += btl::BalanceAccess::GetAlwaysAwakeningDamageBonusRate();
		}

		if (btl::BattleGlobal::IsOCG())
		{
			Rate += btl::BattleGlobal::GetOCGDamageRate();
		}
	}

	return Rate;
}

float btl::Character::GetDefenseEnhanceRate(GfAttribute InAttribute, bool bInPhysical)
{
	float Rate = 1.0f;

	Rate *= 1.0f - GetEnhanceRate(btl::EnhanceType_AttributeDamageTakenDown + (uint32)InAttribute);

	bool bFriendLowHp = btl::CharacterManager::ForEachCharacter(
		ObjHandle,
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
		[&](btl::Character* IterCharacter)
	{
		return IterCharacter->IsDead() or IterCharacter->Parameter->GetHpRate() <= btl::BalanceAccess::GetLowHpRate();
	});

	if (bFriendLowHp)
	{
		float EnhanceRate;
		uint32 EnhanceValue;

		if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_FriendLowHpDamageUpDamageTakenDown))
		{
			Rate *= 1.0f - (EnhanceValue / 100.0f);
		}
	}

	uint32 HpLevel = 9 - mm::Math::Min(mm::Math::Trunc(Parameter->GetHpRate() * 10.0f), 9);
	float HpDefenseRate = 0.0f;

	for (uint32 i = 0; i <= HpLevel; ++i)
	{
		HpDefenseRate += GetEnhanceRate(btl::EnhanceType_HpLessEqualDamageTakenDown + i);
	}

	Rate *= 1.0f - HpDefenseRate;

	float EnhanceRate;
	uint32 EnhanceValue;

	if (IsKizunaMax())
	{
		if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_KizunaMaxDamageUpDamageTakenUp))
		{
			Rate *= 1.0f + (EnhanceValue / 100.0f);
		}

		if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_KizunaMaxDamageUpDamageTakenDown))
		{
			Rate *= 1.0f - (EnhanceValue / 100.0f);
		}
	}

	if (GetEnhanceData(EnhanceRate, EnhanceValue, btl::EnhanceType_DamageDealtUpDamageTakenUp))
	{
		Rate *= 1.0f + (EnhanceValue / 100.0f);
	}

	Rate *= 1.0f - GetEnhanceRate(btl::EnhanceType_DamageUpDamageTakenDown);

	Rate *= 1.0f - Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyCloseDamageTakenDown);
	Rate *= 1.0f - Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyDamageTakenDown);
	Rate *= 1.0f - Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_PartyRangeDamageTakenDown);

	if (IsBuff(btl::BuffType_MonadoArmor))
	{
		Rate *= GetBuffEffect(btl::BuffType_MonadoArmor) / 100.0f;
	}

	if (IsBuff(btl::BuffType_SuperStrength))
	{
		Rate *= 0.5f;
	}

	if (IsPlayer())
	{
		Rate *= 1.0f - (btl::DataManager::GetPouchBuffParam(bInPhysical ? btl::PouchBuffType_PhysicalDamageTakenDown : btl::PouchBuffType_EtherDamageTakenDown, GetGroupIndex()) / 100.0f);
	}

	return mm::Math::Max(Rate, 0.0f);
}

float btl::Character::GetHealerEnhanceRate(bool bInArt)
{
	float Rate = 0.0f;

	if (bInArt)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_ArtsHealUp);
	}

	return Rate;
}

float btl::Character::GetHealTargetEnhanceRate(bool bInPotion)
{
	float Rate = 0.0f;

	if (bInPotion)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_PotionHealUp);
	}
	else
	{
		Rate += GetEnhanceRate(btl::EnhanceType_NonPotionHealUp);
	}

	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxPartyHealUp);

	if (IsPlayer())
	{
		Rate += btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_HpRecoveryUp, GetGroupIndex()) / 100.0f;
	}

	return Rate;
}

float btl::Character::GetHitEnhanceRate()
{
	float Rate = 0.0f;

	if (GfFieldTime::GetTimeRangeDayNight() == GfTimeRange_Daytime)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_DayAccuracyUp);
	}
	else
	{
		Rate += GetEnhanceRate(btl::EnhanceType_NightAccuracyUp);
	}

	if (IsKizunaMax())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxAccuracyUp);
	}

	Rate += GetFriendEnhanceRate(btl::EnhanceType_KizunaMaxPartyAccuracyAvoidUp);

	return Rate;
}

float btl::Character::GetAvoidEnhanceRate()
{
	float Rate = 0.0f;
	uint32 HpLevel = 9 - mm::Math::Min(mm::Math::Trunc(Parameter->GetHpRate() * 10.0f), 9);

	for (uint32 i = 0; i <= HpLevel; ++i)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_HpLessEqualAvoidUp + i);
	}

	if (Action == btl::ActionType_Move)
	{
		Rate += GetEnhanceRate(btl::EnhanceType_MoveAvoidUp);
	}

	if (IsKizunaMax())
	{
		Rate += GetEnhanceRate(btl::EnhanceType_KizunaMaxAvoidUp);
		Rate += GetEnhanceValue(btl::EnhanceType_KizunaMaxDamageUpAvoidUp, nullptr, false) / 100.0f;
	}

	Rate += GetFriendEnhanceRate(btl::EnhanceType_KizunaMaxPartyAccuracyAvoidUp);

	return Rate;
}

float btl::Character::GetHateEnhanceRate(const btl::ArtsData* InArtsData)
{
	float Rate = 0.0f;

	if (InArtsData)
	{
		Rate += GetEnhanceRate(InArtsData->IsArt() ? btl::EnhanceType_ArtsHateUp : btl::EnhanceType_AutoAttackHateUp);
		Rate -= GetEnhanceRate(InArtsData->IsArt() ? btl::EnhanceType_ArtsHateDown : btl::EnhanceType_AutoAttackHateDown);

		if (InArtsData->GetArtsType() != GfArtsType_Heal)
		{
			Rate -= GetEnhanceRate(btl::EnhanceType_AttackHateDown);
		}
	}

	return Rate;
}

float btl::Character::GetCriticalProbabilityEnhanceRate()
{
	float Rate = 0.0f;

	if (btl::ChainAttackManager::IsProc(true))
	{
		Rate += GetFriendEnhanceRate(btl::EnhanceType_ChainAttackStartCriticalHitRateUp);
	}

	if (IsKizunaMax())
	{
		Rate += GetEnhanceValue(btl::EnhanceType_KizunaMaxDamageCriticalRateUp, nullptr, false) / 100.0f;
	}

	Rate += Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_KizunaMaxCriticalRateUp);

	return Rate;
}

float btl::Character::GetCriticalRate(const btl::ArtsData& InArtsData, uint32 InKizunaStage)
{
	float Rate = Parameter->GetCriticalRate() / 100.0f;

	if (IsDriver() or IsBlade())
	{
		if (InKizunaStage == NO_INDEX)
		{
			InKizunaStage = GetKizunaStage();
		}

		uint32 KizunaId = btl::Utility::KizunaStageToId(InKizunaStage);

		Rate *= BTL_Kizuna_CriRateRev(KizunaId) / 100.0f;

		if (IsForward() and IsBuff(btl::BuffType_CriticalUp))
		{
			Rate *= (GetBuffEffect(btl::BuffType_CriticalUp) / 100.0f) + 1.0f;
		}
	}

	Rate *= (InArtsData.GetCriticalRev() + 100) / 100.0f;
	Rate += GetCriticalProbabilityEnhanceRate();

	if (IsPlayer())
	{
		Rate += btl::ChainAttackManager::GetCriticalBonus();

		if (AttackFlags.Test(btl::AttackFlag_OldBullet))
		{
			Rate *= 0.5f;
		}

		if (Rate < 1.0f and CriticalChainCount)
		{
			Rate *= mm::Math::Pow(btl::BattleGlobal::GetDifficultyPlayerCriticalChainRate(), CriticalChainCount);
		}
	}
	else if (Rate > 0.0f)
	{
		if (CriticalRateBoost != 0)
		{
			Rate += (mm::Math::Sqr((CriticalRateBoost / 255.0f) + 1.0f) - 1.0f) / 12.0f;
		}

		if (not btl::BattleGlobal::IsDifficultyEasyOrNormal())
		{
			Rate += ((btl::BattleGlobal::GetDifficultyEnemyPower() - 1.0f) * 1.7f) / 100.0f;
		}
	}

	return Rate;
}

float btl::Character::GetCriticalDamageRate(bool bInHeal)
{
	float Rate;

	if (bInHeal)
	{
		Rate = btl::BalanceAccess::GetCriticalHealRate();
	}
	else
	{
		Rate = btl::BalanceAccess::GetCriticalDamageRate();
	}

	Rate += SatisfyEnhanceCondition(btl::EnhanceType_CriticalDamageUp);
	Rate += SatisfyEnhanceCondition(btl::EnhanceType_CriticalDamageUpHitHealParty);

	return mm::Math::FNext(Rate);
}

bool btl::Character::GetObjectNearPosition(GfObjHandle InObjHandle, mm::Vec3* OutNearPosition, mm::Vec3* OutObjectPosition, mm::Vec3* OutDirection) const
{
	mm::Vec3 MyPosition;

	if (not btl::Utility::GetObjectPosition(ObjHandle, MyPosition))
	{
		return false;
	}

	mm::Vec3 ObjectPosition;

	if (not btl::Utility::GetObjectPosition(InObjHandle, ObjectPosition))
	{
		return false;
	}

	float Radius = 0.1f;

	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		Radius = Character->Parameter->GetRadius();
	}

	mm::Vec3 Direction;

	if (not btl::Utility::CalcDirectionXZ(ObjectPosition, MyPosition, Direction))
	{
		return false;
	}

	mm::Vec3 NearPosition = ObjectPosition + (Direction * Radius);

	if (OutNearPosition)
	{
		*OutNearPosition = NearPosition;
	}

	if (OutObjectPosition)
	{
		*OutObjectPosition = ObjectPosition;
	}

	if (OutDirection)
	{
		*OutDirection = Direction;
	}

	return true;
}

bool btl::Character::GetTargetDirection(mm::Vec3& OutDirection, bool bInXZ, bool bInNavi, GfObjHandle InTargetObjHandle)
{
	if (not InTargetObjHandle)
	{
		InTargetObjHandle = TargetObjHandle;
	}

	mm::Vec3 TargetPosition;

	if (not btl::Utility::GetObjectPosition(InTargetObjHandle, TargetPosition))
	{
		return false;
	}

	return GetTargetPosDirection(OutDirection, TargetPosition, bInXZ, bInNavi);
}

bool btl::Character::GetTargetPosDirection(mm::Vec3& OutDirection, const mm::Vec3& InTargetPosition, bool bInXZ, bool bInNavi)
{
	bool bValid = false;

	if (bInNavi)
	{
		SetNaviGoal(InTargetPosition);

		if (NaviObj and NaviObj->IsActive() and NaviObj->GetPathState() == navi::ObjPathState_ValidPath)
		{
			OutDirection = NaviObj->GetMoveVec();

			if (bInXZ)
			{
				btl::Utility::NormalizeXZ(OutDirection);
			}

			Flags.Clear(btl::CharacterFlag_NaviFail);

			bValid = true;
		}
	}

	if (not bValid)
	{
		Flags.Set(btl::CharacterFlag_NaviFail, bInNavi);

		if (bInXZ)
		{
			bValid = btl::Utility::CalcDirectionXZ(Position, InTargetPosition, OutDirection);
		}
		else
		{
			bValid = btl::Utility::CalcDirection(Position, InTargetPosition, OutDirection);
		}
	}

	if (bValid and bInNavi)
	{
		if (IsControlCharacter() or Flags.Test(btl::CharacterFlag_Floating) or Flags.Test(btl::CharacterFlag_Flying))
		{
			return true;
		}

		float CheckDistance = Parameter->GetRadius() * 0.5f;
		int32 StepCount = mm::Math::Clamp(mm::Math::Trunc(CheckDistance * 0.4f), 1, 4);
		float StepDistance = CheckDistance / StepCount;
		float Distance = StepDistance;
		float PrevLandHeight = Position.Y;

		for (int32 i = 0; i < StepCount; ++i)
		{
			mm::Vec3 TestPosition = Position + (OutDirection * Distance);
			float LandHeight = GetPositionLandHeight(TestPosition, Distance + 1.0f, -1.0f, false);

			if (LandHeight > PrevLandHeight and mm::Math::ATan((LandHeight - PrevLandHeight) / StepDistance) >= 0.78365284f)
			{
				return false;
			}

			PrevLandHeight = LandHeight;
			Distance += StepDistance;
		}
	}

	return bValid;
}

void btl::Character::SetNaviGoal(const mm::Vec3& InPosition)
{
	NaviGoalPosition = InPosition;
	Flags.Set(btl::CharacterFlag_NaviGoal);
}

void btl::Character::ClearNaviGoal()
{
	NaviGoalPosition = mm::Vec3::Zero;
	Flags.Clear(btl::CharacterFlag_NaviGoal);
}

void btl::Character::CreateReflectEffect(const btl::Character* InSourceCharacter)
{
	if (not InSourceCharacter)
	{
		return;
	}

	GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent();

	if (not EffectCasterComponent)
	{
		return;
	}

	mm::Vec3 EffectPosition;

	btl::Utility::GetNodePosition(ObjHandle, CenterBoneName, EffectPosition);

	EffectPosition.X = Position.X;
	EffectPosition.Z = Position.Z;

	mm::Vec3 SourcePosition = InSourceCharacter->GetPosition();
	mm::Vec3 EffectDirection;

	if (not btl::Utility::CalcDirectionXZ(EffectPosition, SourcePosition, EffectDirection))
	{
		EffectDirection = Direction;
	}

	float EffectDistance = mm::Math::Min(mm::Vec3::DistanceXZ(EffectPosition, SourcePosition) * 0.65f, Parameter->GetRadius() * 0.85f);

	EffectPosition.X += EffectDirection.X * EffectDistance;
	EffectPosition.Z += EffectDirection.Z * EffectDistance;

	GfMsgFxHit HitMsg;

	HitMsg.Position = EffectPosition;
	HitMsg.bReflect = true;

	EffectCasterComponent->ReceiveMessage(GetObj(), HitMsg);
}

void btl::Character::CreateBuffEffect(btl::BuffType InBuffType, bool bInReset)
{
	if (Parameter->IsDummy())
	{
		return;
	}

	btl::EffectType EffectType = GetBuffEffectType(InBuffType);

	if (EffectType == btl::EffectType_COUNT)
	{
		return;
	}

	if (EffectHandles[EffectType] and fw::EffectManager::Get().IsAlive(EffectHandles[EffectType]))
	{
		if (not mm::OneOf(EffectType, btl::EffectType_BladeSupportArts, btl::EffectType_Taunt))
		{
			return;
		}

		DeleteEffect(EffectType, 0);
	}

	if (const char* EffectName = mm::String::NullIfEmpty(BTL_Buff_Effect(InBuffType)))
	{
		EffectHandles[EffectType] = fw::EffectManager::Get().Create(EffectName);

		if (EffectType == btl::EffectType_Taunt and bInReset)
		{
			TauntEffectElapsedFrame = 0.0f;
		}

		UpdateBuffEffect(EffectType);
	}
}

btl::EffectType btl::Character::GetBuffEffectType(btl::BuffType InBuffType) const
{
	if (InBuffType == btl::BuffType_ShackleBlade)
	{
		if (Parameter->IsForward())
		{
			return btl::EffectType_COUNT;
		}
	}
	else
	{
		if (not Parameter->IsForward())
		{
			return btl::EffectType_COUNT;
		}
	}

	switch (InBuffType)
	{
		case btl::BuffType_CriticalUp:
		case btl::BuffType_AccuracyUp:
		case btl::BuffType_ArtsPlus:
		case btl::BuffType_RechargeBoost:
		case btl::BuffType_AbsorbDamage:
		case btl::BuffType_NullifyReaction:
		case btl::BuffType_DebuffCancel:
		case btl::BuffType_BackAttackUp:
		case btl::BuffType_DrawAggro:
		case btl::BuffType_SuperStrength:
			return btl::EffectType_BladeSupportArts;
		case btl::BuffType_Taunt:
			return btl::EffectType_Taunt;
		case btl::BuffType_Stench:
			return btl::EffectType_Stench;
		case btl::BuffType_ShackleDriver:
		case btl::BuffType_ShackleBlade:
			return btl::EffectType_Shackle;
		case btl::BuffType_NullifyHeal:
			return btl::EffectType_NullifyHeal;
		case btl::BuffType_MonadoArmor:
			return btl::EffectType_MonadoArmor;
	}

	return btl::EffectType_COUNT;
}

void btl::Character::CreateAngryEffect()
{
	EffectHandles[btl::EffectType_Angry] = fw::EffectManager::Get().Create("cmn_000_025");
}

void btl::Character::CreateElementalAwakeEffect()
{
	EffectHandles[btl::EffectType_ElementalAwake] = fw::EffectManager::Get().Create("ex_kakusei_01");
}

void btl::Character::CreateMindEyeEffect()
{
	EffectHandles[btl::EffectType_MindEye] = fw::EffectManager::Get().Create("pc000501_eye_kiseki", GetEffectCasterComponent()->GetEffectPack());
}

void btl::Character::DeleteEffect(btl::EffectType InType, uint8 InFadeOutFrame)
{
	if (InType == btl::EffectType_KizunaLink)
	{
		DeleteKizunaLinkEffect(true);
	}
	else
	{
		if (EffectHandles[InType])
		{
			if (btl::BattleGlobal::IsEvent())
			{
				InFadeOutFrame = NO_INDEX;
			}

			if (InFadeOutFrame == NO_INDEX)
			{
				fw::EffectManager::Get().Remove(EffectHandles[InType]);
			}
			else if (InFadeOutFrame == 0)
			{
				fw::EffectManager::Get().Dead(EffectHandles[InType]);
			}
			else
			{
				fw::EffectManager::Get().FadeOut(EffectHandles[InType], InFadeOutFrame);
			}

			EffectHandles[InType] = fw::EffectHandle();
		}
	}
}

void btl::Character::UpdateEffectPositionScale(btl::EffectType InType, const char* InNodeName, float InScale, const mm::Vec3* InTranslation, const mm::Vec3* InRotation)
{
	if (not EffectHandles[InType])
	{
		return;
	}

	if (not fw::EffectManager::Get().IsAlive(EffectHandles[InType]))
	{
		EffectHandles[InType] = fw::EffectHandle();

		return;
	}

	if (not InNodeName)
	{
		InNodeName = CenterBoneName;
	}

	mm::Vec3 EffectPosition = GetNodePosition(InNodeName);
	mm::Quat EffectRotation = mm::Quat::Identity;

	if (InTranslation or InRotation)
	{
		GfObjAcc ObjAcc(ObjHandle);
		fw::Transform BoneTransform;

		if (ObjAcc.GetBoneTransformByName(BoneTransform, InNodeName))
		{
			if (InTranslation)
			{
				EffectPosition += mm::Quat::Rotate(BoneTransform.Rotation, *InTranslation);
			}

			if (InRotation)
			{
				EffectRotation = mm::Quat::Mul(BoneTransform.Rotation, mm::Quat::YawPitchRoll(*InRotation));
			}
		}
	}

	float EffectScale;

	if (InScale > 0.0f)
	{
		EffectScale = InScale;
	}
	else
	{
		EffectScale = Parameter->GetScale();
	}

	if (EffectRotation == mm::Quat::Identity)
	{
		fw::EffectManager::Get().SetPosition(EffectHandles[InType], EffectPosition);
	}
	else
	{
		fw::EffectManager::Get().SetMatrix(EffectHandles[InType], mm::Mat44::RotationTranslation(EffectRotation, EffectPosition));
	}

	fw::EffectManager::Get().SetScale(EffectHandles[InType], EffectScale);
}

void btl::Character::UpdateEffect()
{
	UpdateKizunaLinkEffect();
	UpdateKizunaAuraEffect();
	UpdateBladeGuardEffect(nullptr);
	UpdateRisingEffect();
	UpdateBuffEffect();
	UpdateDeadEffect();
	UpdateAngryEffect();
	UpdateElementalAwakeEffect();

	if (Parameter->IsMindEye() and IsBattle())
	{
		UpdateMindEyeEffect();

		btl::BattleGlobal::SetMindEyeFinished();
	}
	else
	{
		DeleteEffect(btl::EffectType_MindEye, 0);
	}

	if (Flags.Test(btl::CharacterFlag_OneShotRimBloom))
	{
		if (not GetEffectCasterComponent()->IsRimBloom())
		{
			Flags.Clear(btl::CharacterFlag_OneShotRimBloom);
		}
	}
	else
	{
		uint32 PrevRimBloomId = RimBloomId;

		if (RimBloomId == 0 or RimBloomId == GfRimBloomId_KizunaMax or not RimBloomIdBitmap.Test(RimBloomId))
		{
			if (RimBloomIdBitmap.Test(GfRimBloomId_KizunaMax))
			{
				RimBloomId = GfRimBloomId_KizunaMax;
			}
			else
			{
				RimBloomId = 0;
			}

			for (uint32 i = GfRimBloomId_Attribute_Start; i <= GfRimBloomId_Attribute_End; ++i)
			{
				if (RimBloomIdBitmap.Test(i))
				{
					RimBloomId = i;

					break;
				}
			}
		}

		if (RimBloomId)
		{
			GfMsgFxRimBloom RimBloomMsg;

			RimBloomMsg.RimBloomId = RimBloomId;
			RimBloomMsg.bOverride = PrevRimBloomId != RimBloomId;

			if (GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent())
			{
				EffectCasterComponent->ReceiveMessage(GetObj(), RimBloomMsg);
			}
		}
		else
		{
			GfMsgFxRimBloomEnd RimBloomEndMsg;

			if (GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent())
			{
				EffectCasterComponent->ReceiveMessage(GetObj(), RimBloomEndMsg);
			}
		}
	}
}

void btl::Character::ForceDeleteEffect()
{
	if (GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent())
	{
		GfMsgFxCancel FxCancelMsg;

		EffectCasterComponent->ReceiveMessage(GetObj(), FxCancelMsg);
	}

	Flags.Clear(btl::CharacterFlag_ForceDeleteEffect);
}

void btl::Character::UpdateTargetLockArrow()
{
	btl::EffectType EffectType = GetBuffEffectType(btl::BuffType_Taunt);

	if (EffectType == btl::EffectType_COUNT)
	{
		return;
	}

	if (EffectHandles[EffectType] and not fw::EffectManager::Get().IsAlive(EffectHandles[EffectType]))
	{
		EffectHandles[EffectType] = fw::EffectHandle();
		TauntArrowPosition = mm::Vec3::Zero;
	}

	if (not Parameter->IsBuff(btl::BuffType_Taunt))
	{
		return;
	}

	float PrevElapsedFrame = TauntEffectElapsedFrame;

	TauntEffectElapsedFrame += GetDeltaFrame(true);

	if (not EffectHandles[EffectType])
	{
		if (PrevElapsedFrame < 0.0f)
		{
			return;
		}

		CreateBuffEffect(btl::BuffType_Taunt, false);

		TauntArrowPosition = mm::Vec3::Zero;
	}

	float ArrowRate = 1.0f;

	if (PrevElapsedFrame >= 0.0f)
	{
		ArrowRate = PrevElapsedFrame / btl::TimeToFrame(0.5f);

		if (ArrowRate >= 1.0f)
		{
			ArrowRate = 1.0f;

			TauntEffectElapsedFrame -= btl::TimeToFrame(2.0f);
		}
	}

	if (mm::Vec3::IsNearlyZero(TauntArrowPosition))
	{
		btl::Character* TauntCharacter = btl::CharacterManager::GetCharacter(Parameter->GetBuffSourceCharacterHandle(btl::BuffType_Taunt));

		if (not TauntCharacter)
		{
			return;
		}

		btl::Utility::GetObjectPosition(TauntCharacter->GetObjHandle(), TauntArrowPosition);

		TauntArrowPosition.Y += TauntCharacter->GetParameter()->GetCapsuleHeight() + 0.2f;
	}

	mm::Vec3 StartPosition = Position;

	StartPosition.Y += Parameter->GetCapsuleHeight() * 0.8f;

	mm::Vec3 ArrowVector = TauntArrowPosition - StartPosition;
	mm::Vec3 ArrowPosition = StartPosition + (ArrowVector * ArrowRate);

	ArrowPosition.Y += mm::Math::Clamp(mm::Vec3::LengthXZ(ArrowVector) * 0.25f, 2.0f, 4.0f) * mm::Math::Sin(ArrowRate * MM_PI);

	fw::EffectManager::Get().SetPosition(EffectHandles[EffectType], ArrowPosition);
}

void btl::Character::UpdateKizunaLinkEffect()
{
	if (not Flags.Test(btl::CharacterFlag_KizunaLinkEffect))
	{
		if (EffectHandles[btl::EffectType_KizunaLink])
		{
			DeleteKizunaLinkEffect(false);
		}

		return;
	}

	if (not IsBattle()
		or btl::BladeChangeManager::IsRegister(ObjHandle)
		or btl::SpAttackManager::IsRegister(ObjHandle)
		or btl::ChainAttackManager::IsProc(true)
		or btl::BattleGlobal::IsEvent())
	{
		DeleteKizunaLinkEffect(false);

		return;
	}

	uint32 KizunaStage = 0;
	GfObjHandle KizunaObjHandle;

	if (btl::GroupData* Group = GetGroup())
	{
		if (not Group->IsKizunaLink() or Group->IsDummy() or Group->IsElementalComboDirector())
		{
			DeleteKizunaLinkEffect(true);

			return;
		}

		KizunaStage = GetKizunaStage();
		KizunaObjHandle = GetBuddyObjHandle();
	}
	else if (btl::BalanceAccess::IsSpKizunaLineEnemy(ObjId))
	{
		btl::CharacterManager::ForEachCharacter(
			ObjHandle,
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Blade | btl::CharacterListSkipFlag_Self,
			[&](btl::Character* IterCharacter)
		{
			if (IterCharacter->Parameter->IsInvalidTarget())
			{
				KizunaObjHandle = IterCharacter->ObjHandle;
				KizunaStage = 1;

				return true;
			}

			return false;
		});
	}
	else
	{
		DeleteKizunaLinkEffect(true);

		return;
	}

	btl::Character* KizunaCharacter = btl::CharacterManager::GetCharacter(KizunaObjHandle);

	if (not KizunaCharacter)
	{
		DeleteKizunaLinkEffect(true);

		return;
	}

	if (KizunaCharacter->IsHanaBusterReboot())
	{
		if (btl::GroupData* Group = GetGroup())
		{
			Group->GetBlade().GetKizunaGauge().SetNoFluctuateUp();
		}

		DeleteKizunaLinkEffect(true);

		return;
	}

	if (not EffectHandles[btl::EffectType_KizunaLink])
	{
		EffectHandles[btl::EffectType_KizunaLink] = fw::EffectKizunaManager::Get().Create();

		if (not EffectHandles[btl::EffectType_KizunaLink])
		{
			return;
		}

		PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_KizunaLinkStart, nullptr, true);
	}

	mm::Vec3 StartPosition = GetCenterNodePosition();
	mm::Vec3 EndPosition = KizunaCharacter->GetCenterPosition();

	if (GfComEffectCaster* KizunaEffectCaster = KizunaCharacter->GetEffectCasterComponent())
	{
		mm::Mat44 PointOffset;

		if (const char* BoneName = KizunaEffectCaster->GetPointData("EFP_SYS_100", PointOffset))
		{
			GfObjAcc KizunaObjAcc(KizunaObjHandle);
			fw::Transform BoneTransform;

			if (KizunaObjAcc.GetBoneTransformByName(BoneTransform, BoneName))
			{
				EndPosition = fw::Transform::TransformPos(BoneTransform, mm::Mat44::GetTranslation(PointOffset));
			}
		}
	}

	fw::EffectKizunaManager::Get().Update(EffectHandles[btl::EffectType_KizunaLink], StartPosition, EndPosition, KizunaStage);

	SetKizunaMaxRimBloom(KizunaStage == btl::KIZUNA_STAGE_MAX);
}

void btl::Character::DeleteKizunaLinkEffect(bool bInSe)
{
	if (EffectHandles[btl::EffectType_KizunaLink])
	{
		fw::EffectKizunaManager::Get().Destroy(EffectHandles[btl::EffectType_KizunaLink]);

		EffectHandles[btl::EffectType_KizunaLink] = fw::EffectHandle();

		if (bInSe)
		{
			PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_KizunaLinkEnd, nullptr, true);
		}
	}

	SetKizunaMaxRimBloom(false);

	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		BuddyCharacter->SetKizunaMaxRimBloom(false);
	}
}

void btl::Character::UpdateKizunaAuraEffect()
{
	btl::GroupData* Group = GetGroup();

	if (Group
		and IsBattle()
		and AlphaSetRate[btl::AlphaSetType_Main] > 0.0f
		and not btl::BladeChangeManager::IsRegister(ObjHandle)
		and (IsBlade() or IsPlayer() or GetDriverType() != GfDriverType_Monster)
		and (not IsBlade() or not btl::Utility::IsTrinityBlade(ObjHandle) or btl::SpAttackManager::IsDispTrinityBlade())
		and not btl::BattleGlobal::IsEvent()
		and not btl::BattleGlobal::IsPause(btl::PauseType_FutureView)
		and not Group->IsDummy()
		and IsKizunaMax())
	{
		if (not EffectHandles[btl::EffectType_KizunaAura])
		{
			EffectHandles[btl::EffectType_KizunaAura] = fw::EffectManager::Get().Create("cmn_000_011");

			if (GfComEffectCaster* EffectCasterComponent = GetEffectCasterComponent())
			{
				fw::EffectManager::Get().SetCaster(EffectHandles[btl::EffectType_KizunaAura], EffectCasterComponent->GetCaster(), 1.0f);
			}
		}

		fw::EffectManager::Get().SetPosition(EffectHandles[btl::EffectType_KizunaAura], Position);
	}
	else
	{
		DeleteEffect(btl::EffectType_KizunaAura);
	}
}

void btl::Character::UpdateBladeGuardEffect(const mm::Vec3* InHitPosition)
{
	if (not EffectHandles[btl::EffectType_BladeGuard])
	{
		return;
	}

	if (not fw::EffectManager::Get().IsAlive(EffectHandles[btl::EffectType_BladeGuard]))
	{
		EffectHandles[btl::EffectType_BladeGuard] = fw::EffectHandle();

		return;
	}

	mm::Vec3 EffectPosition;

	btl::Utility::GetNodePosition(ObjHandle, CenterBoneName, EffectPosition);

	EffectPosition.X = Position.X;
	EffectPosition.Z = Position.Z;

	if (InHitPosition)
	{
		BladeGuardEffectYaw = btl::Utility::CalcYaw(btl::Utility::NormalizedXZ(*InHitPosition - Position));
	}

	mm::Mat44 EffectMatrix = mm::Mat44::Yaw(BladeGuardEffectYaw);

	mm::Mat44::TranslateInline(EffectMatrix, EffectPosition);

	fw::EffectManager::Get().SetMatrix(EffectHandles[btl::EffectType_BladeGuard], EffectMatrix);
	fw::EffectManager::Get().SetScale(EffectHandles[btl::EffectType_BladeGuard], Parameter->GetScale());
}

void btl::Character::UpdateRisingEffect()
{
	UpdateEffectPositionScale(btl::EffectType_RisingRotate, nullptr, GetEffectScale(), nullptr, nullptr);
}

void btl::Character::UpdateBuffEffect()
{
	struct BuffEffectInfo
	{
		btl::EffectType EffectType;
		btl::BuffType BuffType;
	};

	BuffEffectInfo BuffEffectInfos[] =
	{
		{ btl::EffectType_BladeSupportArts, btl::BuffType_SuperStrength },
		{ btl::EffectType_Taunt, btl::BuffType_Taunt },
		{ btl::EffectType_Stench, btl::BuffType_Stench },
		{ btl::EffectType_Shackle, Parameter->IsBlade() ? btl::BuffType_ShackleBlade : btl::BuffType_ShackleDriver },
		{ btl::EffectType_NullifyHeal, btl::BuffType_NullifyHeal },
		{ btl::EffectType_MonadoArmor, btl::BuffType_MonadoArmor },
	};

	if (btl::BattleGlobal::IsBattle())
	{
		for (const BuffEffectInfo& Info : BuffEffectInfos)
		{
			UpdateBuffEffect(Info.EffectType);
		}
	}
	else if (IsPlayer())
	{
		for (const BuffEffectInfo& Info : BuffEffectInfos)
		{
			if (not Parameter->IsBuff(Info.BuffType))
			{
				DeleteEffect(Info.EffectType, 0);
			}
		}
	}
}

void btl::Character::UpdateBuffEffect(btl::EffectType InType)
{
	if (InType == btl::EffectType_Taunt)
	{
		UpdateTargetLockArrow();
	}
	else
	{
		UpdateEffectPositionScale(InType, nullptr, -1.0f, nullptr, nullptr);
	}
}

void btl::Character::UpdateDeadEffect()
{
	if (not EffectHandles[btl::EffectType_Dead])
	{
		return;
	}

	if (IsDead())
	{
		if (fw::EffectManager::Get().IsAlive(EffectHandles[btl::EffectType_Dead]))
		{
			fw::EffectManager::Get().SetPosition(EffectHandles[btl::EffectType_Dead], Position);
			fw::EffectManager::Get().SetScale(EffectHandles[btl::EffectType_Dead], Parameter->GetScale());
		}
		else
		{
			EffectHandles[btl::EffectType_Dead] = fw::EffectHandle();
		}
	}
	else
	{
		DeleteEffect(btl::EffectType_Dead, 0);
	}
}

void btl::Character::UpdateAngryEffect()
{
	UpdateEffectPositionScale(btl::EffectType_Angry, nullptr, GetEffectScale(), nullptr, nullptr);
}

void btl::Character::UpdateElementalAwakeEffect()
{
	UpdateEffectPositionScale(btl::EffectType_ElementalAwake, nullptr, GetEffectScale(), nullptr, nullptr);
}

void btl::Character::UpdateMindEyeEffect()
{
	static const mm::Vec3 MindEyeTranslation(0.038f, 0.085f, 0.046f);
	static const mm::Vec3 MindEyeRotation(-MM_HALF_PI, -MM_HALF_PI, 0.0f);

	UpdateEffectPositionScale(btl::EffectType_MindEye, "JU_head", 1.0f, &MindEyeTranslation, &MindEyeRotation);
}

void btl::Character::RegisterDelayVoice(btl::DelayVoiceType InType, float InFrame, btl::TalkTriggerType InTriggerType, uint32 InParam1, uint32 InParam2)
{
	btl::DelayVoiceInfo& DelayVoiceInfo = DelayVoiceInfos[InType];

	DelayVoiceInfo.RemainingTime = ml::FrameToTime(InFrame);
	DelayVoiceInfo.TriggerType = InTriggerType;
	DelayVoiceInfo.Param1 = InParam1;
	DelayVoiceInfo.Param2 = InParam2;
}

void btl::Character::ResetDelayVoice()
{
	for (uint32 i = 0; i < btl::DelayVoiceType_COUNT; ++i)
	{
		DelayVoiceInfos[i].RemainingTime = -1.0f;
	}
}

void btl::Character::DelayVoiceProc()
{
	for (uint32 i = 0; i < btl::DelayVoiceType_COUNT; ++i)
	{
		btl::DelayVoiceInfo& DelayVoiceInfo = DelayVoiceInfos[i];

		if (DelayVoiceInfo.RemainingTime >= 0.0f)
		{
			DelayVoiceInfo.RemainingTime -= GetDeltaTime(true, true);

			if (DelayVoiceInfo.RemainingTime <= 0.0f)
			{
				NotifyTalkTrigger(DelayVoiceInfo.TriggerType, DelayVoiceInfo.Param1, DelayVoiceInfo.Param2);

				DelayVoiceInfo.RemainingTime = -1.0f;
			}
		}
	}
}

void btl::Character::RegisterSlow(btl::SlowType InType, float InTimeScale, float InDuration)
{
	btl::SlowInfo& SlowInfo = SlowInfos[InType];

	SlowInfo.TimeScale = InTimeScale;
	SlowInfo.Duration = InDuration;
	SlowInfo.Elapsed = 0.0f;
}

void btl::Character::DeleteSlow(btl::SlowType InType)
{
	btl::SlowInfo& SlowInfo = SlowInfos[InType];

	SlowInfo.TimeScale = 1.0f;
	SlowInfo.Duration = 0.0f;
	SlowInfo.Elapsed = 0.0f;
}

void btl::Character::SlowProc()
{
	float DeltaTime = GetDeltaTime(false, true);

	TimeScale = 1.0f;

	for (uint32 i = 0; i < btl::SlowType_COUNT; ++i)
	{
		btl::SlowInfo& SlowInfo = SlowInfos[i];

		if (SlowInfo.Duration > 0.0f)
		{
			SlowInfo.Elapsed += DeltaTime;

			if (SlowInfo.Elapsed >= SlowInfo.Duration)
			{
				SlowInfo.TimeScale = 1.0f;
				SlowInfo.Duration = 0.0f;
				SlowInfo.Elapsed = 0.0f;
			}
		}

		if (SlowInfo.Duration != 0.0f)
		{
			TimeScale = mm::Math::Min(TimeScale, SlowInfo.TimeScale);
		}
	}
}

void btl::Character::StopStart(float InDuration, bool bInSpecialAttackBuddy)
{
	if (InDuration > 0.0f)
	{
		StopRemaining = mm::Math::Max(StopRemaining, InDuration);
	}
	else
	{
		StopRemaining = InDuration;
	}

	if (bInSpecialAttackBuddy and btl::SpAttackManager::IsRegister(ObjHandle) and Action == btl::ActionType_SpAttack)
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacter())
		{
			BuddyCharacter->StopStart(InDuration, false);
		}
	}
}

void btl::Character::StopEnd()
{
	StopRemaining = 0.0f;

	Flags.Clear(btl::CharacterFlag_Stop);
}

void btl::Character::ResetHate()
{
	if (IsPlayer())
	{
		return;
	}

	Parameter->ResetHate(NO_INDEX, false);
}

void btl::Character::UpdateHateRingData()
{
	if (not IsForward())
	{
		return;
	}

	if (IsPlayer())
	{
		mm::Vec3 RingPosition = Position;

		RingPosition.Y += 0.3f;

		if (const GfEnvWaterInfo* WaterInfo = GetEnvironmentSensor().GetWaterInfo())
		{
			RingPosition.Y = mm::Math::Max(RingPosition.Y, WaterInfo->Height + 0.1f);
		}

		btl::HateRingManager::UpdatePlayerGroup(GetGroupIndex(), RingPosition, Direction);
	}
	else
	{
		uint32 HateGroupIndex = NO_INDEX;

		if (IsBattle()
			and btl::Utility::IsEnableEnemyBattle()
			and not Parameter->IsInvalidTarget()
			and not IsDead())
		{
			if (IsAttackAction(Action, true) and not bCancelComboEnable)
			{
				if (btl::Character* AttackTargetCharacter = btl::CharacterManager::GetCharacter(GetAttackTargetObjHandle()))
				{
					if (AttackTargetCharacter->IsPlayer())
					{
						HateGroupIndex = AttackTargetCharacter->GetGroupIndex();
					}
				}
			}

			if (HateGroupIndex == NO_INDEX)
			{
				HateGroupIndex = Parameter->GetHateGroupIndex();
			}
		}

		btl::HateRingManager::UpdateEnemy(Handle, ObjHandle, HateGroupIndex);
	}
}

void btl::Character::ResetHateRingData()
{
	if (IsPlayer()
		or not ObjHandle
		or not Handle)
	{
		return;
	}

	btl::HateRingManager::UpdateEnemy(Handle, ObjHandle, NO_INDEX);
}

void btl::Character::ActionIdle()
{
	if (IsTurn())
	{
		ActionState = 0;

		return;
	}

	switch (ActionState)
	{
		case 0:
		{
			ActionStorage.Idle.SendPowerDurationFrame = 10.0f;

			break;
		}
		case 1:
		{
			break;
		}
		case 2:
		{
			if (btl::ChainAttackManager::IsProc(true) and IsPlayer())
			{
				TurnToTarget();
			}

			if (IsBlade() and not Parameter->IsDummyBuddy())
			{
				if (IsSendPower())
				{
					ActionStorage.Idle.SendPowerElapsedFrame = 0.0f;
					ActionStorage.Idle.SendPowerDurationFrame = 30.0f;

					if (not IsKizunaLink() or IsBuff(btl::BuffType_ShackleBlade))
					{
						ExitSendPowerProc(1.0f);
					}
				}
				else if (not IsTurn())
				{
					if (btl::Character* BuddyCharacter = GetBuddyCharacter())
					{
						if (BuddyCharacter->IsBattle())
						{
							ActionStorage.Idle.SendPowerElapsedFrame += GetDeltaFrame(true);

							if (ActionStorage.Idle.SendPowerElapsedFrame >= ActionStorage.Idle.SendPowerDurationFrame and IsKizunaLink())
							{
								if (not ActionFlags.Test(btl::ActionFlag_ExitSendPower) and not IsBuff(btl::BuffType_ShackleBlade))
								{
									ActionStorage.Idle.SendPowerElapsedFrame = 0.0f;
									SendPowerState = 0;
								}
							}
						}
					}
				}
			}

			return;
		}
		case 3:
		{
			if (SetAnimation(btl::AnimationType_Damage) == btl::AnimationResult_Error)
			{
				ActionState = 2;

				return;
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			ActionState = 4;

			return;
		}
		case 4:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				return;
			}

			break;
		}
	}

	btl::ReactionType ReactionType = (btl::ReactionType)BTL_ACTION_PARAM_REACT_TYPE(ActionParamInt);

	if (ReactionType != btl::ReactionType_None)
	{
		if (SetReaction(ReactionType, BTL_ACTION_PARAM_REACT_LEVEL(ActionParamInt), nullptr, false, nullptr, nullptr, true))
		{
			return;
		}
	}

	if (Flags.Test(btl::CharacterFlag_FieldReaction))
	{
		Flags.Set(btl::CharacterFlag_ReturnField);
	}
	else
	{
		btl::AnimationResult AnimationResult;

		if (ActionParamInt == 1)
		{
			AnimationResult = SetAnimationDirect(btl::AnimationType_WeaponOutIdle);

			ActionParamInt = 0;
		}
		else
		{
			AnimationResult = SetAnimation(btl::AnimationType_WeaponOutIdle);
		}

		if (AnimationResult == btl::AnimationResult_Error)
		{
			SetAnimation(btl::AnimationType_WeaponInIdle);
		}

		Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
		Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

		ActionStorage.Idle.SendPowerElapsedFrame = 0.0f;
		ActionState = 2;
	}
}

void btl::Character::ActionCommandIdle(btl::ActionCommand& InCommand)
{
	switch (InCommand.Type)
	{
		case btl::ActionCommandType_MoveDirRate:
		{
			TurnToDirection(InCommand.MoveDirRate.GetDirection());
			SetAction(btl::ActionType_Move);

			break;
		}
		case btl::ActionCommandType_MoveLock:
		{
			if (InCommand.MoveLock.bTurnTarget)
			{
				TurnToTarget();
			}

			SetAction(btl::ActionType_Move);

			break;
		}
		case btl::ActionCommandType_SufferDamage:
		{
			ActionState = 3;
			ActionFlags.Clear(btl::ActionFlag_ExitSendPower);

			break;
		}
		case btl::ActionCommandType_BladeGuard:
		{
			if (IsBlade())
			{
				SetAction(btl::ActionType_BladeGuard);
			}

			break;
		}
	}
}

void btl::Character::ActionPutOutWeapon()
{
	switch (ActionState)
	{
		case 0:
		{
			if (not IsPlayer())
			{
				GfDataObjAcc DataAcc(ObjHandle);

				if (DataAcc.IsDispDrawWeapon())
				{
					GfSmallComObjAlpha::CreateWeapon(ObjHandle, 0.5f, 1.0f);
				}

				if (InitialReactionType != btl::ReactionType_None)
				{
					SetAction(btl::ActionType_Idle, false, BTL_ACTION_PARAM_REACT(InitialReactionType, InitialReactionLevel));

					InitialReactionType = btl::ReactionType_None;
					InitialReactionLevel = 0;
					InitialReactionRemaining = 0.0f;

					return;
				}
			}

			if (BanOperateFlags.Test(btl::BanOperateFlag_BladeChange))
			{
				SetAction(btl::ActionType_Idle, false, true);

				return;
			}

			if (SetAnimation(btl::AnimationType_PutOutWeapon) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			if (IsControlCharacter())
			{
				if (btl::Character* TargetCharacter = GetTargetCharacter())
				{
					int32 Level = GetLevel();
					int32 TargetLevel = TargetCharacter->GetLevel();

					if (TargetCharacter->IsNamed())
					{
						TargetLevel += 15;
					}

					NotifyTalkTrigger(btl::TalkTriggerType_BattleAdvantage, TargetLevel - Level);
				}
			}

			ActionState = 1;

			break;
		}
		case 1:
		{
			bCancelComboEnable = true;

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			return;
		}
	}

	if (ActionState == 1 and ObjId == GfBladeId_Hanabuster)
	{
		Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);
	}
}

void btl::Character::ActionPutAwayWeapon()
{
	if (Flags.Test(btl::CharacterFlag_ExitBattleForce))
	{
		SetAction(btl::ActionType_Idle);

		Flags.Set(btl::CharacterFlag_ReturnField);

		return;
	}

	switch (ActionState)
	{
		case 0:
		{
			if (ObjId == GfBladeId_Pneuma and IsBlade())
			{
				if (not btl::BladeChangeManager::IsRegister(ObjHandle))
				{
					btl::BladeChangeManager::StartBladeChange(GetBuddyObjHandle(), ObjHandle, btl::BattleGlobal::GetHomuraHikariSlot(), btl::BladeChangeType_AwakeningEndReset, false);
				}
			}
			else
			{
				if (IsHanaBusterReboot())
				{
					RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, 0.5f, false);
					RegisterAlphaAnimation(btl::AlphaType_SubEx, 0.0f, 0.5f, false);

					Flags.Clear(btl::CharacterFlag_HanaBusterReboot);
				}

				if (not IsPlayer())
				{
					GfDataObjAcc DataAcc(ObjHandle);

					if (DataAcc.IsDispDrawWeapon())
					{
						GfSmallComObjAlpha::CreateWeapon(ObjHandle, 0.5f, 0.0f);
					}
				}

				if (SetAnimation(btl::AnimationType_PutAwayWeapon) == btl::AnimationResult_Error)
				{
					SetAnimation(btl::AnimationType_WeaponOutIdle);
				}

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
				ActionState = 1;
			}

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				return;
			}

			Flags.Set(btl::CharacterFlag_ReturnField);

			break;
		}
	}
}

void btl::Character::ActionMove()
{
	switch (ActionState)
	{
		case 0:
		{
			if (not IsFlying() and (not IsPlayer() or not IsControlCharacter()))
			{
				Flags.Set(btl::CharacterFlag_CheckFall);
			}

			ActionState = 1;

			break;
		}
	}

	ActionStorage.Move.bMoving = false;
}

void btl::Character::ActionCommandMove(btl::ActionCommand& InCommand)
{
	ActionStorage.Move.bMoving = true;

	if (IsTurn() or IsSendPower())
	{
		return;
	}

	ActionStorage.Move.bMoving = false;

	switch (InCommand.Type)
	{
		case btl::ActionCommandType_MoveDirRate:
		{
			mm::Vec3 Direction = InCommand.MoveDirRate.GetDirection();
			float Speed = InCommand.MoveDirRate.Rate;

			TurnToDirection(Direction);

			if (not IsTurn())
			{
				if (btl::BattleChallengeManager::GetChallengeType() == GfArenaChallengeType_ThirdParty)
				{
					Speed *= btl::BalanceAccess::GetBattleChallengeMoveSpeedRate();
				}
				else
				{
					Speed *= GetKizunaMoveSpeedRate();
				}

				Speed *= 1.0f + SatisfyEnhanceCondition(btl::EnhanceType_MoveSpeedUp);
				Speed *= Parameter->GetMindEyeMoveSpeedRate();

				if (not IsPlayer() or IsLanding() or IsFlying() or (Position.Y - GetLandHeight() < 1.0f))
				{
					SetAnimation(InCommand.MoveDirRate.bFieldRun ? btl::AnimationType_Run : btl::AnimationType_MoveForward);

					AnimationSpeed = mm::Math::Max(Speed, 0.65f);
				}
				else
				{
					SetAnimation(btl::AnimationType_WeaponOutIdle);

					Speed *= 0.5f;

					AnimationSpeed = 1.0f;
				}

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

				if (InCommand.MoveDirRate.bFieldRun)
				{
					Speed *= Parameter->GetRunSpeed();
				}
				else
				{
					Speed *= Parameter->GetWalkSpeed();
				}

				LinearVelocity = Direction * (Speed * GetDeltaRealFrame());
			}

			ActionStorage.Move.bMoving = true;

			break;
		}
		case btl::ActionCommandType_MoveLock:
		{
			btl::AnimationType MoveAnimation;

			if (InCommand.MoveLock.bFieldRun)
			{
				MoveAnimation = btl::AnimationType_Run;
			}
			else if (InCommand.MoveLock.bTurnTarget)
			{
				if (InCommand.MoveLock.Input.Y > 0.0f)
				{
					MoveAnimation = btl::AnimationType_MoveForward;
				}
				else if (mm::Math::Abs(InCommand.MoveLock.Input.X) < mm::Math::Abs(InCommand.MoveLock.Input.Y))
				{
					MoveAnimation = btl::AnimationType_MoveBackward;
				}
				else
				{
					MoveAnimation = btl::AnimationType_MoveForward;
				}
			}
			else
			{
				MoveAnimation = btl::AnimationType_MoveBackward;
			}

			float Speed = 0.0f;

			switch (MoveAnimation)
			{
				case btl::AnimationType_MoveForward:
					Speed = Parameter->GetWalkSpeed();
					break;
				case btl::AnimationType_MoveBackward:
					Speed = Parameter->GetBackSpeed();
					break;
				case btl::AnimationType_Run:
					Speed = Parameter->GetRunSpeed();
					break;
			}

			if (btl::BattleChallengeManager::GetChallengeType() == GfArenaChallengeType_ThirdParty)
			{
				Speed *= btl::BalanceAccess::GetBattleChallengeMoveSpeedRate();
			}
			else
			{
				Speed *= GetKizunaMoveSpeedRate();
			}

			Speed *= 1.0f + SatisfyEnhanceCondition(btl::EnhanceType_MoveSpeedUp);
			Speed *= Parameter->GetMindEyeMoveSpeedRate();
			Speed *= GetDeltaRealFrame();

			if (InCommand.MoveLock.bTurnTarget)
			{
				mm::Vec3 TargetPosition;

				if (not btl::Utility::GetObjectPosition(TargetObjHandle, TargetPosition))
				{
					TargetPosition = Position + (TurnDirection * 5.0f);
				}

				if (InCommand.MoveLock.bSatellite)
				{
					float TargetDistance = mm::Vec3::DistanceXZ(Position, TargetPosition);
					float RemainingDistance = TargetDistance - (Speed * InCommand.MoveLock.Input.Y);
					float Angle = (mm::Math::Abs(Speed * InCommand.MoveLock.Input.X) / (RemainingDistance * MM_PI2)) * MM_PI2;
					mm::Vec3 ForwardDirection;

					if (not btl::Utility::CalcDirectionXZ(TargetPosition, Position, ForwardDirection))
					{
						ForwardDirection = mm::Vec3::UnitZ;
					}

					mm::Vec3 SideDirection = btl::Utility::GetCrossDirection(ForwardDirection, InCommand.MoveLock.Input.X >= 0.0f);
					btl::Utility::TurnDirectionAngle(ForwardDirection, SideDirection, Angle, true);

					LinearVelocity.X = TargetPosition.X + (RemainingDistance * ForwardDirection.X) - Position.X;
					LinearVelocity.Y = 0.0f;
					LinearVelocity.Z = TargetPosition.Z + (RemainingDistance * ForwardDirection.Z) - Position.Z;
				}
				else
				{
					mm::Vec3 ForwardDirection = btl::Utility::GetDirectionXZ(Position, TargetPosition);
					mm::Vec3 SideDirection = btl::Utility::GetCrossDirection(ForwardDirection, false);

					LinearVelocity = ((ForwardDirection * InCommand.MoveLock.Input.Y) + (SideDirection * InCommand.MoveLock.Input.X)) * Speed;
				}

				if (MoveAnimation == btl::AnimationType_MoveBackward)
				{
					TurnToTarget();
				}
				else
				{
					TurnToDirection(btl::Utility::NormalizedXZ(LinearVelocity));
				}
			}
			else
			{
				LinearVelocity = -TurnDirection * Speed;
			}

			if (not IsTurn())
			{
				if (IsLanding() or IsFlying() or (Position.Y - GetLandHeight() < 1.0f))
				{
					btl::AnimationResult AnimationResult = SetAnimation(MoveAnimation);

					if (AnimationResult == btl::AnimationResult_Error)
					{
						AnimationResult = SetAnimation(btl::AnimationType_MoveForward);
					}

					if (AnimationResult != btl::AnimationResult_Skip)
					{
						Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
						Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
					}

					AnimationSpeed = mm::Math::Max(mm::Vec2::Length(InCommand.MoveLock.Input), 0.65f);
				}
				else
				{
					SetAnimation(btl::AnimationType_WeaponOutIdle);

					Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
					Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

					LinearVelocity.X = LinearVelocity.X * 0.5f;
					LinearVelocity.Z = LinearVelocity.Z * 0.5f;
					AnimationSpeed = 1.0f;
				}
			}
			else
			{
				LinearVelocity = mm::Vec3::Zero;
			}

			ActionStorage.Move.bMoving = true;

			break;
		}
		case btl::ActionCommandType_BladeGuard:
		{
			if (IsBlade())
			{
				SetAction(btl::ActionType_BladeGuard);
			}

			break;
		}
	}
}

void btl::Character::ActionCommandEndMove()
{
	if (not IsReturnField() and not ActionStorage.Move.bMoving)
	{
		SetAction(btl::ActionType_Idle);
	}
}

void btl::Character::ActionKizunaMax()
{
	switch (ActionState)
	{
		case 0:
		{
			if (SetAnimation(btl::AnimationType_KizunaMax) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			ActionState = 1;

			break;
		}
		case 1:
		{
			if (GetAnimationFrame() < 30.0f)
			{
				break;
			}

			KizunaMaxProc();

			ActionState = 2;

			break;
		}
		case 2:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::ActionAttack()
{
	if (IsShackle())
	{
		SetAction(btl::ActionType_Idle);

		return;
	}

	bool bUpdateAttackData = false;

	switch (ActionState)
	{
		case 0:
		{
			if (ActionParamInt == 0)
			{
				ActionState = 1;
			}
			else if (ActionParamInt == 1)
			{
				ActionState = 6;
			}
			else
			{
				ActionState = 11;
			}

			SetAttackTarget(ActionParamInt ? AttackTargetObjHandle : TargetObjHandle);

			AttackHandle = btl::BattleGlobal::CreateAttackData(AttackTargetObjHandle);

			if (AttackFlags.Test(btl::AttackFlag_WeaponJustDistance))
			{
				btl::BattleGlobal::SetJustDistanceAttack(AttackHandle);
			}

			if (AttackPosition == btl::AttackPosition_Back)
			{
				btl::BattleGlobal::SetAchieveBackAttack(AttackHandle, true);
			}

			AttackArtsPaletteIndex = NO_INDEX;
			AttackArtsSlotIndex = ActionParamInt;
			AttackFlags.Set(btl::AttackFlag_AutoAttack);
			Flags.Set(btl::CharacterFlag_CheckFall);
			Flags.Set(btl::CharacterFlag_AttackTargetPlane);

			[[fallthrough]];
		}
		case 1:
		case 6:
		case 11:
		{
			TurnToAttackTarget();

			ActionState++;

			[[fallthrough]];
		}
		case 2:
		case 7:
		case 12:
		{
			bUpdateAttackData = true;

			if (IsTurn())
			{
				break;
			}

			if (IsControlCharacter())
			{
				btl::BattleGlobal::Tutorial(btl::TutorialType_Attack);
			}

			switch (ActionState)
			{
				case 2:
					AutoAttackIndex = 0;
					break;
				case 7:
					AutoAttackIndex = 1;
					break;
				case 12:
					AutoAttackIndex = 2;
					break;
			}

			if (SetAnimation(btl::AnimationType_Attack, false, AutoAttackIndex) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			const btl::ArtsSlotData& ArtsSlot = GetAttackArtsSlot();
			const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

			AnimationSpeed = ArtsData.GetActSpeed();
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackSpeedUp);
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackArtsSpeedUp);

			ApplyArtsNoWeapon(ArtsData);
			ApplyArtsMove(ArtsData);
			ApplyArtsIK(ArtsData);
			InitializeArtsEffect(ArtsSlot, ArtsData);
			NotifyTalkTrigger(btl::TalkTriggerType_AutoAttack, WeaponVoiceType);

			bAutoAttack = true;
			ActionState++;

			[[fallthrough]];
		}
		case 3:
		case 8:
		case 13:
		{
			bUpdateAttackData = true;

			CheckAttackTiming();

			if (Action != btl::ActionType_Attack)
			{
				return;
			}

			if (AttackFlags.Test(btl::AttackFlag_CancelCombo))
			{
				bCancelComboEnable = true;
			}

			if (IsAnimationLoop())
			{
				if (not IsAnimationLoopCountEnd(GetAttackArtsData()))
				{
					break;
				}
			}
			else
			{
				if (not IsAnimationEnd())
				{
					break;
				}
			}

			const btl::ArtsSlotData& ArtsSlot = GetAttackArtsSlot();
			const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

			if (ArtsData.GetArtsType() == GfArtsType_HateReset)
			{
				ResetHate();
			}

			FinalizeArtsEffect(true);

			bAutoAttack = false;
			bCancelComboEnable = true;

			ActionState++;

			break;
		}
		case 4:
		case 9:
		case 14:
		{
			if (SetAnimation(btl::AnimationType_Attack, false, AutoAttackIndex, 1) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			const btl::ArtsSlotData& ArtsSlot = GetAttackArtsSlot();
			const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

			AnimationSpeed = ArtsData.GetActSpeed();
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackSpeedUp);
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackArtsSpeedUp);

			ActionState++;

			[[fallthrough]];
		}
		case 5:
		case 10:
		case 15:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				return;
			}

			bCancelComboEnable = false;

			SetAction(btl::ActionType_Idle);

			break;
		}
	}

	if (bUpdateAttackData)
	{
		btl::BattleGlobal::UpdateAttackData(AttackHandle);
	}
}

void btl::Character::ActionCommandAttack(btl::ActionCommand& InCommand)
{
	switch (InCommand.Type)
	{
		case btl::ActionCommandType_MoveDirRate:
		{
			TurnToDirection(InCommand.MoveDirRate.GetDirection());
			SetAction(btl::ActionType_Move);

			break;
		}
		case btl::ActionCommandType_MoveLock:
		{
			TurnToTarget();
			SetAction(btl::ActionType_Move);

			break;
		}
		case btl::ActionCommandType_AttackRepelled:
		{
			SetAction(btl::ActionType_Repelled);

			break;
		}
	}
}

void btl::Character::ActionArts()
{
	if (IsShackle())
	{
		SetAction(btl::ActionType_Idle);

		return;
	}

	btl::ArtsSlotData& ArtsSlot = GetArtsSlot(ActionParamInt);
	const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();
	bool bUpdateAttack = false;
	bool bReturnIdle = false;

	switch (ActionState)
	{
		case 0:
		{
			if (Parameter->IsLadyTarget())
			{
				ActionState = 1;

				break;
			}
			else
			{
				StartAngryArts(ArtsData);

				ActionState = 1;
			}

			[[fallthrough]];
		}
		case 1:
		{
			GfObjHandle ArtsTargetObjHandle = TargetObjHandle;

			if (ArtsData.GetArtsType() == GfArtsType_Eat)
			{
				ArtsTargetObjHandle = btl::AIUtility::GetCharacterObjHandle(btl::AIUtility::GetEatTargetCharacterId(ObjHandle, FLT_MAX));

				if (not ArtsTargetObjHandle)
				{
					SetAction(btl::ActionType_Idle);

					return;
				}
			}

			SetAttackTarget(ArtsTargetObjHandle);

			ActionFlags.Set(btl::ActionFlag_HealArts, ArtsData.CheckHealArts(ArtsSlot.GetLevel()));
			ActionFlags.Set(btl::ActionFlag_GuardArts, ArtsData.GetArtsType() == GfArtsType_Guard);

			if (not btl::ChainAttackManager::IsFullBurst() and not CheckRandSatisfyEnhanceCondition(btl::EnhanceType_ArtsRecastKeep))
			{
				ArtsSlot.ResetRecast(false);
			}

			if (IsForward())
			{
				AddBladeArtsRecast(btl::BladeArtsRecastType_DriverArts, 0.0f);

				GfAttribute Attribute = GetArtsAttribute(ArtsData, btl::AttackHandle());

				if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(ArtsTargetObjHandle))
				{
					if (Attribute == TargetCharacter->Parameter->GetWeakAttribute())
					{
						AddBladeArtsRecast(btl::BladeArtsRecastType_WeakAttribute, 0.0f);
					}
				}
			}

			if (IsPlayer() and btl::ChainAttackManager::IsProc(true))
			{
				if (btl::Character* BuddyCharacter = GetBuddyCharacter())
				{
					BuddyCharacter->RecoverNextBladeArtsRecast();
				}
			}

			AttackHandle = btl::BattleGlobal::CreateAttackData(ArtsTargetObjHandle);

			if (AttackFlags.Test(btl::AttackFlag_WeaponJustDistance))
			{
				btl::BattleGlobal::SetJustDistanceAttack(AttackHandle);
			}

			if (AttackPosition == btl::AttackPosition_Back and IsBackAttackArtsTarget(ArtsData.GetTargetType()))
			{
				btl::BattleGlobal::SetAchieveBackAttack(AttackHandle, true);
			}

			AttackArtsPaletteIndex = NO_INDEX;
			AttackArtsSlotIndex = ActionParamInt;
			AttackFlags.Clear(btl::AttackFlag_AutoAttack);
			Flags.Set(btl::CharacterFlag_CheckFall);
			Flags.Set(btl::CharacterFlag_AttackTargetPlane);

			if (ArtsData.GetEffect() == btl::ArtsEffectType_GimmickDirection)
			{
				mm::Vec3 Point1;
				mm::Vec3 Point2;
				mm::Vec3 Direction;

				if (btl::AIUtility::GetGimmickPoint(Point1, 2)
					and btl::AIUtility::GetGimmickPoint(Point2, 1)
					and btl::Utility::CalcDirectionXZ(Point1, Point2, Direction))
				{
					TurnToDirection(Direction);
				}
			}
			else
			{
				if (IsPlayer() or mm::OneOf(ArtsData.GetEnemyRotationAssist(), btl::ArtsRotationAssist_Start, btl::ArtsRotationAssist_StartEnd))
				{
					TurnToAttackTarget();
				}
			}

			CheckPermitArts(AttackHandle);
			CheckPowerCharge(AttackHandle);
			CheckAngryArts(AttackHandle);

			if (DriverArtsExecCount != UINT8_MAX)
			{
				DriverArtsExecCount++;
			}

			if (ArtsData.IsNoDead())
			{
				bNoDead = true;
			}

			if (not IsPlayer())
			{
				CheckFutureView(AttackHandle, ArtsSlot, ArtsData);
			}

			ActionState = 2;

			[[fallthrough]];
		}
		case 2:
		{
			bUpdateAttack = true;

			if (IsTurn())
			{
				break;
			}

			ApplyArtsNoWeapon(ArtsData);

			if (SetAnimation(btl::AnimationType_DriverArts, false, ArtsData.GetActIndex() - 1, 0) == btl::AnimationResult_Error)
			{
				bReturnIdle = true;

				break;
			}

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			AnimationSpeed = ArtsData.GetActSpeed();
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackArtsSpeedUp);
			AnimationSpeed *= Parameter->GetMindEyeArtsSpeedRate();

			ApplyArtsMove(ArtsData);
			ApplyArtsIK(ArtsData);
			InitializeArtsEffect(ArtsSlot, ArtsData);

			float DamageRateAdd = 0.0f;
			bool bEnhanceUI = false;

			if (ActionFlags.Test(btl::ActionFlag_CancelCombo))
			{
				if (CancelComboAutoAttackIndex != NO_INDEX)
				{
					DamageRateAdd = btl::BalanceAccess::GetAutoAttackCancelDamageRate(CancelComboAutoAttackIndex);
				}

				btl::EnhanceEffect EnhanceEffect;

				if (SatisfyEnhanceCondition(EnhanceEffect, btl::EnhanceType_AutoAttackCancelArtDamageUp))
				{
					DamageRateAdd += EnhanceEffect.Rate;
					bEnhanceUI = EnhanceEffect.bUI;
				}
			}

			if (DriverArtsExecCount == 1)
			{
				btl::EnhanceEffect EnhanceEffect;

				if (SatisfyEnhanceCondition(EnhanceEffect, btl::EnhanceType_FirstDriverArtDamageUp))
				{
					DamageRateAdd += EnhanceEffect.Rate;
					bEnhanceUI = bEnhanceUI or EnhanceEffect.bUI;
				}
			}

			if (DamageRateAdd != 0.0f)
			{
				btl::BattleGlobal::MulAttackDamageRate(AttackHandle, 1.0f + DamageRateAdd, bEnhanceUI);
			}

			PlayArtsSe(ArtsData);
			SpeakArtsVoice(ArtsData);
			FluctuateKizuna(btl::KizunaFluctuateType_DriverArts, 1.0f);

			ActionState = 3;

			[[fallthrough]];
		}
		case 3:
		{
			bUpdateAttack = true;

			if (not IsAnimationEnd())
			{
				break;
			}

			if (TurnSize == 0)
			{
				TurnToAttackTarget();
			}

			if (SetAnimation(btl::AnimationType_DriverArts, false, ArtsData.GetActIndex() - 1, 1) == btl::AnimationResult_Error)
			{
				bReturnIdle = true;

				break;
			}

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			AnimationSpeed = ArtsData.GetActSpeed();
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackArtsSpeedUp, 1);
			AnimationSpeed *= Parameter->GetMindEyeArtsSpeedRate();

			ApplyArtsMove(ArtsData);

			ActionStorage.DriverArts.GuardRecoveryElapsedFrame = 0.0f;
			ActionState = 4;

			break;
		}
		case 4:
		{
			bUpdateAttack = true;

			CheckAttackTiming();

			if (Action != btl::ActionType_Arts)
			{
				return;
			}

			if (not bCancelComboEnable)
			{
				if (AttackFlags.Test(btl::AttackFlag_CancelCombo))
				{
					bCancelComboEnable = true;

					ActionFlags.Clear(btl::ActionFlag_HealArts);

					if (ArtsData.GetArtsType() == GfArtsType_Guard)
					{
						AttackFlags.Set(btl::AttackFlag_ArtsMove);
					}
					else
					{
						AttackFlags.Set(btl::AttackFlag_ArtsCancelCombo, SatisfyEnhanceCondition(btl::EnhanceType_DriverArtsCancelCombo) > 0.0f);
					}
				}
			}

			if (IsAnimationLoop())
			{
				if (btl::BattleGlobal::IsBattle())
				{
					if (ArtsData.GetArtsType() == GfArtsType_Guard)
					{
						if (not btl::ChainAttackManager::IsProc(false))
						{
							ActionStorage.DriverArts.GuardRecoveryElapsedFrame += GetDeltaFrame(true);

							if (ActionStorage.DriverArts.GuardRecoveryElapsedFrame < ArtsData.GetDamage(ArtsSlot.GetLevel()))
							{
								break;
							}
						}
					}
					else
					{
						if (not IsAnimationLoopEnd() or AnimationLoopIndex < ArtsData.GetLoopCount())
						{
							break;
						}
					}
				}
			}
			else
			{
				if (not IsAnimationEnd())
				{
					break;
				}
			}

			if (SetAnimation(btl::AnimationType_DriverArts, false, ArtsData.GetActIndex() - 1, 2) == btl::AnimationResult_Error)
			{
				bReturnIdle = true;

				break;
			}

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			AnimationSpeed = ArtsData.GetActSpeed();
			AnimationSpeed += SatisfyEnhanceCondition(btl::EnhanceType_AutoAttackArtsSpeedUp, 1);
			AnimationSpeed *= Parameter->GetMindEyeArtsSpeedRate();

			if (ArtsData.GetArtsType() == GfArtsType_HateReset)
			{
				ResetHate();
			}

			SetBladeSupportCondition(btl::BuffType_RechargeBoost);

			ActionFlags.Clear(btl::ActionFlag_HealArts);
			ActionFlags.Clear(btl::ActionFlag_GuardArts);
			bNoDead = false;
			bCancelComboEnable = true;
			ActionState = 5;

			break;
		}
		case 5:
		{
			SetBladeSupportCondition(btl::BuffType_RechargeBoost);

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			bReturnIdle = true;

			FinalizeArtsEffect(true);
			ResetChangeActionStopSeData();

			ActionFlags.Clear(btl::ActionFlag_HealArts);
			ActionFlags.Clear(btl::ActionFlag_GuardArts);
			bCancelComboEnable = false;

			break;
		}
	}

	if (not IsPlayer() and not AttackFlags.Test(btl::AttackFlag_ArtsDamageTiming))
	{
		if (not ActionFlags.Test(btl::ActionFlag_EnemyArtsInterrupt))
		{
			if (btl::SpAttackManager::IsProc() or btl::ChainAttackManager::IsProc(true))
			{
				ActionFlags.Set(btl::ActionFlag_EnemyArtsInterrupt);
			}
		}
	}

	ApplyArtsGravity(ArtsData);

	if (bUpdateAttack)
	{
		btl::BattleGlobal::UpdateAttackData(AttackHandle);
	}

	if (bReturnIdle)
	{
		SetAction(btl::ActionType_Idle);

		if (not IsPlayer() and mm::OneOf(ArtsData.GetEnemyRotationAssist(), btl::ArtsRotationAssist_End, btl::ArtsRotationAssist_StartEnd))
		{
			TurnToTarget();
		}
	}
}

void btl::Character::ActionCommandArts(btl::ActionCommand& InCommand)
{
	switch (InCommand.Type)
	{
		case btl::ActionCommandType_MoveDirRate:
		{
			if (AttackFlags.Test(btl::AttackFlag_ArtsMove))
			{
				TurnToDirection(InCommand.MoveDirRate.GetDirection());
				SetAction(btl::ActionType_Move);
			}

			break;
		}
		case btl::ActionCommandType_MoveLock:
		{
			if (AttackFlags.Test(btl::AttackFlag_ArtsMove))
			{
				if (InCommand.MoveLock.bTurnTarget)
				{
					TurnToTarget();
				}

				SetAction(btl::ActionType_Move);
			}

			break;
		}
		case btl::ActionCommandType_AttackRepelled:
		{
			SetAction(btl::ActionType_Repelled);

			break;
		}
	}
}

void btl::Character::ActionBladeArts()
{
	btl::ArtsPaletteData& ArtsPalette = GetArtsPalette();
	btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(ActionParamInt);
	const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();
	bool bUpdateAttack = false;
	bool bReturnIdle = false;
	uint8 DirectorStep = 0;

	switch (ActionState)
	{
		case 0:
		{
			GfObjHandle ArtsTargetObjHandle = btl::BladeArtsManager::GetTargetObjHandle(ObjHandle);

			if (not ArtsTargetObjHandle)
			{
				if (GetGroupIndex() == btl::DataManager::GetPermitGroupIndex())
				{
					ArtsTargetObjHandle = btl::DataManager::GetPermitTargetObjHandle();
				}
			}

			if (not ArtsTargetObjHandle)
			{
				if (IsDriver())
				{
					ArtsTargetObjHandle = TargetObjHandle;
				}
				else
				{
					ArtsTargetObjHandle = GetBuddyCharacter()->GetAttackTargetObjHandle();

					if (not ArtsTargetObjHandle)
					{
						ArtsTargetObjHandle = GetBuddyCharacter()->GetTargetObjHandle();
					}
				}
			}

			if (IsDriver())
			{
				if (DriverType != GfDriverType_Monster)
				{
					TurnToObject(GetBuddyObjHandle());
				}

				SetAttackTarget(ArtsTargetObjHandle);
			}
			else
			{
				ActionFlags.Set(btl::ActionFlag_Return, ArtsData.IsBladeReturn());

				SetAttackTarget(ArtsTargetObjHandle);
				TurnToAttackTarget();

				ActionFlags.Clear(btl::ActionFlag_WeaponAnimationFade);
			}

			if (IsPlayer() and not btl::ChainAttackManager::IsFullBurst() and GetGroupIndex() == btl::DataManager::GetPermitGroupIndex())
			{
				if (btl::DataManager::GetPermitElementalComboStage() == btl::ELEM_COMBO_STAGE_MAX and btl::DataManager::GetPermitTargetObjHandle() == ArtsTargetObjHandle)
				{
					ElementalComboDirectorState = 1;
					ElementalComboDirectorComboId = btl::DataManager::GetPermitElementalComboId();

					btl::BattleGlobal::SetElementalComboImmortal(ArtsTargetObjHandle);
				}
			}

			if (not btl::ChainAttackManager::IsProc(true) and (IsBlade() or ElementalComboDirectorState != 0))
			{
				SetUpperCollisionPriority(GfColiPrio_BladeArts);
			}

			AttackArtsPaletteIndex = NO_INDEX;
			AttackArtsSlotIndex = ActionParamInt;
			AttackFlags.Clear(btl::AttackFlag_AutoAttack);
			ActionState = 1;

			[[fallthrough]];
		}
		case 1:
		{
			if (IsTurn())
			{
				break;
			}

			if (IsDriver())
			{
				if (ActionParamFloat >= 0.0f)
				{
					if (IsPlayer() or DriverType != GfDriverType_Monster)
					{
						if (SetAnimation(btl::AnimationType_PassWeapon, false) == btl::AnimationResult_Error)
						{
							if (Animation != btl::AnimationType_WeaponOutIdle)
							{
								SetAnimation(btl::AnimationType_WeaponOutIdle);

								break;
							}
						}

						Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
						Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
					}

					NotifyTalkTrigger(btl::TalkTriggerType_PassWeapon);
					PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_PassWeapon, nullptr, false);
				}

				ActionState = 2;
			}
			else
			{
				if (not btl::ChainAttackManager::IsProc(true) and not CheckRandSatisfyEnhanceCondition(btl::EnhanceType_ArtsRecastKeep))
				{
					ArtsPalette.ResetArtsRecast(false);
					ArtsPalette.ResetSpAttackRecast();
				}

				ApplyArtsNoWeapon(ArtsData);

				if (SetAnimation(btl::AnimationType_BladeArts, false, ArtsData.GetActIndex() - 1, 0) == btl::AnimationResult_Error)
				{
					if (Animation != btl::AnimationType_WeaponOutIdle)
					{
						SetAnimation(btl::AnimationType_WeaponOutIdle);

						break;
					}
				}

				Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

				AttackHandle = btl::BattleGlobal::CreateAttackData(AttackTargetObjHandle);

				if (AttackFlags.Test(btl::AttackFlag_WeaponJustDistance))
				{
					btl::BattleGlobal::SetJustDistanceAttack(AttackHandle);
				}

				if (AttackPosition == btl::AttackPosition_Back and IsBackAttackArtsTarget(ArtsData.GetTargetType()))
				{
					btl::BattleGlobal::SetAchieveBackAttack(AttackHandle, true);
				}

				ApplyArtsMove(ArtsData);
				CheckPermitArts(AttackHandle);

				if (ActionParamInt == 2 and ElementalComboDirectorState == 0)
				{
					DispBladeSkinLine(true, 1.5f);
				}

				InitializeArtsEffect(ArtsSlot, ArtsData);

				if (ArtsSlot.GetIndex() < 3)
				{
					FluctuateTrust(btl::TrustFluctuateType_BladeArts1 + ArtsSlot.GetIndex());
				}

				if (ElementalComboDirectorState != 0 or IsControlCharacterGroup())
				{
					btl::BladeArtsManager::StartButtonChallenge(ObjHandle);
				}

				AchieveCondition(btl::AchievementType_BladeArts, ArtsSlot.GetArtsId());

				Flags.Set(btl::CharacterFlag_CheckFall);

				PlayArtsSe(ArtsData);

				if (ActionParamInt == 2 and ObjId == GfBladeId_KOS_MOS)
				{
					GfGameUtil::SetKosMosArts3EnableBothWeapon(ObjHandle, true);
				}

				if (not IsPlayer())
				{
					btl::Character* DriverCharacter = this;

					if (IsBlade())
					{
						if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
						{
							DriverCharacter = BuddyCharacter;
						}
					}

					if (DriverCharacter->DriverType == GfDriverType_Monster)
					{
						Flags.Set(btl::CharacterFlag_WeaponMount);
						Flags.Set(btl::CharacterFlag_WeaponAlphaUpdate);

						GfObjUtil::ResetWeaponMotion(ObjHandle, GfObjMountType_Blade);
					}
				}

				StartAngryArts(ArtsData);
				CheckAngryArts(AttackHandle);

				if (not IsPlayer())
				{
					CheckFutureView(AttackHandle, ArtsSlot, ArtsData);
				}

				ActionState = 12;
			}

			break;
		}
		case 2:
		{
			if (ActionParamFloat >= 0.0f and (IsPlayer() or DriverType != GfDriverType_Monster))
			{
				if (not IsAnimationEnd() and AlphaSetRate[btl::AlphaSetType_Weapon] > 0.0f)
				{
					break;
				}
			}

			if (DriverType != GfDriverType_Monster)
			{
				if (AlphaSetRate[btl::AlphaSetType_Weapon] > 0.0f)
				{
					RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 0.0f, 0.0f, false);
				}

				GfSmallComMount::Create(ObjHandle, GfObjMountType_Blade);
			}

			if (ActionParamFloat < 0.0f)
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, 0.0f, false);
			}

			ActionState = 3;

			break;
		}
		case 3:
		{
			if (DriverType != GfDriverType_Monster and Flags.Test(btl::CharacterFlag_WeaponMount))
			{
				GfSmallComMount::Create(ObjHandle, GfObjMountType_Blade);

				ActionStorage.BladeArts.Counter++;

				if (ActionStorage.BladeArts.Counter < 10)
				{
					break;
				}
			}

			ActionStorage.BladeArts.Counter = 0;
			ActionState = 5;

			[[fallthrough]];
		}
		case 4:
		case 5:
		{
			if (ActionState == 5)
			{
				if (not btl::BladeArtsManager::NotifyProgress(ObjHandle))
				{
					break;
				}
			}

			if (IsPlayer() or DriverType != GfDriverType_Monster)
			{
				bool bSkipCheer = false;

				if (ActionParamFloat >= 0.0f)
				{
					if (IsAnimationEnd())
					{
						bSkipCheer = true;
					}
				}
				else if (Animation == btl::AnimationType_Cheer)
				{
					bSkipCheer = true;
				}

				if (not bSkipCheer)
				{
					if (SetAnimation(btl::AnimationType_Cheer, false, 0, 0, false) == btl::AnimationResult_Error)
					{
						ActionState = 4;

						break;
					}
				}
			}

			ActionState = 6;

			[[fallthrough]];
		}
		case 6:
		case 7:
		{
			if (SetAnimation(btl::AnimationType_Cheer) == btl::AnimationResult_Error)
			{
				if (IsPlayer() or DriverType != GfDriverType_Monster)
				{
					SetAnimation(btl::AnimationType_WeaponInIdle);
				}
				else
				{
					SetAnimation(btl::AnimationType_WeaponOutIdle);
				}
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			if (ActionState == 6)
			{
				if (IsControlCharacter() and ElementalComboDirectorState == 0)
				{
					SetBanOperateFlag(btl::BanOperateFlag_BladeArts, false);
				}

				ActionState = 8;
			}
			else
			{
				ActionState = 9;
			}

			break;
		}
		case 8:
		{
			if (not btl::BladeArtsManager::IsRegister(ObjHandle))
			{
				ActionState = 9;
			}

			break;
		}
		case 9:
		{
			SetBanOperateFlag(btl::BanOperateFlag_BladeArts, true);

			if (IsPlayer() or DriverType != GfDriverType_Monster)
			{
				GfSmallComMount::Create(ObjHandle, GfObjMountType_Out);

				SetAnimation(btl::AnimationType_PassWeapon, false, 1, 0, true);

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			}

			BladeActionType = btl::BladeActionType_None;
			bCancelComboEnable = true;

			ResetRequestPermit();
			PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_ReturnWeapon, nullptr, false);
			NotifyTalkTrigger(btl::TalkTriggerType_Affirm);

			if (IsControlCharacterGroup())
			{
				btl::BattleGlobal::Tutorial(btl::TutorialType_ElementalComboTry);
			}

			ActionState = 10;

			break;
		}
		case 10:
		{
			if (IsPlayer() or DriverType != GfDriverType_Monster)
			{
				if (not IsAnimationLoop() and not IsAnimationEnd())
				{
					break;
				}

				if (AlphaSetRate[btl::AlphaSetType_Weapon] <= 0.0f)
				{
					RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(5.0f), false);
				}
			}

			TurnToTarget();
			SetBanOperateFlag(btl::BanOperateFlag_BladeArts, false);

			bReturnIdle = true;

			break;
		}
		case 11:
		{
			if (DriverType != GfDriverType_Monster and Flags.Test(btl::CharacterFlag_WeaponMount))
			{
				GfSmallComMount::Create(ObjHandle, GfObjMountType_Blade);

				ActionStorage.BladeArts.Counter++;

				if (ActionStorage.BladeArts.Counter < 10)
				{
					break;
				}
			}

			if (not btl::BladeArtsManager::NotifyProgress(ObjHandle))
			{
				break;
			}

			ActionStorage.BladeArts.Counter = 0;
			ActionState = 6;

			break;
		}
		case 12:
		{
			bUpdateAttack = true;

			switch (ElementalComboDirectorState)
			{
				case 1:
					DirectorStep = 1;
					break;
				case 2:
					DirectorStep = 2;
					break;
			}

			if (not IsAnimationEnd())
			{
				break;
			}

			if (TurnSize == 0)
			{
				TurnToTarget();
			}

			SetAnimation(btl::AnimationType_BladeArts, false, ArtsData.GetActIndex() - 1, 1);

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			ApplyArtsMove(ArtsData);
			ApplyArtsIK(ArtsData);
			FluctuateKizuna(btl::KizunaFluctuateType_BladeArts, 1.0f);

			if (ElementalComboDirectorState == 0)
			{
				SpeakArtsVoice(ArtsData);
			}

			ActionStorage.BladeArts.bEndVoiceTrigger = false;
			ActionState = 13;

			break;
		}
		case 13:
		{
			bUpdateAttack = true;

			CheckAttackTiming();

			if (Action != btl::ActionType_BladeArts)
			{
				return;
			}

			if (AttackFlags.Test(btl::AttackFlag_CancelCombo))
			{
				bCancelComboEnable = true;
			}

			if (AttackFlags.Test(btl::AttackFlag_ArtsDamageTiming)
				and not ActionFlags.Test(btl::ActionFlag_WeaponAnimationFade)
				and not ActionFlags.Test(btl::ActionFlag_NoWeapon))
			{
				if (AlphaInfos[btl::AlphaType_WeaponBladeArts].Alpha == 0.0f)
				{
					RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(5.0f), false);
				}
			}

			if (not ActionStorage.BladeArts.bEndVoiceTrigger)
			{
				if (ActionParamInt == 2 and ObjId == GfBladeId_Hanabuster)
				{
					if (GetAnimationFrame() >= 135.0f)
					{
						NotifyTalkTrigger(btl::TalkTriggerType_HanaBusterArtsLv3);

						ActionStorage.BladeArts.bEndVoiceTrigger = true;
					}
				}
				else
				{
					ActionStorage.BladeArts.bEndVoiceTrigger = true;
				}
			}

			if (IsAnimationLoop())
			{
				if (not IsAnimationLoopCountEnd(ArtsData))
				{
					break;
				}
			}
			else
			{
				if (not IsAnimationEnd())
				{
					break;
				}
			}

			if (SetAnimation(btl::AnimationType_BladeArts, false, ArtsData.GetActIndex() - 1, 2) == btl::AnimationResult_Error)
			{
				bReturnIdle = true;
			}

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);
			bCancelComboEnable = true;

			DeleteElementalComboDirectorSlow();
			ResetRequestPermit();

			if (ArtsData.GetArtsType() == GfArtsType_HateReset)
			{
				ResetHate();
			}

			if (ElementalComboDirectorState != 0)
			{
				DirectorStep = 3;
			}

			ActionState = 14;

			break;
		}
		case 14:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				if (Flags.Test(btl::CharacterFlag_WeaponMount) or not ArtsData.IsBladeReturn())
				{
					break;
				}

				if (GetAnimationFrame() < (GetAnimationLengthFrame() - 5.0f))
				{
					break;
				}
			}
			else
			{
				bReturnIdle = true;
			}

			ResetCollisionPriority();
			DispBladeSkinLine(false, 1.0f);
			FinalizeArtsEffect(true);

			if (ActionFlags.Test(btl::ActionFlag_NoWeapon))
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponAction, 1.0f, 0.0f, false);
				RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 0.0f, 0.0f, false);

				ActionFlags.Clear(btl::ActionFlag_NoWeapon);
			}

			if (ActionParamInt == 2 and ObjId == GfBladeId_KOS_MOS)
			{
				GfGameUtil::SetKosMosArts3EnableBothWeapon(ObjHandle, false);
			}

			if (not IsPlayer())
			{
				if (GetDriverType() == GfDriverType_Monster)
				{
					Flags.Clear(btl::CharacterFlag_WeaponMount);
				}
			}

			if (not ArtsData.IsBladeReturn())
			{
				if (AlphaSetRate[btl::AlphaSetType_Weapon] > 0.0f)
				{
					RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 0.0f, 0.0f, false);
				}

				bCancelComboEnable = false;

				bReturnIdle = true;

				break;
			}

			if (bReturnIdle)
			{
				SetAnimation(btl::AnimationType_WeaponOutIdle);

				bReturnIdle = false;
			}

			RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, ml::FrameToTime(4.0f), false);

			ActionStorage.BladeArts.ElapsedTime = 0.0f;
			ActionState = 101;

			break;
		}
		case 101:
		{
			ActionStorage.BladeArts.ElapsedTime += GetDeltaTime(true, true);

			if (ActionStorage.BladeArts.ElapsedTime <= 0.5f and AlphaSetRate[0] > 0.0f)
			{
				break;
			}

			SetAnimation(btl::AnimationType_WeaponOutIdle);
			SetWarpPosition(ActionStartPosition, true);
			SetWarpDirectionFaceBuddy();

			ActionFlags.Clear(btl::ActionFlag_Return);
			ActionState = 102;

			break;
		}
		case 102:
		{
			SetAnimationDirect(btl::AnimationType_BladeAppear);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, ml::FrameToTime(4.0f), false);

			ActionState = 103;

			break;
		}
		case 103:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			bReturnIdle = true;

			break;
		}
	}

	if (IsDriver())
	{
		if (Animation == btl::AnimationType_Cheer)
		{
			TurnToObject(GetBuddyObjHandle());
		}

		if (mm::Math::IsWithin(ActionState, 4, 8)
			and BladeActionType == btl::BladeActionType_None
			and btl::BladeArtsManager::IsBladeAttack(ObjHandle))
		{
			BladeActionType = btl::BladeActionType_Arts;
		}
	}
	else
	{
		ApplyArtsGravity(ArtsData);

		if (DirectorStep)
		{
			ElementalComboDirectorProc(ArtsData, DirectorStep);
		}
	}

	ActionStorage.BladeArts.bDriverMove = ActionState == 8 ? 1 : 0;

	if (bUpdateAttack)
	{
		btl::BattleGlobal::UpdateAttackData(AttackHandle);
	}

	if (bReturnIdle)
	{
		ResetChangeActionStopSeData();
		SetAction(btl::ActionType_Idle);
	}
}

void btl::Character::ActionBladeChange()
{
	if (ActionState == 0)
	{
		if (IsBlade())
		{
			if (ActionParamInt)
			{
				ActionState = 9;
			}
			else
			{
				ActionState = 7;
			}
		}
		else
		{
			ActionState = 1;
		}
	}

	bool bChainAttack = btl::ChainAttackManager::IsProc(true) and not btl::ChainAttackManager::IsResult();

	switch (ActionState)
	{
		case 1:
		case 2:
		{
			if (bChainAttack)
			{
				TurnToObject(GetBuddyObjHandle());
				SetAnimation(btl::AnimationType_PassWeapon);
				PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_PassWeapon, nullptr, false);
			}
			else
			{
				SetAnimation(btl::AnimationType_WeaponChangeOut);
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			Parameter->SetProgressCoolTime(false);

			uint32 BladeSlot = btl::BladeChangeManager::GetBladeChangeSlot(ObjHandle);

			if (IsControlCharacter())
			{
				if (btl::GroupData* Group = GetGroup())
				{
					btl::GroupBladeData& GroupBlade = Group->GetBlade(BladeSlot);

					if (GroupBlade.IsFightComboOpportunity() or GroupBlade.IsElementalComboOpportunity())
					{
						btl::BattleGlobal::SetSuspendCombo(true);
					}
				}
			}

			RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 0.0f, ml::FrameToTime(8.0f), false);

			BladeActionType = btl::BladeActionType_Change;
			AnimationMoveDistanceCache.Clear();

			if (ActionState == 1)
			{
				if (BladeSlot == GF_DRIVER_BLADE_SLOT_PNEUMA)
				{
					NotifyTalkTrigger(btl::TalkTriggerType_Awakening, 0, 0);
				}
				else if (not mm::OneOf(btl::BladeChangeManager::GetBladeChangeType(ObjHandle),
					btl::BladeChangeType_AwakeningEndBattle,
					btl::BladeChangeType_AwakeningEndField,
					btl::BladeChangeType_AwakeningEndReset))
				{
					GfDataObjAcc BladeDataAcc(GfGameParty::GetHandleBlade(GetGroupIndex(), BladeSlot));
					int32 Param1 = mm::String::ToInt(BladeDataAcc.GetVoice());
					int32 Param2 = 0;

					if (Param1)
					{
						if (Param1 == 231)
						{
							Param2 = 77;
						}
						else if (Param1 == 232)
						{
							Param2 = 78;
						}
						else if (Param1 > 500)
						{
							Param2 = Param1 - 431;
						}
						else
						{
							Param2 = Param1 + 10;
						}
					}

					NotifyTalkTrigger(btl::TalkTriggerType_BladeChange, Param1, Param2);
				}
			}

			ActionState = 3;

			[[fallthrough]];
		}
		case 3:
		{
			if (bChainAttack)
			{
				break;
			}

			if (btl::BladeChangeManager::IsRegister(ObjHandle) and not btl::BladeChangeManager::IsReceiveLater(ObjHandle))
			{
				break;
			}

			ActionState = 4;

			[[fallthrough]];
		}
		case 4:
		{
			if (not bChainAttack)
			{
				SetAnimation(btl::AnimationType_WeaponChangeIn);

				AnimationSpeed = btl::BalanceAccess::GetBladeChangeAnimationSpeed();
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			}

			BladeActionType = btl::BladeActionType_None;
			BanOperateFlags.Clear(btl::BanOperateFlag_BladeChange);
			bCancelComboEnable = true;

			float CancelComboDuration = btl::BalanceAccess::GetBladeChangeCancelComboDuration();
			float CancelComboAddRate = SatisfyEnhanceCondition(btl::EnhanceType_CancelComboWindowUp);

			if (CancelComboAddRate > 0.0f)
			{
				CancelComboDuration += CancelComboDuration * CancelComboAddRate;
			}

			CancelComboRemaining = CancelComboDuration;

			Parameter->SetProgressCoolTime(true);

			if (IsControlCharacter())
			{
				btl::BattleGlobal::SetSuspendCombo(false);
			}

			ActionState = 5;

			break;
		}
		case 5:
		{
			if (not bChainAttack)
			{
				if (not IsAnimationLoop() and not IsAnimationEnd())
				{
					break;
				}

				SetAction(btl::ActionType_Idle);
			}

			Parameter->SetProgressCoolTime(true);

			if (not bChainAttack)
			{
				SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
			}

			break;
		}
		case 6:
		{
			SetAnimation(btl::AnimationType_WeaponOutIdle);

			ActionState = 2;

			break;
		}
		case 7:
		{
			btl::BladeChangeType BladeChangeType = btl::BladeChangeManager::GetBladeChangeType(ObjHandle);

			if (BladeChangeType == btl::BladeChangeType_Grail)
			{
				if (SetAnimation(btl::AnimationType_HomuraHikariChange) == btl::AnimationResult_Error)
				{
					SetAnimation(btl::AnimationType_BladeLeave);
				}
			}
			else
			{
				SetAnimation(btl::AnimationType_BladeLeave);

				AnimationSpeed = btl::BalanceAccess::GetBladeChangeAnimationSpeed();
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			ActionState = 8;

			break;
		}
		case 9:
		{
			if (not btl::BladeChangeManager::IsRegister(ObjHandle))
			{
				ActionState = 10;
			}

			break;
		}
		case 10:
		{
			btl::BladeChangeType BladeChangeType = btl::BladeChangeManager::GetBladeChangeType(ObjHandle);
			int32 VoiceParam = 0;

			if (BladeChangeType == btl::BladeChangeType_Grail)
			{
				if (SetAnimation(btl::AnimationType_HomuraHikariChange, true, 1) == btl::AnimationResult_Error)
				{
					SetAnimationDirect(btl::AnimationType_BladeAppear);
				}

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

				VoiceParam = GfDataObjAcc(ObjHandle).GetPersonality();
			}
			else
			{
				SetAnimationDirect(btl::AnimationType_BladeAppear);

				AnimationSpeed = btl::BalanceAccess::GetBladeChangeAnimationSpeed();
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

				if (BladeChangeType == btl::BladeChangeType_ForceHikari)
				{
					VoiceParam = -1;
				}
				else if (BladeChangeType == btl::BladeChangeType_AwakeningEndBattle)
				{
					if (btl::CharacterManager::IsExistBattleEnemy())
					{
						VoiceParam = -2;
					}
				}
				else if (not mm::OneOf(BladeChangeType, btl::BladeChangeType_AwakeningEndField, btl::BladeChangeType_AwakeningEndReset))
				{
					VoiceParam = GfDataObjAcc(ObjHandle).GetPersonality();
				}
			}

			if (VoiceParam)
			{
				NotifyTalkTrigger(btl::TalkTriggerType_BladeEnter, VoiceParam);
			}

			for (uint32 i = btl::BuffType_None + 1; i < btl::BuffType_COUNT; ++i)
			{
				btl::BuffType BuffType = (btl::BuffType)i;

				if (IsBuff(BuffType))
				{
					CreateBuffEffect(BuffType, true);
				}
			}

			if (bChainAttack)
			{
				AnimationSpeed = 2.0f;
			}

			ActionState = 11;

			break;
		}
		case 11:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				if (not bChainAttack or AlphaSetRate[btl::AlphaSetType_Main] <= 0.0f)
				{
					break;
				}
			}

			if (AlphaSetRate[btl::AlphaSetType_Main] <= 0.0f)
			{
				RegisterAlphaAnimation(btl::AlphaType_Main, 1.0f, ml::FrameToTime(3.0f), false);
			}

			Flags.Clear(btl::CharacterFlag_AwakeningTalk);

			SetAction(btl::ActionType_Idle);

			break;
		}
	}

	if (bChainAttack
		and mm::Math::IsWithin(ActionState, 3, 5)
		and Animation != btl::AnimationType_Cheer)
	{
		if (Animation == btl::AnimationType_WeaponInIdle)
		{
			SetAnimation(btl::AnimationType_Cheer, false, 0, 0, false);
		}
		else if (IsAnimationEnd())
		{
			if (SetAnimation(btl::AnimationType_Cheer, false, 0, 0, false) == btl::AnimationResult_Error)
			{
				SetAnimation(btl::AnimationType_WeaponInIdle);
			}
		}
	}
}

void btl::Character::ActionSpAttack()
{
	uint32 ArtsSlotIndex = btl::SpAttackManager::GetArtsSlotIndex(ObjHandle);
	btl::ArtsPaletteData& ArtsPalette = GetArtsPalette();
	btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(ArtsSlotIndex);
	const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();
	bool bTrinityBlade = btl::Utility::IsTrinityBlade(ObjHandle);
	bool bWeaponTransfer = false;

	switch (ActionState)
	{
		case 0:
		{
			AttackArtsPaletteIndex = NO_INDEX;
			AttackArtsSlotIndex = ArtsSlotIndex;
			AttackFlags.Clear(btl::AttackFlag_AutoAttack);
			AttackHandle.Value = ActionParamInt;

			bool bPermitArts = CheckPermitArts(AttackHandle);

			ApplyArtsNoWeapon(ArtsData);
			ApplyArtsIK(ArtsData);

			Flags.Set(btl::CharacterFlag_CheckFall);

			if (not btl::ChainAttackManager::IsProc(true))
			{
				SetUpperCollisionPriority(GfColiPrio_BladeArts);
			}

			if (ArtsData.IsSpAttackActMirror())
			{
				ActionStorage.SpAttack.Flags |= 0x1;

				if (ArtsData.IsSpAttackActMirrorSp())
				{
					ActionStorage.SpAttack.Flags |= 0x2;
				}
			}

			GfObjHandle ArtsTargetObjHandle = btl::SpAttackManager::GetTargetObjHandle(ObjHandle);

			if (not ArtsTargetObjHandle)
			{
				if (bPermitArts)
				{
					ArtsTargetObjHandle = btl::DataManager::GetPermitTargetObjHandle();
				}

				if (not ArtsTargetObjHandle)
				{
					if (IsForward())
					{
						ArtsTargetObjHandle = TargetObjHandle;
					}
					else
					{
						btl::Character* BuddyCharacter = GetBuddyCharacter();

						ArtsTargetObjHandle = BuddyCharacter->GetAttackTargetObjHandle();

						if (not ArtsTargetObjHandle)
						{
							ArtsTargetObjHandle = BuddyCharacter->GetTargetObjHandle();
						}
					}
				}
			}

			SetAttackTarget(ArtsTargetObjHandle);

			if (IsForward() and AttackPosition == btl::AttackPosition_Back and IsBackAttackArtsTarget(ArtsData.GetTargetType()))
			{
				btl::BattleGlobal::SetAchieveBackAttack(AttackHandle, true);
			}

			if (IsForward())
			{
				uint32 ButtonChallengeId = 0;
				btl::ButtonChallengeMode ButtonChallengeMode = btl::ButtonChallengeMode_None;

				if (IsControlCharacter())
				{
					if (IsBlade())
					{
						ButtonChallengeId = ArtsData.GetSpAttackButtonChallengeId(ObjId);
						ButtonChallengeMode = ArtsData.GetSpAttackButtonChallengeMode();
					}
					else if (btl::Character* BladeCharacter = GetBuddyCharacter())
					{
						const btl::ArtsData& ButtonChallengeArtsData = BladeCharacter->GetArtsSlotData(ArtsSlotIndex);

						if (ButtonChallengeArtsData.IsValid())
						{
							ButtonChallengeId = ButtonChallengeArtsData.GetSpAttackButtonChallengeId(ObjId);
							ButtonChallengeMode = ButtonChallengeArtsData.GetSpAttackButtonChallengeMode();
						}
					}
				}

				if (ArtsData.IsSpAttackActMirror())
				{
					ActionStorage.SpAttack.ButtonChallengeId = ButtonChallengeId;
					ActionStorage.SpAttack.ButtonChallengeMode = ButtonChallengeMode;
				}
				else if (ButtonChallengeId)
				{
					btl::ButtonChallengeParams Params;

					Params.Type = btl::ButtonChallengeType_Arts;
					Params.Id = ButtonChallengeId;
					Params.Mode = ButtonChallengeMode;
					Params.ArtsType = ArtsData.GetArtsType();
					Params.bWeaponJustDistance = AttackFlags.Test(btl::AttackFlag_WeaponJustDistance);
					Params.CharacterHandle = Handle;
					Params.TargetCharacterHandle = btl::CharacterManager::GetCharacterHandle(AttackTargetObjHandle);

					if (bPermitArts)
					{
						Params.Priority = 1;
					}

					ButtonChallengeHandle = btl::ButtonChallenge::Start(Params);
				}

				StartAngryArts(ArtsData);
				CheckAngryArts(AttackHandle);

				if (not IsPlayer())
				{
					CheckFutureView(AttackHandle, ArtsSlot, ArtsData);
				}

				TurnToAttackTarget();
			}
			else
			{
				if (ArtsData.IsSpAttackActMirror())
				{
					if (bTrinityBlade)
					{
						RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, 0.0f, false);
						RegisterAlphaAnimation(btl::AlphaType_Main, 1.0f, 0.0f, false);
					}
					else
					{
						RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, ml::FrameToTime(4.0f), false);
					}
				}
				else
				{
					TurnToAttackTarget();
				}
			}

			if (IsDriver())
			{
				if (ArtsData.IsSpAttackActMirror())
				{
					if (Animation != btl::AnimationType_WeaponOutIdle)
					{
						SetAnimation(btl::AnimationType_WeaponOutIdle);

						Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
						Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
					}

					ActionFlags.Set(btl::ActionFlag_WeaponTransfer, IsWeaponMount());
				}
				else
				{
					SetAnimation(btl::AnimationType_SpAttack, false, ArtsData.GetSpAttackDriverActIndex(), 0);

					Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
					Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

					ApplyArtsMove(ArtsData);
				}

				if (IsPlayer() and ObjId == GfDriverId_Rex)
				{
					if (btl::Character* BladeCharacter = GetBuddyCharacter())
					{
						if (BladeCharacter->GetObjId() == GfBladeId_Pneuma)
						{
							ActionStorage.SpAttack.Flags |= 0x8;
						}
					}
				}
			}
			else
			{
				if (not bTrinityBlade)
				{
					if (not btl::ChainAttackManager::IsFullBurst() and not CheckRandSatisfyEnhanceCondition(btl::EnhanceType_ArtsRecastKeep))
					{
						ArtsPalette.ResetArtsRecast(false);
						ArtsPalette.ResetSpAttackRecast();
					}

					ActionFlags.Set(btl::ActionFlag_Return, ArtsData.IsSpAttackReturn());
				}

				if (not ArtsData.IsSpAttackActMirror())
				{
					SetAnimation(btl::AnimationType_SpAttack, false, ArtsData.GetSpAttackBladeActIndex(), 0);

					Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
					Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

					DispBladeSkinLine(true, 1.5f);
				}

				if (not bTrinityBlade)
				{
					FluctuateTrust(btl::TrustFluctuateType_SpAttack);
					AchieveCondition(btl::AchievementType_SpAttack, ArtsSlot.GetArtsId());
				}

				ActionFlags.Clear(btl::ActionFlag_WeaponAnimationFade);
			}

			if (ArtsData.IsSpAttackActMirror())
			{
				if (IsForward())
				{
					ActionState = 2;
				}
				else
				{
					ActionState = 1;
				}
			}
			else
			{
				InitializeArtsEffect(ArtsSlot, ArtsData);

				if (IsDriver())
				{
					ActionState = 7;
				}
				else
				{
					ActionState = 11;
				}
			}

			break;
		}
		case 1:
		{
			if (AlphaSetRate[btl::AlphaSetType_Main] > 0.0f)
			{
				break;
			}

			SetWarpPositionBuddy();
			SetWarpDirectionBuddy();
			SetCharacterCollisionEnable(false);

			btl::SpAttackManager::NotifyProgress(ObjHandle, 0);

			ActionState = 2;

			break;
		}
		case 3:
		{
			uint32 ActIndex;

			if (not IsBlade())
			{
				ActIndex = ArtsData.GetSpAttackDriverActIndex();
			}
			else if (bTrinityBlade)
			{
				ActIndex = ArtsData.GetSpAttackTrinityBladeActIndex();
			}
			else
			{
				ActIndex = ArtsData.GetSpAttackBladeActIndex();
			}

			SetAnimation(btl::AnimationType_SpAttack, false, ActIndex, 0);

			if (IsBlade())
			{
				Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz, ArtsData.IsSpAttackActMirrorSp());
				Flags.Set(btl::CharacterFlag_AnimationLocomotionVert, ArtsData.IsSpAttackActMirrorSp());
			}
			else
			{
				Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);
			}

			if (not IsForward())
			{
				if (not bTrinityBlade)
				{
					RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, ml::FrameToTime(4.0f), false);
				}

				SetWarpPositionBuddy();
				SetWarpDirectionBuddy();
			}

			if (IsBlade())
			{
				PlayArtsSe(ArtsData);
				DispBladeSkinLine(true, 1.5f);
			}

			if (IsControlCharacter() and ActionStorage.SpAttack.ButtonChallengeId)
			{
				btl::ButtonChallengeParams Params;

				Params.Type = btl::ButtonChallengeType_Arts;
				Params.Id = ActionStorage.SpAttack.ButtonChallengeId;
				Params.Mode = ActionStorage.SpAttack.ButtonChallengeMode;
				Params.ArtsType = ArtsData.GetArtsType();
				Params.bWeaponJustDistance = AttackFlags.Test(btl::AttackFlag_WeaponJustDistance);
				Params.CharacterHandle = Handle;
				Params.TargetCharacterHandle = btl::CharacterManager::GetCharacterHandle(AttackTargetObjHandle);

				if (btl::BattleGlobal::IsPermitArtsAttack(AttackHandle))
				{
					Params.Priority = 1;
				}

				ButtonChallengeHandle = btl::ButtonChallenge::Start(Params);
			}

			InitializeArtsEffect(ArtsSlot, ArtsData);

			ActionState = 4;

			break;
		}
		case 4:
		{
			if (IsBlade()
				and (not ArtsData.IsSpAttackActMirrorSp() or (bTrinityBlade and AlphaSetRate[btl::AlphaSetType_Main] <= 0.0f)))
			{
				SetWarpPositionBuddy();
				SetWarpDirectionBuddy();
			}

			bWeaponTransfer = ArtsData.IsSpAttackWeaponTransfer();

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			uint32 ActIndex;

			if (not IsBlade())
			{
				ActIndex = ArtsData.GetSpAttackDriverActIndex();
			}
			else if (bTrinityBlade)
			{
				ActIndex = ArtsData.GetSpAttackTrinityBladeActIndex();
			}
			else
			{
				ActIndex = ArtsData.GetSpAttackBladeActIndex();
			}

			SetAnimation(btl::AnimationType_SpAttack, false, ActIndex, 1);

			if (IsBlade())
			{
				Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz, ArtsData.IsSpAttackActMirrorSp());
				Flags.Set(btl::CharacterFlag_AnimationLocomotionVert, ArtsData.IsSpAttackActMirrorSp());
			}
			else
			{
				Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

				ApplyArtsMove(ArtsData);
			}

			ActionState = 5;

			break;
		}
		case 5:
		{
			if (IsDriver())
			{
				CheckAttackTiming();

				if (Action != btl::ActionType_SpAttack)
				{
					return;
				}
			}

			bWeaponTransfer = ArtsData.IsSpAttackWeaponTransfer();

			if (not IsAnimationEnd())
			{
				if (IsBlade()
					and (not ArtsData.IsSpAttackActMirrorSp() or (bTrinityBlade and AlphaSetRate[btl::AlphaSetType_Main] <= 0.0f)))
				{
					SetWarpPositionBuddy();
					SetWarpDirectionBuddy();
				}

				break;
			}

			uint32 ActIndex;

			if (not IsBlade())
			{
				ActIndex = ArtsData.GetSpAttackDriverActIndex();
			}
			else if (bTrinityBlade)
			{
				ActIndex = ArtsData.GetSpAttackTrinityBladeActIndex();
			}
			else
			{
				ActIndex = ArtsData.GetSpAttackBladeActIndex();
			}

			SetAnimation(btl::AnimationType_SpAttack, false, ActIndex, 2);

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			if (IsBlade() and not bTrinityBlade)
			{
				ResetRequestPermit();
			}

			if (IsDriver())
			{
				btl::SpAttackManager::FinishUpdateAttackData(ObjHandle);

				if (ArtsData.IsSpAttackNoPraise() or not NotifyTalkTrigger(btl::TalkTriggerType_Praise))
				{
					btl::Utility::SomebodyPraise(Handle, true, false);
				}

				if (ArtsData.GetArtsType() == GfArtsType_HateReset)
				{
					ResetHate();
				}
			}

			ActionState = 6;

			break;
		}
		case 6:
		{
			if (IsBlade())
			{
				bWeaponTransfer = ArtsData.IsSpAttackWeaponTransfer();
			}

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			ResetCollisionPriority();
			FinalizeArtsEffect(true);

			if (IsBlade())
			{
				if (bTrinityBlade)
				{
					RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, ml::FrameToTime(4.0f), false);
				}
				else
				{
					if (ArtsData.IsSpAttackReturn())
					{
						SetAnimation(btl::AnimationType_WeaponOutIdle);
						RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, ml::FrameToTime(4.0f), false);

						ActionStorage.SpAttack.ElapsedFrame = 0.0f;
						ActionState = 15;

						break;
					}

					SetCharacterCollisionEnable(true);
				}

				DispBladeSkinLine(false, 1.0f);
			}

			ResetChangeActionStopSeData();

			if ((ActionStorage.SpAttack.Flags & 0x10) and not (ActionStorage.SpAttack.Flags & 0x20))
			{
				GfGameManager::SetPneumaWeaponExtraMesh(false, ml::FrameToTime(10.0f));
			}

			if (not bTrinityBlade and IsControlCharacterGroup())
			{
				btl::BattleGlobal::Tutorial(btl::TutorialType_ElementalComboTry);
			}

			SetAction(btl::ActionType_Idle);

			return;
		}
		case 7:
		{
			bool bAttackTiming = CheckAttackTiming(0, (btl::ATTACK_TIMING_MAX / 2) - 1);

			if (Action != btl::ActionType_SpAttack)
			{
				return;
			}

			if (bAttackTiming)
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponSpAttack, 1.0f, ml::FrameToTime(3.0f), false);
			}

			if (not IsAnimationEnd())
			{
				break;
			}

			TurnToAttackTarget();
			SetAnimation(btl::AnimationType_SpAttack, false, ArtsData.GetSpAttackDriverActIndex(), 1);

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			GfSmallComMount::Create(ObjHandle, GfObjMountType_Blade);

			btl::SpAttackManager::NotifyProgress(ObjHandle, 2);

			ActionState = 8;

			break;
		}
		case 9:
		{
			TurnToAttackTarget();
			SetAnimation(btl::AnimationType_SpAttack, false, ArtsData.GetSpAttackDriverActIndex(), 2);

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			btl::ButtonChallenge::ProgressSeparately();

			ApplyArtsMove(ArtsData);

			ActionState = 10;

			break;
		}
		case 10:
		{
			bool bAttackTiming = CheckAttackTiming(btl::ATTACK_TIMING_MAX / 2, btl::ATTACK_TIMING_MAX - 1);

			if (Action != btl::ActionType_SpAttack)
			{
				return;
			}

			if (bAttackTiming)
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponSpAttack, 1.0f, ml::FrameToTime(3.0f), false);
			}

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			TurnToAttackTarget();
			FinalizeArtsEffect(true);
			ResetCollisionPriority();
			ResetRequestPermit();

			if (ArtsData.IsSpAttackNoPraise() or not NotifyTalkTrigger(btl::TalkTriggerType_Praise))
			{
				btl::Utility::SomebodyPraise(Handle, true, false);
			}

			if (ArtsData.GetArtsType() == GfArtsType_HateReset)
			{
				ResetHate();
			}

			if ((ActionStorage.SpAttack.Flags & 0x10) and not (ActionStorage.SpAttack.Flags & 0x20))
			{
				GfGameManager::SetPneumaWeaponExtraMesh(false, ml::FrameToTime(10.0f));
			}

			if (not bTrinityBlade and IsControlCharacterGroup())
			{
				btl::BattleGlobal::Tutorial(btl::TutorialType_ElementalComboTry);
			}

			SetAction(btl::ActionType_Idle);

			return;
		}
		case 12:
		{
			TurnToAttackTarget();
			SetAnimation(btl::AnimationType_SpAttack, false, ArtsData.GetSpAttackBladeActIndex(), 1);

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			PlayArtsSe(ArtsData);

			btl::ButtonChallenge::ProgressSeparately();

			ApplyArtsMove(ArtsData);

			ActionState = 13;

			break;
		}
		case 13:
		{
			bool bAttackTiming = CheckAttackTiming();

			if (ObjId == GfBladeId_Hanabuster and not Flags.Test(btl::CharacterFlag_HanaBusterReboot))
			{
				if (btl::Utility::GetVolumeFadeAlphaRate(ObjHandle) <= 0.0f
					or AttackArtsTimingIndex >= GetAttackArtsData().GetTimingCount())
				{
					Flags.Set(btl::CharacterFlag_HanaBusterReboot);
					Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);

					RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, 0.0f, false);
				}
			}

			if (Action != btl::ActionType_SpAttack)
			{
				return;
			}

			if (bAttackTiming
				and ObjId != GfBladeId_Momo
				and not ActionFlags.Test(btl::ActionFlag_WeaponAnimationFade)
				and not ActionFlags.Test(btl::ActionFlag_NoWeapon))
			{
				RegisterAlphaAnimation(btl::AlphaType_WeaponSpAttack, 1.0f, ml::FrameToTime(3.0f), false);
			}

			if (not IsAnimationEnd())
			{
				break;
			}

			TurnToAttackTarget();
			SetAnimation(btl::AnimationType_SpAttack, false, ArtsData.GetSpAttackBladeActIndex(), 2);

			Flags.Set(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Set(btl::CharacterFlag_AnimationLocomotionVert);

			GfSmallComMount::Create(ObjHandle, GfObjMountType_Out);

			btl::SpAttackManager::NotifyProgress(ObjHandle, 3);

			FinalizeArtsEffect(false);

			if (ObjId == GfBladeId_Hanabuster and not Flags.Test(btl::CharacterFlag_HanaBusterReboot))
			{
				Flags.Set(btl::CharacterFlag_HanaBusterReboot);
				Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);

				RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, 0.0f, false);
			}

			ActionState = 14;

			break;
		}
		case 14:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			ResetCollisionPriority();
			DispBladeSkinLine(false, 1.0f);

			if (ArtsData.IsSpAttackReturn())
			{
				SetAnimation(btl::AnimationType_WeaponOutIdle);
				RegisterAlphaAnimation(btl::AlphaType_MainEx, 0.0f, ml::FrameToTime(4.0f), false);

				ActionStorage.SpAttack.ElapsedFrame = 0.0f;
				ActionState = 15;

				break;
			}

			ResetChangeActionStopSeData();

			if ((ActionStorage.SpAttack.Flags & 0x10) and not (ActionStorage.SpAttack.Flags & 0x20))
			{
				GfGameManager::SetPneumaWeaponExtraMesh(false, ml::FrameToTime(10.0f));
			}

			SetAction(btl::ActionType_Idle);

			return;
		}
		case 15:
		{
			ActionStorage.SpAttack.ElapsedFrame += GetDeltaTime(true, true);

			if (ActionStorage.SpAttack.ElapsedFrame <= 0.5f and AlphaSetRate[0] > 0.0f)
			{
				break;
			}

			SetAnimation(btl::AnimationType_WeaponOutIdle);
			SetWarpPosition(ActionStartPosition, true);
			SetWarpDirectionFaceBuddy();

			ActionFlags.Clear(btl::ActionFlag_Return);
			ActionState = 16;

			break;
		}
		case 16:
		{
			SetAnimationDirect(btl::AnimationType_BladeAppear);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, ml::FrameToTime(4.0f), false);

			ActionState = 17;

			break;
		}
		case 17:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			if ((ActionStorage.SpAttack.Flags & 0x10) and not (ActionStorage.SpAttack.Flags & 0x20))
			{
				GfGameManager::SetPneumaWeaponExtraMesh(false, ml::FrameToTime(10.0f));
			}

			SetAction(btl::ActionType_Idle);

			return;
		}
	}

	if (not (ActionStorage.SpAttack.Flags & 0x1) or IsDriver())
	{
		ApplyArtsGravity(ArtsData);
	}

	if (ActionStorage.SpAttack.Flags & 0x2)
	{
		if (not Flags.Test(btl::CharacterFlag_CollisionEnable) and ActionState >= 4 and AlphaSetRate[btl::AlphaSetType_Main] > 0.0f)
		{
			if (btl::Character* BuddyCharacter = GetBuddyCharacter())
			{
				mm::Vec3 CapsuleBottom = IsWarp() ? GetWarpPosition() : GetPosition();
				mm::Vec3 CapsuleTop = CapsuleBottom + mm::Vec3(0.0f, Parameter->GetCapsuleHeight(), 0.0f);
				float CapsuleRadius = Parameter->GetRadius();
				mm::Vec3 BuddyCapsuleBottom = BuddyCharacter->GetPosition();
				mm::Vec3 BuddyCapsuleTop = BuddyCapsuleBottom + mm::Vec3(0.0f, BuddyCharacter->Parameter->GetCapsuleHeight(), 0.0f);
				float BuddyCapsuleRadius = BuddyCharacter->Parameter->GetRadius();
				bool bCollide1 = mm::Math::TestCapsuleCapsule(CapsuleBottom, CapsuleTop, CapsuleRadius, BuddyCapsuleBottom, BuddyCapsuleTop, BuddyCapsuleRadius);
				bool bCollide2 = false;

				if (bTrinityBlade)
				{
					if (btl::Character* OtherCharacter = BuddyCharacter->GetBuddyCharacter())
					{
						mm::Vec3 OtherCapsuleBottom = OtherCharacter->GetPosition();
						mm::Vec3 OtherCapsuleTop = OtherCapsuleBottom + mm::Vec3(0.0f, OtherCharacter->Parameter->GetCapsuleHeight(), 0.0f);
						float OtherCapsuleRadius = OtherCharacter->Parameter->GetRadius();

						bCollide2 = mm::Math::TestCapsuleCapsule(CapsuleBottom, CapsuleTop, CapsuleRadius, OtherCapsuleBottom, OtherCapsuleTop, OtherCapsuleRadius);
					}
				}

				if (not bCollide1 and not bCollide2)
				{
					SetCharacterCollisionEnable(true);
				}
			}
		}

		if (not bTrinityBlade and bWeaponTransfer and Flags.Test(btl::CharacterFlag_WeaponMount))
		{
			float WeaponAlpha = GetAlphaSetRate(btl::AlphaSetType_Weapon);

			if (ActionFlags.Test(btl::ActionFlag_WeaponTransfer))
			{
				if (WeaponAlpha <= 0.0f)
				{
					GfSmallComMount::Create(ObjHandle, IsBlade() ? GfObjMountType_Out : GfObjMountType_Blade);

					ActionFlags.Clear(btl::ActionFlag_WeaponTransfer);
				}
			}
			else
			{
				if (WeaponAlpha > 0.0f)
				{
					ActionFlags.Set(btl::ActionFlag_WeaponTransfer);
				}
			}
		}
	}

	if (ActionStorage.SpAttack.Flags & 0x8)
	{
		if (ActionStorage.SpAttack.Flags & 0x10)
		{
			if (not (ActionStorage.SpAttack.Flags & 0x20))
			{
				uint32 OffAnimationIndex = btl::BalanceAccess::GetPneumaExtraWeaponOffAnimationIndex();
				uint32 OffAnimationFrame = btl::BalanceAccess::GetPneumaExtraWeaponOffAnimationFrame();

				if (AnimationParam2 > OffAnimationIndex
					or (AnimationParam2 == OffAnimationIndex and GetAnimationFrame() >= OffAnimationFrame))
				{
					GfGameManager::SetPneumaWeaponExtraMesh(false, ml::FrameToTime(10.0f));

					ActionStorage.SpAttack.Flags |= 0x20;
				}
			}
		}
		else
		{
			uint32 OnAnimationIndex = btl::BalanceAccess::GetPneumaExtraWeaponOnAnimationIndex();
			uint32 OnAnimationFrame = btl::BalanceAccess::GetPneumaExtraWeaponOnAnimationFrame();

			if (AnimationParam2 > OnAnimationIndex
				or (AnimationParam2 == OnAnimationIndex and GetAnimationFrame() >= OnAnimationFrame))
			{
				GfGameManager::SetPneumaWeaponExtraMesh(true, ml::FrameToTime(10.0f));

				ActionStorage.SpAttack.Flags |= 0x10;
			}
		}
	}
}

void btl::Character::ActionSupport()
{
	switch (ActionState)
	{
		case 0:
		{
			if (Flags.Test(btl::CharacterFlag_HanaBusterReboot))
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			if (ActionParamInt != ARTS_SUPPORT_SLOT_AWAKENING and not GetSupportSlot(ActionParamInt).GetArtsId())
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			SetAnimation(btl::AnimationType_BladeSupport);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			ActionStorage.Support.DurationFrame = mm::Math::Clamp(GetAnimationLengthFrame() - 2.0f, 0.0, 35.0f);
			ActionState = 1;

			break;
		}
		case 1:
		{
			if (GetAnimationFrame() < (ActionStorage.Support.DurationFrame - 5.0f))
			{
				break;
			}

			if (ActionParamInt == ARTS_SUPPORT_SLOT_AWAKENING)
			{
				NotifyTalkTrigger(btl::TalkTriggerType_Support, 11);
			}
			else
			{
				btl::BuffType BuffType = (btl::BuffType)GetSupportSlot(ActionParamInt).GetArtsId();

				if (BuffType != btl::BuffType_None)
				{
					int32 VoiceParam2 = BTL_Buff_VoiceNum(BuffType);
					int32 VoiceParam1 = BuffType - 1;

					if (BuffType == btl::BuffType_DrawAggro and ObjId == GfBladeId_Kasane)
					{
						VoiceParam1 = 10;
					}

					NotifyTalkTrigger(btl::TalkTriggerType_Support, VoiceParam1, VoiceParam2);
				}
			}

			ActionState = 2;

			break;
		}
		case 2:
		{
			if (GetAnimationFrame() < ActionStorage.Support.DurationFrame)
			{
				break;
			}

			btl::Character* BuddyCharacter = GetBuddyCharacter();

			if (ActionParamInt == ARTS_SUPPORT_SLOT_AWAKENING)
			{
				BuddyCharacter->HealHpRate(btl::BalanceAccess::GetAwakeningHealRate(), btl::DirectDamageType_AwakeningHeal, this);

				if (not btl::BattleGlobal::IsAlwaysAwakening())
				{
					Flags.Set(btl::CharacterFlag_AwakeningRescueOnce);
				}

				AchieveCondition(btl::AchievementType_BladeSupportArts);
			}
			else
			{
				btl::ArtsSlotData& SupportSlot = GetSupportSlot(ActionParamInt);
				btl::BuffType BuffType = (btl::BuffType)SupportSlot.GetArtsId();
				mm::Vec3 BuffPosition = BuddyCharacter->GetCenterPosition();
				float BuffEffect = 1.0f + (btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_SupportArtsEffectUp, GetGroupIndex()) / 100.0f);
				float BuffDuration = 1.0f;

				BuffDuration += SatisfyEnhanceCondition(btl::EnhanceType_SupportArtsDurationUp);
				BuffDuration += SatisfyEnhanceCondition(btl::EnhanceType_BuffDurationUp);

				BuddyCharacter->SetBuff(BuffType, Handle, &BuffPosition, BuffEffect, BuffDuration);

				SupportSlot.ResetRecast(false);

				BladeSupportBitmap.Clear(BuffType - 1);
				BladeSupportInterval[BuffType - 1] = ml::FrameToTime(BTL_Buff_Interval(BuffType));

				AchieveCondition(btl::AchievementType_BladeSupportArts);

				if (BuffType == btl::BuffType_AccuracyUp and IsControlCharacterGroup())
				{
					btl::BattleGlobal::Tutorial(btl::TutorialType_BladeSupportArts);
				}
			}

			ActionState = 3;

			break;
		}
		case 3:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::ActionBladeGuard()
{
	switch (ActionState)
	{
		case 0:
		{
			if (SetAnimation(btl::AnimationType_BladeGuard) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			mm::Vec3 BuddyPosition;
			mm::Vec3 BuddyDirection;

			btl::Utility::GetObjectPosition(GetBuddyObjHandle(), BuddyPosition);
			btl::Utility::CalcDirectionXZ(Position, BuddyPosition, BuddyDirection);

			TurnToDirection(BuddyDirection);

			ActionState = 1;

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::ActionRepelled()
{
	switch (ActionState)
	{
		case 0:
		{
			if (SetAnimation(btl::AnimationType_Repel) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			TurnToAttackTarget(true, false);
			NotifyTalkTrigger(btl::TalkTriggerType_Repelled);

			Flags.Set(btl::CharacterFlag_CheckFall);

			ActionState = 1;

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::ActionCommandBladeArts(btl::ActionCommand& InCommand)
{
	if (ActionState == 8 and mm::OneOf(InCommand.Type, btl::ActionCommandType_MoveDirRate, btl::ActionCommandType_MoveLock))
	{
		ActionCommandMove(InCommand);
	}
}

void btl::Character::ActionCommandEndBladeArts()
{
	if (ActionState == 8
		and mm::Vec3::IsNearlyZero(LinearVelocity)
		and not mm::OneOf(Animation, btl::AnimationType_WeaponInIdle, btl::AnimationType_Cheer))
	{
		SetAnimation(btl::AnimationType_WeaponInIdle);

		Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
		Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
	}
}

void btl::Character::ActionDown()
{
	btl::ReactionType ReactionType = (btl::ReactionType)BTL_ACTION_PARAM_REACT_TYPE(ActionParamInt);
	bool bRisingRotate = false;
	bool bRisingSlow = false;

	switch (ActionState)
	{
		case 0:
		{
			if (SetAnimation(btl::AnimationType_DownStart, false) == btl::AnimationResult_Error)
			{
				if (Action == btl::ActionType_Down)
				{
					SetAction(btl::ActionType_Idle);
				}

				return;
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			Flags.Clear(btl::CharacterFlag_Flying);

			if (DownStartHeight == FLT_MAX)
			{
				DownStartHeight = Position.Y;
			}

			if (ExternalForce.Y != 0.0f and ExternalForce.Y > -0.01f)
			{
				CalcDownAnimationStepFrame(-0.01f);
			}

			ActionState = 1;

			break;
		}
		case 1:
		{
			bRisingRotate = true;

			if (ExternalForce.Y <= 0.0f or Flags.Test(btl::CharacterFlag_Bounce) or Flags.Test(btl::CharacterFlag_Landing))
			{
				SetAnimation(btl::AnimationType_DownFall, false);

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

				CalcDownAnimationStepFrame();

				ActionStorage.Down.ElapsedTime = 0.0f;
				ActionState = 2;
			}

			bRisingSlow = ExternalForce.Y <= 2.7f;

			break;
		}
		case 2:
		{
			bRisingRotate = true;
			bRisingSlow = true;

			ActionStorage.Down.ElapsedTime += GetDeltaTime(true, true);

			if (ActionStorage.Down.ElapsedTime >= 15.0f)
			{
				SetAnimation(btl::AnimationType_Bounce, false);

				Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
				Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
				ActionStorage.Down.ElapsedTime = -1.0f;
				ActionState = 101;
			}
			else if (Flags.Test(btl::CharacterFlag_Bounce) or Flags.Test(btl::CharacterFlag_Landing) or FallElapsed >= 5.0f)
			{
				if (Action == btl::ActionType_Dead or ExternalForce.Y < 2.0f)
				{
					SetAnimation(btl::AnimationType_Bounce, false);
					DeleteSlow(btl::SlowType_Rising);

					Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
					Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
					AnimationSpeed = 1.0f;
					ExternalForce.Y = 0.0f;
					ActionStorage.Down.ElapsedTime = 0.0f;
					ActionState = 100;
				}
				else
				{
					Flags.Clear(btl::CharacterFlag_Bounce);

					ActionState = 0;
				}
			}
			else
			{
				CalcDownAnimationStepFrame();

				if (Flags.Test(btl::CharacterFlag_FlyEnable)
					and not IsDead()
					and ReactionType != btl::ReactionType_Smash
					and not mm::OneOf(GetFightComboType(), btl::FightComboType_Down, btl::FightComboType_Rising, btl::FightComboType_Smash)
					and Position.Y <= DownStartHeight)
				{
					Flags.Set(btl::CharacterFlag_Flying);

					SetAction(btl::ActionType_Idle);

					return;
				}
			}

			break;
		}
		case 100:
		{
			bool bSkipBounce = false;

			if (ExternalForce.Y >= 0.0f and (Flags.Test(btl::CharacterFlag_Bounce) or Flags.Test(btl::CharacterFlag_Landing)))
			{
				if (IsAnimationEnd())
				{
					if (ExternalForce.Y >= 2.0f)
					{
						SetAnimation(btl::AnimationType_Bounce, false);

						Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
						Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
					}
					else
					{
						bSkipBounce = true;
					}
				}
			}

			if (not bSkipBounce)
			{
				if (not Flags.Test(btl::CharacterFlag_Landing))
				{
					ActionStorage.Down.ElapsedTime = 0.0f;

					break;
				}

				ActionStorage.Down.ElapsedTime += GetDeltaTime(true, true);

				if (ActionStorage.Down.ElapsedTime < 3.0f)
				{
					break;
				}

				ActionStorage.Down.ElapsedTime = -1.0f;
			}

			SetAnimation(btl::AnimationType_Down, false);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			ActionStorage.Down.ElapsedTime = mm::Math::Min(ActionStorage.Down.ElapsedTime, 0.0f);
			ActionState = 101;

			break;
		}
		case 101:
		{
			if (ActionStorage.Down.ElapsedTime >= 0.0f and (not Flags.Test(btl::CharacterFlag_Landing) or IsDead()))
			{
				break;
			}

			if (ReactionType == btl::ReactionType_Down and GetFightComboType() == btl::FightComboType_Down)
			{
				break;
			}

			ActionState = 102;

			[[fallthrough]];
		}
		case 102:
		{
			if (ActionStorage.Down.ElapsedTime >= 0.0f)
			{
				ResetForce();
			}

			ActionReactionType = btl::ReactionType_None;

			SetAnimation(btl::AnimationType_Rise, false);

			AnimationSpeed = 1.0f;
			ActionState = 150;

			break;
		}
		case 150:
		{
			if (IsEnableCancelReaction())
			{
				if (not IsAnimationLoop() and not IsAnimationEnd())
				{
					if (Flags.Test(btl::CharacterFlag_FieldReaction) or SetAnimation(btl::AnimationType_WeaponOutIdle, false, 0, 0, false) != btl::AnimationResult_Ok)
					{
						break;
					}
				}
			}
			else
			{
				if (not IsAnimationEnd())
				{
					break;
				}
			}

			if (Flags.Test(btl::CharacterFlag_FieldReaction))
			{
				Flags.Set(btl::CharacterFlag_ReturnField);

				ActionState = 152;
			}
			else
			{
				ActionState = 151;
			}

			[[fallthrough]];
		}
		case 151:
		{
			Flags.Set(btl::CharacterFlag_Flying, Flags.Test(btl::CharacterFlag_FlyEnable));

			SetAction(btl::ActionType_Idle);

			return;
		}
		case 152:
		{
			break;
		}
	}

	if (ReactionType != btl::ReactionType_Rising or GetFightComboType() != btl::FightComboType_Rising)
	{
		bRisingRotate = false;
		bRisingSlow = false;
	}

	float DeltaFrame = GetDeltaFrame(false);

	if (bRisingSlow)
	{
		ActionStorage.Down.RisingSlowElapsedFrame += DeltaFrame;

		const btl::FightComboData& FightCombo = Parameter->GetFightCombo();
		float FightComboRemaining = FightCombo.Remaining;
		float Period;

		if (FightComboRemaining >= 10.0f)
		{
			Period = mm::Math::Min(ActionStorage.Down.RisingSlowElapsedFrame / 6.0f, 1.0f);
		}
		else
		{
			Period = FightComboRemaining * 0.1f;
		}

		float Alpha = mm::Math::Sin(Period * MM_HALF_PI);
		float SlowMin = 0.08f / mm::Math::Pow(FightCombo.Slow, 1.35f);
		float Slow = mm::Math::Lerp(1.0f, SlowMin, Alpha);

		RegisterSlow(btl::SlowType_Rising, mm::Math::Clamp(Slow, SlowMin, 1.0f), -1.0f);
	}
	else
	{
		DeleteSlow(btl::SlowType_Rising);
	}

	if (bRisingRotate and Parameter->IsBlowRotate())
	{
		if (not ActionFlags.Test(btl::ActionFlag_RisingRotate))
		{
			GfObjUtil::SetEnableBlowRotateIk(ObjHandle, true, 0.0f);

			ActionFlags.Set(btl::ActionFlag_RisingRotate);

			DeleteEffect(btl::EffectType_RisingRotate);

			EffectHandles[btl::EffectType_RisingRotate] = fw::EffectManager::Get().Create("cmn_000_024");

			UpdateRisingEffect();
		}

		float RotateSpeed = Parameter->GetBlowRotateSpeed();
		uint32 EaseDelayFrame = btl::BalanceAccess::GetRisingRotateEaseDelayFrame();
		uint32 EaseDurationFrame = btl::BalanceAccess::GetRisingRotateEaseDurationFrame();

		if (RisingRotateElapsed >= EaseDelayFrame)
		{
			DeleteEffect(btl::EffectType_RisingRotate, EaseDurationFrame);

			float TargetSpeed = btl::BalanceAccess::GetRisingRotateTargetSpeed();

			if (mm::Math::Abs(RotateSpeed) > TargetSpeed)
			{
				float EaseAngle = ((90.0f / EaseDurationFrame) * (RisingRotateElapsed - EaseDelayFrame)) + 90.0f;
				float Alpha;

				if (EaseAngle >= 180.0f)
				{
					Alpha = 0.0f;
				}
				else
				{
					Alpha = mm::Math::Sin(mm::Math::DegToRad(EaseAngle));
				}

				RotateSpeed = mm::Math::Lerp(TargetSpeed * mm::Math::Sign(RotateSpeed), RotateSpeed, Alpha);
			}
		}

		RisingRotateAngle = mm::Math::NormalizeRotation(RisingRotateAngle + (RotateSpeed * DeltaFrame));

		mm::Quat BoneRotation;

		GetObj()->GetModelComponent()->CalcBoneReferenceRotation(RotateBoneIndex, BoneRotation);

		mm::Vec3 RotateAxis = mm::Quat::Rotate(BoneRotation, Parameter->GetBlowRotateAxis());
		float RotateAngle = RisingRotateAngle + (RotateSpeed > 0.0f ? -MM_PI2 : MM_PI2);

		GfObjUtil::SetBlowRotate(ObjHandle, mm::Quat::AxisAngle(RotateAxis, RotateAngle));

		RisingRotateElapsed += DeltaFrame;
		Flags.Set(btl::CharacterFlag_PreciseDynamics);
	}
	else
	{
		FinishRisingRotate();
	}
}

void btl::Character::ActionKnockback()
{
	switch (ActionState)
	{
		case 0:
		{
			if (SetAnimation(btl::AnimationType_Knockback, false) == btl::AnimationResult_Error)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			ActionState = 1;

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				if (not IsEnableCancelReaction()
					or Flags.Test(btl::CharacterFlag_FieldReaction)
					or SetAnimation(btl::AnimationType_WeaponOutIdle, false, 0, 0, false) != btl::AnimationResult_Ok)
				{
					break;
				}
			}

			if (Flags.Test(btl::CharacterFlag_FieldReaction))
			{
				Flags.Set(btl::CharacterFlag_ReturnField);

				ActionState = 3;

				break;
			}
			else
			{
				ActionState = 2;
			}

			[[fallthrough]];
		}
		case 2:
		{
			SetAction(btl::ActionType_Idle);

			break;
		}
		case 3:
		{
			break;
		}
	}
}

void btl::Character::ActionBreak()
{
	bool bReturnIdle = false;

	switch (ActionState)
	{
		case 0:
		{
			btl::AnimationType BreakAnimation;

			if (BladeActionType != btl::BladeActionType_None
				or Flags.Test(btl::CharacterFlag_FieldReaction)
				or mm::OneOf(Animation, btl::AnimationType_WeaponInIdle, btl::AnimationType_Run, btl::AnimationType_DamageField))
			{
				BreakAnimation = btl::AnimationType_DamageField;
			}
			else
			{
				BreakAnimation = btl::AnimationType_Damage;
			}

			if (SetAnimation(BreakAnimation, false) == btl::AnimationResult_Error)
			{
				bReturnIdle = true;
			}
			else
			{
				ActionState = 1;
			}

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			bReturnIdle = true;

			break;
		}
		case 2:
		{
			break;
		}
	}

	if (bReturnIdle)
	{
		if (Flags.Test(btl::CharacterFlag_FieldReaction))
		{
			Flags.Set(btl::CharacterFlag_ReturnField);

			ActionState = 2;
		}
		else
		{
			SetAction(btl::ActionType_Idle);
		}
	}
}

void btl::Character::ActionDead()
{
	if (IsBlade() and ObjId == GfBladeId_Pneuma)
	{
		if (not btl::BattleGlobal::IsAlwaysAwakening())
		{
			if (not btl::BladeChangeManager::IsRegister(ObjHandle))
			{
				btl::BladeChangeManager::StartBladeChange(GetBuddyObjHandle(), ObjHandle, btl::BattleGlobal::GetHomuraHikariSlot(), btl::BladeChangeType_AwakeningEndReset, false);
			}

			return;
		}
	}

	BanOperateFlags.Clear();

	bool bDownAction = false;

	switch (ActionState)
	{
		case 0:
		{
			if (ActionStorage.Dead.Type == 0)
			{
				if (SetAnimation(btl::AnimationType_Dead) == btl::AnimationResult_Error)
				{
					SetAnimation(btl::AnimationType_WeaponOutIdle);

					ActionState = 100;
				}
				else
				{
					ActionState = 1;
				}
			}
			else if (mm::OneOf(ActionStorage.Dead.Type, 1, 2))
			{
				Flags.Clear(btl::CharacterFlag_Flying);

				SetBlow(-Direction, 0.09f, ActionStorage.Dead.Type == 1 ? 4.5f : 1.5f);

				bDownAction = true;
			}
			else if (ActionStorage.Dead.Type == 3)
			{
				Flags.Clear(btl::CharacterFlag_Flying);

				if (SetAnimation(btl::AnimationType_Down) == btl::AnimationResult_Error)
				{
					SetAnimation(btl::AnimationType_WeaponOutIdle);
				}

				ActionState = 100;
			}

			break;
		}
		case 1:
		{
			if (not IsAnimationEnd())
			{
				break;
			}

			ActionState = 100;

			break;
		}
		case 2:
		{
			bDownAction = true;

			break;
		}
		case 100:
		{
			CreateDeadEffect();

			ActionStorage.Dead.Type = 0;
			ActionState = 101;

			break;
		}
		case 101:
		{
			ForceDeleteEffect();

			if (btl::BattleGlobal::IsGameOver())
			{
				break;
			}

			if (IsDead(true))
			{
				Flags.Set(btl::CharacterFlag_ObjDestroyRequest);

				if (IsPlayer())
				{
					if (not btl::BattleGlobal::IsBattle()
						or btl::BattleChallengeManager::IsWaveInterval()
						or (btl::BattleChallengeManager::IsResult() and btl::BattleChallengeManager::IsWin()))
					{
						HealDirect(1, btl::DirectDamageType_BattleEndHeal, nullptr);
					}
				}
			}
			else
			{
				if (IsAnimationState(GetAnimationState(btl::AnimationType_WeaponOutIdle, 0, 0)))
				{
					SetAction(btl::ActionType_Idle);

					break;
				}

				ExternalForce.X = 0.0f;
				ExternalForce.Z = 0.0f;

				SetAnimation(btl::AnimationType_Rise);
				DeleteEffect(btl::EffectType_Dead, 0);

				ActionState = 102;
			}

			break;
		}
		case 102:
		{
			if (btl::BattleGlobal::IsSpPlayerZombieEnemy() and IsPlayer() and not IsFieldReaction())
			{
				if (IsBlade())
				{
					if (btl::GroupData* Group = GetGroup())
					{
						for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
						{
							btl::GroupBladeData& GroupBlade = Group->GetBlade(i);

							if (GroupBlade.GetBladeId() == ObjId)
							{
								GroupBlade.FinishCoolTime();

								break;
							}
						}
					}
				}

				if (IsForward())
				{
					for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
					{
						btl::ArtsSlotData& ArtsSlot = GetArtsSlot(i);

						if (ArtsSlot.IsValid())
						{
							ArtsSlot.AddRecast(1.0f, true);
						}
					}
				}
			}

			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				if (not IsEnableCancelReaction()
					or IsFieldReaction()
					or SetAnimation(btl::AnimationType_WeaponOutIdle, false, 0, 0, false) == btl::AnimationResult_Error)
				{
					break;
				}
			}

			if (IsFieldReaction())
			{
				Flags.Set(btl::CharacterFlag_ReturnField);

				ActionState = 104;

				break;
			}
			else
			{
				ActionState = 103;

				[[fallthrough]];
			}
		}
		case 103:
		{
			Flags.Set(btl::CharacterFlag_Flying, Flags.Test(btl::CharacterFlag_FlyEnable));

			SetAction(btl::ActionType_Idle);

			break;
		}
		case 105:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			TurnToObject(btl::BattleGlobal::GetPartyLeaderObjHandle());

			ActionState = 106;

			break;
		}
	}

	if (bDownAction)
	{
		uint32 DeadActionState = ActionState;

		ActionState = ActionStorage.Dead.DownActionState;

		ActionDown();

		ActionStorage.Dead.DownActionState = ActionState;
		ActionState = DeadActionState;

		if (mm::OneOf(ActionStorage.Dead.DownActionState, 0, 101))
		{
			ActionState = 100;
		}
		else
		{
			ActionStorage.Dead.Elapsed += GetDeltaTime(true, true);

			if (ActionStorage.Dead.Elapsed >= 1.5f)
			{
				Flags.Set(btl::CharacterFlag_ObjDestroyRequest);
			}

			ActionState = 2;
		}
	}
}

void btl::Character::ActionRescue()
{
	switch (ActionState)
	{
		case 0:
		{
			if (btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_SEGMENT_MAX)
			{
				SetAction(btl::ActionType_Idle);

				return;
			}

			GfObjHandle RescueObjHandle = GfGameParty::GetHandleDriver(ActionParamInt);

			if (btl::Character* RescueCharacter = btl::CharacterManager::GetCharacter(RescueObjHandle))
			{
				if (not RescueCharacter->IsDead())
				{
					SetAction(btl::ActionType_Idle);

					return;
				}

				mm::Vec3 RescueDirection = btl::Utility::NormalizedXZ(RescueCharacter->Position - Position);

				if (mm::Math::Abs(btl::Utility::CalcAngle(TurnDirection, RescueDirection, true)) > mm::Math::DegToRad(50.0f))
				{
					TurnToDirection(RescueDirection, false, false);
				}

				NotifyTalkTrigger(btl::TalkTriggerType_Rescue, RescueCharacter->GetObjId());
			}

			SetAnimation(btl::AnimationType_Rescue);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			ActionState = 1;

			break;
		}
		case 1:
		{
			if (GetAnimationFrame() < 20.0f)
			{
				break;
			}

			if (not btl::BattleGlobal::IsGameOver() and btl::DataManager::GetPartyGauge() >= btl::PARTY_GAUGE_SEGMENT_MAX)
			{
				if (GfObjHandle RescueObjHandle = GfGameParty::GetHandleDriver(ActionParamInt))
				{
					if (btl::Character* RescueCharacter = btl::CharacterManager::GetCharacter(RescueObjHandle))
					{
						if (RescueCharacter->IsEnableRescueTarget())
						{
							RescueCharacter->ReviveHeal(this);

							if (IsPlayer())
							{
								btl::DataManager::FluctuatePartyGauge(btl::PartyGaugeFluctuateType_Rescue, GetGroupIndex());
							}
						}
					}
				}

				AchieveCondition(btl::AchievementType_Help);
			}

			ActionState = 2;

			break;
		}
		case 2:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			return;
		}
	}
}

void btl::Character::ActionMindEye()
{
	switch (ActionState)
	{
		case 0:
		{
			if (Animation == btl::AnimationType_WeaponOutIdle)
			{
				SetAnimation(btl::AnimationType_WeaponInIdle);

				ActionState = 1;
			}
			else
			{
				SetAnimation(btl::AnimationType_WeaponOutIdle);
			}

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			break;
		}
		case 1:
		{
			if (GfComAsm* AsmComponent = GetAsmComponent())
			{
				if (AsmComponent->IsBlend())
				{
					break;
				}
			}

			SetAnimation(btl::AnimationType_Cheer, false, 0, 0, false);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			NotifyTalkTrigger(btl::TalkTriggerType_MindEyeStart);

			ActionState = 2;

			break;
		}
		case 2:
		{
			if (GetAnimationFrame() < 140.0f)
			{
				break;
			}

			AnimationSpeed = 3.0f;

			DeleteEffect(btl::EffectType_Angry, 0);
			DeleteEffect(btl::EffectType_MindEye, 0);
			CreateAngryEffect();
			CreateMindEyeEffect();
			UpdateAngryEffect();
			UpdateMindEyeEffect();

			Parameter->StartMindEye();

			btl::BattleGlobal::SetMindEyeFinished();

			ActionState = 3;

			break;
		}
		case 3:
		{
			if (GetAnimationFrame() < 285.0f)
			{
				break;
			}

			AnimationSpeed = 1.8f;
			ActionState = 4;

			break;
		}
		case 4:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAnimation(btl::AnimationType_WeaponInIdle);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			ActionState = 5;

			break;
		}
		case 5:
		{
			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::ActionOCG()
{
	switch (ActionState)
	{
		case 0:
		{
			SetAnimation(btl::AnimationType_WeaponChangeStart);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			ActionState = 1;

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			float DelayTime = 0.0f;
			uint32 GroupIndex = GetGroupIndex();

			if (GroupIndex != NO_INDEX)
			{
				if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleBlade(GroupIndex)))
				{
					if (BladeCharacter->GetObjId() == GfBladeId_Elma)
					{
						float OCGDuration = SatisfyEnhanceCondition(btl::EnhanceType_OCG);

						if (OCGDuration > 0.0f)
						{
							btl::BattleGlobal::StartOCG(OCGDuration, BladeCharacter->GetHandle());

							BladeCharacter->NotifyTalkTrigger(btl::TalkTriggerType_OCGStart);

							DelayTime = 1.0f;
						}
					}
				}
			}

			SetAnimation(btl::AnimationType_WeaponChangeOut);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			ActionStorage.OCG.DelayRemaining = DelayTime;
			ActionState = 2;

			break;
		}
		case 2:
		{
			ActionStorage.OCG.DelayRemaining -= GetDeltaTime(true, true);

			if (ActionStorage.OCG.DelayRemaining > 0.0f)
			{
				break;
			}

			ActionState = 3;

			[[fallthrough]];
		}
		case 3:
		{
			SetAnimation(btl::AnimationType_WeaponChangeIn);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);
			ActionState = 4;

			break;
		}
		case 4:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::ActionHanaBusterReboot()
{
	switch (ActionState)
	{
		case 0:
		{
			SetAnimationDirect(btl::AnimationType_BladeAppear);

			Flags.Clear(btl::CharacterFlag_AnimationLocomotionHorz);
			Flags.Clear(btl::CharacterFlag_AnimationLocomotionVert);

			RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, 0.5f, false);
			RegisterAlphaAnimation(btl::AlphaType_SubEx, 0.0f, 0.5f, false);

			Flags.Clear(btl::CharacterFlag_HanaBusterReboot);

			NotifyTalkTrigger(btl::TalkTriggerType_HanaBusterReboot);

			ActionState = 1;

			break;
		}
		case 1:
		{
			if (not IsAnimationLoop() and not IsAnimationEnd())
			{
				break;
			}

			SetAction(btl::ActionType_Idle);

			break;
		}
	}
}

void btl::Character::AsmCallback(const GfMsgObjNotifyAsmCallback& InMsg)
{
	bool bAnimation = false;

	switch (Animation)
	{
		case btl::AnimationType_DriverArts:
			bAnimation = Flags.Test(btl::CharacterFlag_ExWeaponAlphaProc);
			break;
		case btl::AnimationType_SpAttack:
		case btl::AnimationType_PassWeapon:
		case btl::AnimationType_BladeArts:
		case btl::AnimationType_WeaponChangeStart:
		case btl::AnimationType_WeaponChangeIn:
		case btl::AnimationType_BladeLeave:
		case btl::AnimationType_BladeAppear:
		case btl::AnimationType_HomuraHikariChange:
			bAnimation = true;
			break;
	}

	if (not bAnimation)
	{
		return;
	}

	GfObjFadeParams FadeParams;

	if (not GfObjUtil::ParseFadeParams(InMsg.Notify->Data.String, FadeParams))
	{
		return;
	}

	btl::AlphaType AlphaAnimationType = btl::AlphaType_COUNT;

	switch (Animation)
	{
		case btl::AnimationType_DriverArts:
		{
			if (Action == btl::ActionType_Arts)
			{
				AlphaAnimationType = btl::AlphaType_WeaponSpAttack;
			}

			break;
		}
		case btl::AnimationType_SpAttack:
		{
			if (Action == btl::ActionType_SpAttack)
			{
				if (mm::String::Equals(InMsg.Notify->Name, "displayState"))
				{
					AlphaAnimationType = btl::AlphaType_SubEx;
				}
				else if (btl::Utility::IsTrinityBlade(ObjHandle))
				{
					AlphaAnimationType = btl::AlphaType_MainEx;
				}
				else
				{
					AlphaAnimationType = btl::AlphaType_WeaponSpAttack;
				}
			}

			break;
		}
		case btl::AnimationType_PassWeapon:
		{
			if (mm::OneOf(Action, btl::ActionType_BladeArts, btl::ActionType_BladeChange))
			{
				AlphaAnimationType = btl::AlphaType_WeaponBladeArts;
			}

			break;
		}
		case btl::AnimationType_BladeArts:
		{
			if (Action == btl::ActionType_BladeArts)
			{
				if (mm::String::Equals(InMsg.Notify->Name, "displayState"))
				{
					AlphaAnimationType = btl::AlphaType_SubEx;
				}
				else
				{
					AlphaAnimationType = btl::AlphaType_WeaponBladeArts;
				}
			}

			break;
		}
		case btl::AnimationType_WeaponChangeStart:
		case btl::AnimationType_WeaponChangeIn:
		{
			if (Action == btl::ActionType_BladeChange)
			{
				AlphaAnimationType = btl::AlphaType_WeaponBladeChange;
			}

			break;
		}
		case btl::AnimationType_BladeLeave:
		{
			if (Action == btl::ActionType_BladeChange)
			{
				AlphaAnimationType = btl::AlphaType_Main;
			}

			break;
		}
		case btl::AnimationType_BladeAppear:
		{
			if (mm::OneOf(Action, btl::ActionType_BladeArts, btl::ActionType_BladeChange, btl::ActionType_SpAttack))
			{
				AlphaAnimationType = btl::AlphaType_Main;
			}

			break;
		}
		case btl::AnimationType_HomuraHikariChange:
		{
			if (Action == btl::ActionType_BladeChange)
			{
				AlphaAnimationType = btl::AlphaType_Main;
			}

			break;
		}
	}

	if (AlphaAnimationType == btl::AlphaType_COUNT)
	{
		return;
	}

	float Alpha = FadeParams.bOut ? 0.0f : 1.0f;
	float Duration = ml::FrameToTime(FadeParams.FrameCount);

	if (not FadeParams.bOut)
	{
		RegisterAlphaAnimation(AlphaAnimationType, 0.0f, 0.0f, false);
	}

	if (AlphaAnimationType == btl::AlphaType_SubEx)
	{
		Flags.Set(btl::CharacterFlag_ForceAlphaUpdateOnce);
	}

	RegisterAlphaAnimation(AlphaAnimationType, Alpha, Duration, false);

	if (mm::OneOf(AlphaAnimationType, btl::AlphaType_WeaponBladeArts, btl::AlphaType_WeaponSpAttack)
		and IsBlade()
		and not FadeParams.bOut)
	{
		ActionFlags.Set(btl::ActionFlag_WeaponAnimationFade);
	}

	if (AlphaAnimationType == btl::AlphaType_Main)
	{
		GfSmallComBladeChangeParticle::Create(ObjHandle, 0.5f);
	}
}

btl::CharacterParameter* btl::Character::GetParameter() const
{
	return Parameter;
}

btl::Character* btl::Character::GetBuddyCharacter() const
{
	return Parameter->GetBuddyCharacter();
}

btl::Character* btl::Character::GetBuddyCharacterNoDummy() const
{
	return Parameter->GetBuddyCharacterNoDummy();
}

btl::Character* btl::Character::GetTargetCharacter() const
{
	if (TargetObjHandle)
	{
		return btl::CharacterManager::GetCharacter(TargetObjHandle);
	}

	return nullptr;
}

btl::Character* btl::Character::GetForwardCharacter()
{
	if (IsForward())
	{
		return this;
	}
	else
	{
		return GetBuddyCharacter();
	}
}

btl::Character* btl::Character::GetForwardCharacterNoDummy()
{
	if (IsForward())
	{
		return this;
	}
	else
	{
		return GetBuddyCharacterNoDummy();
	}
}

btl::Character* btl::Character::GetBackwardCharacter()
{
	if (IsForward())
	{
		return GetBuddyCharacter();
	}
	else
	{
		return this;
	}
}

btl::Character* btl::Character::GetBackAttackerCharacter() const
{
	return btl::CharacterManager::GetCharacter(BackAttackerCharacterHandle);
}

btl::CharacterHandle btl::Character::GetHandle() const
{
	return Handle;
}

GfObjHandle btl::Character::GetObjHandle() const
{
	return ObjHandle;
}

GfObjHandle btl::Character::GetBuddyObjHandle() const
{
	return Parameter->GetBuddyObjHandle();
}

GfObjHandle btl::Character::GetBuddyObjHandleNoDummy() const
{
	return Parameter->GetBuddyObjHandleNoDummy();
}

GfObjHandle btl::Character::GetTargetObjHandle() const
{
	return TargetObjHandle;
}

GfObjHandle btl::Character::GetBuddyTargetObjHandle() const
{
	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		return BuddyCharacter->TargetObjHandle;
	}

	return GfObjHandle();
}

GfObjHandle btl::Character::GetAttackTargetObjHandle() const
{
	return AttackTargetObjHandle;
}

GfObjHandle btl::Character::GetRescueTargetObjHandle() const
{
	uint32 PartyIndex = NO_INDEX;

	if (IsMoveAction(btl::ActionType_Rescue))
	{
		PartyIndex = AIMoveData.ActionParam;
	}
	else if (Action == btl::ActionType_Rescue)
	{
		PartyIndex = ActionParamInt;
	}

	if (PartyIndex == NO_INDEX)
	{
		return GfObjHandle();
	}

	return GfGameParty::GetHandleDriver(PartyIndex);
}

int32 btl::Character::GetAIId() const
{
	return AIId;
}

GfObj* btl::Character::GetObj() const
{
	return GfObjUtil::GetObj(ObjHandle);
}

uint32 btl::Character::GetObjId() const
{
	return ObjId;
}

uint32 btl::Character::GetBuddyObjId() const
{
	if (btl::Character* BuddyCharacter = GetBuddyCharacter())
	{
		return BuddyCharacter->GetObjId();
	}

	return 0;
}

GfComAsm* btl::Character::GetAsmComponent() const
{
	return GetObj()->GetAsmComponent();
}

GfComEffectCaster* btl::Character::GetEffectCasterComponent() const
{
	return GetObj()->GetEffectCasterComponent();
}

const GfEnvSensor& btl::Character::GetEnvironmentSensor() const
{
	return GetObj()->GetEnvSensorComponent()->GetSensor();
}

uint32 btl::Character::GetGroupIndex() const
{
	return Parameter->GetGroupIndex();
}

btl::GroupData* btl::Character::GetGroup() const
{
	return Parameter->GetGroup();
}

btl::GroupBladeData* btl::Character::GetGroupBlade(uint32 InIndex) const
{
	if (btl::GroupData* Group = GetGroup())
	{
		return &Group->GetBlade(InIndex);
	}

	return nullptr;
}

uint32 btl::Character::GetLevel() const
{
	return Parameter->GetLevel();
}

GfDriverType btl::Character::GetDriverType() const
{
	if (IsPlayer())
	{
		return GfDriverType_Player;
	}

	if (IsBlade())
	{
		if (btl::Character* BuddyCharacter = GetBuddyCharacterNoDummy())
		{
			return BuddyCharacter->DriverType;
		}
	}

	return DriverType;
}

btl::BladeActionType btl::Character::GetBladeActionType() const
{
	return BladeActionType;
}

GfAttribute btl::Character::GetArtsAttribute(const btl::ArtsData& InArtsData, btl::AttackHandle InAttackHandle) const
{
	if (InAttackHandle)
	{
		if (GfAttribute Attribute = btl::BattleGlobal::GetAttackAttribute(InAttackHandle))
		{
			return Attribute;
		}
	}

	if (GfAttribute Attribute = InArtsData.GetAttribute())
	{
		return Attribute;
	}

	return Parameter->GetAttribute();
}

btl::ArtsPaletteData& btl::Character::GetArtsPalette(uint32 InBladeSlot)
{
	return Parameter->GetArtsPalette(InBladeSlot);
}

btl::ArtsSlotData& btl::Character::GetArtsSlot(uint32 InSlotIndex, bool bInNormalAttack, uint32 InBladeSlot)
{
	return GetArtsPalette(InBladeSlot).GetSlot(InSlotIndex, bInNormalAttack);
}

btl::ArtsSlotData& btl::Character::GetSupportSlot(uint32 InSlotIndex, uint32 InBladeSlot)
{
	return GetArtsPalette(InBladeSlot).GetSupportSlot(InSlotIndex);
}

const btl::ArtsData& btl::Character::GetArtsSlotData(uint32 InSlotIndex, bool bInNormalAttack, uint32 InBladeSlot)
{
	return GetArtsPalette(InBladeSlot).GetSlot(InSlotIndex, bInNormalAttack).GetArtsData();
}

uint32 btl::Character::GetArtsSlotIndex(uint32 InArtsId)
{
	for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
	{
		if (GetArtsSlot(i).GetArtsId() == InArtsId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

btl::ArtsSlotData& btl::Character::GetAttackArtsSlot()
{
	return GetArtsSlot(AttackArtsSlotIndex, AttackFlags.Test(btl::AttackFlag_AutoAttack), mm::IndexCast<uint32>(AttackArtsPaletteIndex));
}

const btl::ArtsData& btl::Character::GetAttackArtsData()
{
	return GetArtsSlotData(AttackArtsSlotIndex, AttackFlags.Test(btl::AttackFlag_AutoAttack), mm::IndexCast<uint32>(AttackArtsPaletteIndex));
}

GfAppendHandles* btl::Character::GetWeaponAppendHandles() const
{
	if (IsPlayer())
	{
		return GfGameParty::GetWeaponAppendHandles(GetGroupIndex());
	}
	else
	{
		return GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon);
	}
}

GfObjHandle btl::Character::GetWeaponObjHandle(uint8 InHand) const
{
	if (GfAppendHandles* AppendHandles = GetWeaponAppendHandles())
	{
		return AppendHandles->GetObjHandle(InHand);
	}

	return GfObjHandle();
}

uint32 btl::Character::GetWeaponType(bool bInAsm) const
{
	if (bInAsm)
	{
		return GfDataWeapon::GetAsmWeaponTypeId(WeaponTypeId);
	}
	else
	{
		return WeaponTypeId;
	}
}

float btl::Character::GetWeaponAttack(bool bInJustDistance, bool bInBaseAttack, uint32 InFutureViewSeed)
{
	float Damage = Parameter->GetWeaponDamage();

	if (bInJustDistance and not bInBaseAttack)
	{
		Damage *= btl::BalanceAccess::GetJustDistanceDamageRate();
	}

	if (IsPlayer())
	{
		if (btl::GroupData* Group = GetGroup())
		{
			if (uint32 TrustRank = Group->GetBlade().GetTrustRank())
			{
				Damage *= FLD_IdeaTable_WpnRatio(TrustRank) / 100.0f;
			}
		}
	}

	float EnhanceRate = 1.0f;

	if (WeaponTypeId)
	{
		EnhanceRate += GetEnhanceRate(btl::EnhanceType_WeaponAttackUp + WeaponTypeId);
		EnhanceRate += GetEnhanceRate(btl::EnhanceType_WeaponAttackUp);
	}

	Damage *= EnhanceRate;

	float StabilityRate = 0.0f;

	if (InFutureViewSeed)
	{
		mm::Rand Rand;

		Rand.Seed(btl::BattleGlobal::GetFutureViewRandomSeed(InFutureViewSeed, ObjId % 17));

		StabilityRate = Rand.Float(-1.0f, 1.0f);
	}
	else if (not bInBaseAttack)
	{
		StabilityRate = mm::ThreadRand::Float(-1.0f, 1.0f);
	}

	float Stability = Parameter->GetWeaponStability() / 100.0f;

	return Damage * (1.0f + (Stability * StabilityRate));
}

btl::SeType btl::Character::GetSeType(uint32 InPack, GfAttribute InAttribute)
{
	switch (InPack)
	{
		case SE_TYPE_COMMON_SYSTEM:
			return btl::SeType_CommonSystem;
		case SE_TYPE_COMMON_WEAPON:
			return btl::SeType_CommonWeapon;
		case SE_TYPE_WEAPON:
			return btl::Utility::GetWeaponSeType(WeaponTypeId);
		case SE_TYPE_ATTRIBUTE:
			return btl::Utility::GetAttributeSeType(InAttribute);
		case SE_TYPE_CHARACTER:
			return SeType;
	}

	return btl::SeType_CommonSystem;
}

uint32 btl::Character::GetTrustRank(uint32 InBladeSlot) const
{
	if (not IsPlayer())
	{
		return GfTrustRank_A;
	}

	if (btl::GroupData* Group = GetGroup())
	{
		return Group->GetBlade(InBladeSlot).GetTrustRank();
	}

	return GfTrustRank_F;
}

int32 btl::Character::GetStamp() const
{
	return Stamp;
}

uint32 btl::Character::GetKizunaStage(float* OutAlpha) const
{
	if (btl::Utility::IsTrinityBlade(ObjHandle))
	{
		return btl::KIZUNA_STAGE_MAX;
	}

	if (OutAlpha)
	{
		*OutAlpha = 0.0f;
	}

	btl::GroupData* Group = GetGroup();

	if (IsDummyGroup())
	{
		return btl::KIZUNA_STAGE_MAX / 2;
	}

	return Group->GetBlade().GetKizunaGauge().GetKizunaStage(OutAlpha);
}

uint32 btl::Character::GetKizunaId() const
{
	return btl::Utility::KizunaStageToId(GetKizunaStage());
}

bool btl::Character::IsKizunaMax() const
{
	return GetKizunaStage() == btl::KIZUNA_STAGE_MAX;
}

bool btl::Character::IsKizunaLink() const
{
	if (btl::GroupData* Group = GetGroup())
	{
		return Group->IsKizunaLink();
	}

	return false;
}

bool btl::Character::IsDummyGroup() const
{
	if (btl::GroupData* Group = GetGroup())
	{
		if (not Group->IsActive())
		{
			return true;
		}

		return Group->IsDummy();
	}

	return true;
}

float btl::Character::GetDeltaTime(bool bInScale, bool bInStop) const
{
	if (bInStop and IsStop())
	{
		return 0.0f;
	}

	if (bInScale)
	{
		return DeltaGameTime * TimeScale;
	}
	else
	{
		return DeltaGameTime;
	}
}

float btl::Character::GetDeltaFrame(bool bInScale) const
{
	return ml::TimeToFrame(GetDeltaTime(bInScale, true));
}

float btl::Character::GetDeltaRealFrame() const
{
	return ml::TimeToFrame(DeltaRealTime);
}

const char* btl::Character::GetAnimationState() const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		return AsmComponent->GetState();
	}

	return "";
}

const char* btl::Character::GetAnimationAppendix(const char* InName) const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		return AsmComponent->GetAppendix(InName);
	}

	return nullptr;
}

float btl::Character::GetAnimationTime() const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		return AsmComponent->GetLocalTime();
	}

	return 0.0f;
}

float btl::Character::GetAnimationFrame() const
{
	return ml::TimeToFrame(GetAnimationTime());
}

float btl::Character::GetAnimationLengthSec() const
{
	return ml::FrameToTime(GetAnimationLengthFrame());
}

float btl::Character::GetAnimationLengthFrame() const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		if (const char* State = AsmComponent->GetState())
		{
			float Duration;

			if (AsmComponent->GetDuration(State, Duration))
			{
				float FrameFloat = ml::TimeToFrame(Duration);
				int32 Frame = mm::Math::Trunc(FrameFloat);

				if (mm::Math::Frac(FrameFloat) >= 0.9f)
				{
					Frame++;
				}

				return Frame;
			}
		}
	}

	return 0.0f;
}

const mm::Vec3& btl::Character::GetPosition() const
{
	return Position;
}

const mm::Vec3& btl::Character::GetDirection() const
{
	return Direction;
}

const mm::Vec3& btl::Character::GetTurnDirection() const
{
	return TurnDirection;
}

const mm::Vec3& btl::Character::GetWarpPosition() const
{
	return PendingWarpPosition;
}

const mm::Quat& btl::Character::GetWarpRotation() const
{
	return PendingWarpRotation;
}

const mm::Vec3& btl::Character::GetLinearVelocity() const
{
	return LinearVelocity;
}

const mm::Vec3& btl::Character::GetExternalForce() const
{
	return ExternalForce;
}

mm::Vec3 btl::Character::GetLinearVelocityPerSec() const
{
	return LinearVelocity * mm::Math::RcpSafe(DeltaRealTime);
}

float btl::Character::GetAngularVelocity() const
{
	return AngularVelocity;
}

float btl::Character::GetAngularVelocityPerSec() const
{
	return AngularVelocity * mm::Math::RcpSafe(DeltaRealTime);
}

const mm::Quat& btl::Character::GetLocomotionRotation() const
{
	return LocomotionRotation;
}

const char* btl::Character::GetCenterBoneName() const
{
	return CenterBoneName;
}

const char* btl::Character::GetVoiceStr() const
{
	return VoiceStr;
}

mm::Vec3 btl::Character::GetCenterPosition() const
{
	return Position + mm::Vec3(0.0f, Parameter->GetCenterHeight(), 0.0f);
}

mm::Vec3 btl::Character::GetNodePosition(const char* InName) const
{
	mm::Vec3 NodePosition;

	if (not btl::Utility::GetNodePosition(ObjHandle, InName, NodePosition))
	{
		NodePosition = GetCenterPosition();
	}

	return NodePosition;
}

mm::Vec3 btl::Character::GetCenterNodePosition() const
{
	return GetNodePosition(CenterBoneName);
}

btl::FightComboType btl::Character::GetFightComboType() const
{
	return Parameter->GetFightCombo().Type;
}

float btl::Character::GetEffectScale() const
{
	return EffectScale * Parameter->GetScale();
}

float btl::Character::GetFlyHeight() const
{
	return FlyHeight;
}

bool btl::Character::IsActive() const
{
	return bActive;
}

bool btl::Character::IsBuff(btl::BuffType InBuffType) const
{
	return Parameter->IsBuff(InBuffType);
}

bool btl::Character::IsBuffInfinite(btl::BuffType InBuffType) const
{
	return Parameter->IsBuffInfinite(InBuffType);
}

bool btl::Character::SetBuff(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle, const mm::Vec3* InHitPosition, float InEffect, float InDuration)
{
	return Parameter->SetBuff(InBuffType, InSourceCharacterHandle, InHitPosition, InEffect, InDuration);
}

void btl::Character::ClearBuff(btl::BuffType InBuffType, bool bInExpired, bool bInNotify)
{
	Parameter->ClearBuff(InBuffType, bInExpired, bInNotify);
}

float btl::Character::GetBuffEffect(btl::BuffType InBuffType) const
{
	return Parameter->GetBuffEffect(InBuffType);
}

bool btl::Character::IsEnableGuard(btl::AttackPosition InAttackPosition) const
{
	if (not IsBattle())
	{
		return false;
	}

	if (IsDriver())
	{
		return IsEnableBladeGuard();
	}
	else
	{
		return Parameter->IsGuardAttackPosition(InAttackPosition);
	}
}

bool btl::Character::IsEnableBladeGuard() const
{
	if (not IsKizunaLink())
	{
		return false;
	}

	if (btl::BladeChangeManager::IsRegister(ObjHandle))
	{
		return false;
	}

	return true;
}

bool btl::Character::IsValidDeadEnhance(btl::EnhanceType InType) const
{
	switch (InType)
	{
		case btl::EnhanceType_ReviveHealUp:
		case btl::EnhanceType_ChainAttackRevive:
		case btl::EnhanceType_DeadPartyHeal:
		case btl::EnhanceType_DeadNoKizunaDown:
		case btl::EnhanceType_SelfItemDropRateUp:
		case btl::EnhanceType_DeadKeepHate:
		{
			return true;
		}
		default:
		{
			return false;
		}
	}
}

bool btl::Character::CheckEnhance(btl::EnhanceType InType, bool* bOutAttackUI, bool bInShowUI) const
{
	btl::EnhanceEffect EnhanceEffect;

	if (not Parameter->GetEnhanceEffect(EnhanceEffect, InType))
	{
		if (bOutAttackUI)
		{
			*bOutAttackUI = false;
		}

		return false;
	}

	if (bInShowUI)
	{
		DispEnhanceName(EnhanceEffect);
	}

	if (bOutAttackUI)
	{
		*bOutAttackUI = EnhanceEffect.bUI;
	}

	return true;
}

float btl::Character::GetEnhanceRate(btl::EnhanceType InType, bool* bOutAttackUI, bool bInShowUI) const
{
	btl::EnhanceEffect EnhanceEffect;

	if (not Parameter->GetEnhanceEffect(EnhanceEffect, InType))
	{
		if (bOutAttackUI)
		{
			*bOutAttackUI = false;
		}

		return 0.0f;
	}

	if (bInShowUI)
	{
		DispEnhanceName(EnhanceEffect);
	}

	if (bOutAttackUI)
	{
		*bOutAttackUI = EnhanceEffect.bUI;
	}

	return EnhanceEffect.Rate;
}

uint32 btl::Character::GetEnhanceValue(btl::EnhanceType InType, bool* bOutAttackUI, bool bInShowUI) const
{
	btl::EnhanceEffect EnhanceEffect;

	if (not Parameter->GetEnhanceEffect(EnhanceEffect, InType))
	{
		if (bOutAttackUI)
		{
			*bOutAttackUI = false;
		}

		return 0;
	}

	if (bInShowUI)
	{
		DispEnhanceName(EnhanceEffect);
	}

	if (bOutAttackUI)
	{
		*bOutAttackUI = EnhanceEffect.bUI;
	}

	return EnhanceEffect.Value;
}

bool btl::Character::GetEnhanceData(float& OutRate, uint32& OutValue, btl::EnhanceType InType, bool* bOutAttackUI, bool bInShowUI) const
{
	btl::EnhanceEffect EnhanceEffect;

	if (not Parameter->GetEnhanceEffect(EnhanceEffect, InType))
	{
		if (bOutAttackUI)
		{
			*bOutAttackUI = false;
		}

		return false;
	}

	if (bInShowUI)
	{
		DispEnhanceName(EnhanceEffect);
	}

	if (bOutAttackUI)
	{
		*bOutAttackUI = EnhanceEffect.bUI;
	}

	OutRate = EnhanceEffect.Rate;
	OutValue = EnhanceEffect.Value;

	return true;
}

bool btl::Character::SatisfyEnhanceCondition(btl::EnhanceEffect& OutEnhanceEffect, btl::EnhanceType InType, int32 InParamInt, float InParamFloat, btl::Character* InParamCharacter, bool bInShowUI)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (IsDead() and not IsValidDeadEnhance(InType))
	{
		return false;
	}

	if (not Parameter->GetEnhanceEffect(OutEnhanceEffect, InType))
	{
		return false;
	}

	switch (InType)
	{
		case btl::EnhanceType_EtherCounter:
		case btl::EnhanceType_CounterPhysical:
		case btl::EnhanceType_AwakeningDriver:
		{
			if (not InParamCharacter)
			{
				return false;
			}

			uint32 BaseStat;

			if (InType == btl::EnhanceType_CounterPhysical)
			{
				BaseStat = Parameter->GetStrength();
			}
			else
			{
				BaseStat = Parameter->GetEther();
			}

			btl::NotifyDirectDamageData DirectDamageData;

			DirectDamageData.Type = btl::DirectDamageType_Spike;
			DirectDamageData.Damage = mm::Math::Max(mm::Math::Trunc(BaseStat * OutEnhanceEffect.Rate), 1);
			DirectDamageData.SourceCharacter = this;
			DirectDamageData.bSpike = true;

			InParamCharacter->NotifyDirectDamage(DirectDamageData);

			break;
		}
		case btl::EnhanceType_AutoAttackDamageHeal:
		case btl::EnhanceType_ArtDamageHeal:
		case btl::EnhanceType_KillHeal:
		case btl::EnhanceType_CriticalDamageAbsorb:
		case btl::EnhanceType_DriverArtHeal:
		case btl::EnhanceType_AutoAttackCancelComboDriverArtHeal:
		{
			float Rate = OutEnhanceEffect.Rate;

			if (not IsPlayer() and InParamInt == Parameter->GetMaxHp())
			{
				Rate /= 100.0f;
			}

			HealByRate(InParamInt, mm::Math::FNext(Rate), btl::DirectDamageType_Hp, this);

			break;
		}
		case btl::EnhanceType_ReceiveHitHealChance:
		{
			if ((OutEnhanceEffect.Value / 100.0f) < mm::ThreadRand::Float())
			{
				return false;
			}

			HealByRate(InParamInt, mm::Math::FNext(OutEnhanceEffect.Rate), btl::DirectDamageType_Hp, this);

			break;
		}
		case btl::EnhanceType_CriticalPartyGaugeUp:
		case btl::EnhanceType_ArtsPartyGaugeUp:
		{
			AddPartyGauge(OutEnhanceEffect.Rate);

			break;
		}
		case btl::EnhanceType_ArtsResetRandomRecast:
		{
			if (OutEnhanceEffect.Rate < mm::ThreadRand::Float())
			{
				return false;
			}

			if (InParamCharacter)
			{
				mm::InlineVector<btl::ArtsSlotData*, btl::ARTS_SLOT_MAX> Slots;
				btl::ArtsPaletteData& ArtsPalette = InParamCharacter->GetArtsPalette();

				for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
				{
					if (i != btl::ARTS_SLOT_BLADE_SP_ATTACK)
					{
						btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

						if (ArtsSlot.IsValid())
						{
							Slots.Add(&ArtsSlot);
						}
					}
				}

				if (not Slots.IsEmpty())
				{
					Slots.Rand()->ResetRecast(false);
				}
			}

			break;
		}
		case btl::EnhanceType_PartyMissKizunaUp:
		case btl::EnhanceType_PartyHitAffinityUp:
		case btl::EnhanceType_BladeArtKizunaUp:
		{
			if (OutEnhanceEffect.Rate != 0.0f)
			{
				if (btl::GroupData* Group = GetGroup())
				{
					Group->GetBlade().GetKizunaGauge().AddGauge(OutEnhanceEffect.Rate, true);
				}
			}

			break;
		}
		case btl::EnhanceType_KizunaMaxBarrier:
		{
			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				mm::Vec3 BuffPosition = IterCharacter->GetCenterPosition();

				IterCharacter->SetBuff(btl::BuffType_AbsorbDamage, Handle, &BuffPosition, -mm::Math::FNext(OutEnhanceEffect.Rate), 1.0f);

				return false;
			});

			break;
		}
		case btl::EnhanceType_BladeChangePartyHeal:
		{
			HealFriendHpRate(mm::Math::FNext(OutEnhanceEffect.Rate), btl::DirectDamageType_Hp, this);

			break;
		}
		case btl::EnhanceType_HitSpawnPotion:
		case btl::EnhanceType_HitSpawnPotion2:
		{
			if (not InParamCharacter)
			{
				return false;
			}

			if (InType == btl::EnhanceType_HitSpawnPotion)
			{
				InParamCharacter->DropHealPotion(OutEnhanceEffect.Rate, 1, 1, 1, 1, 0);
			}
			else
			{
				btl::AttackHandle AttackHandle;

				AttackHandle.Value = InParamInt;

				if (btl::BattleGlobal::IsEndDropHealPotion2(AttackHandle))
				{
					return false;
				}

				btl::BattleGlobal::SetEndDropHealPotion2(AttackHandle);

				InParamCharacter->DropHealPotion(OutEnhanceEffect.Rate, 2, 2, 1, 1, 1);
			}

			break;
		}
		case btl::EnhanceType_EvadeDamageUp:
		{
			float PrevRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_EvadeDamageUp);
			float NewRate = mm::Math::Min(PrevRate + OutEnhanceEffect.Rate, OutEnhanceEffect.Value / 100.0f);

			Parameter->SetSpecialEnhanceRate(btl::SpecialEnhanceType_EvadeDamageUp, NewRate, 0);

			break;
		}
		case btl::EnhanceType_KizunaMaxPerfectAvoid:
		{
			SetPerfectAvoidTime(OutEnhanceEffect.Rate);

			break;
		}
		case btl::EnhanceType_BladeArtsBlockMove:
		{
			if (not InParamCharacter or mm::ThreadRand::Float() > OutEnhanceEffect.Rate)
			{
				return false;
			}

			InParamCharacter->SetReaction(btl::ReactionType_Break, 1, this, true, nullptr, nullptr, true);
			InParamCharacter->StopAI(OutEnhanceEffect.Value);

			break;
		}
		case btl::EnhanceType_UniteComboPartyHeal:
		{
			HealFriendHpRate(mm::Math::FNext(InParamInt * OutEnhanceEffect.Rate), btl::DirectDamageType_Hp, this);

			break;
		}
		case btl::EnhanceType_HitDropGold:
		{
			if (not InParamCharacter)
			{
				return false;
			}

			if (OutEnhanceEffect.Rate < mm::ThreadRand::Float())
			{
				return false;
			}

			InParamCharacter->DropItem(btl::DropItemType_Gold);

			break;
		}
		case btl::EnhanceType_DownEnemyDamageUpDurationUp:
		{
			if (not InParamCharacter)
			{
				return false;
			}

			InParamCharacter->Parameter->ExtendFightCombo(OutEnhanceEffect.Value);

			break;
		}
		case btl::EnhanceType_DriverArtDrainHP:
		{
			uint32 Hp = Parameter->GetHp();

			if (Hp <= 1)
			{
				return false;
			}

			btl::NotifyDirectDamageData DirectDamageData;

			DirectDamageData.Type = btl::DirectDamageType_Hp;
			DirectDamageData.Damage = mm::Math::Clamp(mm::Math::Trunc(Hp * mm::Math::FNext(OutEnhanceEffect.Rate)), 1, Hp - 1);
			DirectDamageData.bIgnoreArmor = true;

			NotifyDirectDamage(DirectDamageData);

			break;
		}
		case btl::EnhanceType_HitHateDown:
		{
			if (not InParamCharacter)
			{
				return false;
			}

			uint32 GroupIndex = GetGroupIndex();

			if (GroupIndex >= btl::PLAYER_GROUP_MAX)
			{
				return false;
			}

			float HateRate = 1.0f - (OutEnhanceEffect.Rate * InParamFloat);

			for (uint32 i = 0; i < btl::HateType_COUNT; ++i)
			{
				InParamCharacter->Parameter->MulHate(GroupIndex, (btl::HateType)i, HateRate);
			}

			break;
		}
		case btl::EnhanceType_CriticalArtsSpAttackRecharge:
		{
			btl::ArtsDataType ArtsDataType = (btl::ArtsDataType)mm::Math::Trunc(InParamFloat);

			if (mm::OneOf(ArtsDataType, btl::ArtsDataType_Driver, btl::ArtsDataType_Enemy))
			{
				AddSlotRecast(InParamInt, OutEnhanceEffect.Rate, true, false);
			}
			else
			{
				btl::Character* BladeCharacter = IsBlade() ? this : GetBuddyCharacter();

				if (BladeCharacter)
				{
					BladeCharacter->AddSlotRecast(ARTS_SLOT_ALL, OutEnhanceEffect.Rate, true, true);
				}
			}

			break;
		}
		case btl::EnhanceType_BladeArtsAccumDamageUp:
		{
			float PrevRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_ArtsDamageUp);
			float NewRate = mm::Math::Min(PrevRate + OutEnhanceEffect.Rate, OutEnhanceEffect.Value / 100.0f);

			Parameter->SetSpecialEnhanceRate(btl::SpecialEnhanceType_ArtsDamageUp, NewRate, 0);

			break;
		}
		case btl::EnhanceType_ChainAttackSelectPartyCriticalRateUp:
		{
			btl::ChainAttackManager::AddCriticalBonus(OutEnhanceEffect.Rate);

			break;
		}
		case btl::EnhanceType_HitHealParty:
		{
			HealFriendByRate(InParamInt, mm::Math::FNext(OutEnhanceEffect.Rate), btl::DirectDamageType_Hp, this);

			break;
		}
		case btl::EnhanceType_CriticalDamageUpHitHealParty:
		{
			if (InParamInt != 0)
			{
				HealFriendByRate(InParamInt, mm::Math::FNext(OutEnhanceEffect.Value / 100.0f), btl::DirectDamageType_Hp, this);
			}

			break;
		}
		case btl::EnhanceType_BladeChangeComboBufferTimeAdd:
		{
			btl::GroupData* Group = GetGroup();

			if (not Group)
			{
				return false;
			}

			GfDataObjAcc DriverDataAcc(Group->GetObjHandle());
			uint32 BladeSlot = DriverDataAcc.GetCurrentBladeSlot();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(Group->GetObjHandle());

			if (not DriverCharacter)
			{
				return false;
			}

			btl::Character* TargetCharacter = DriverCharacter->GetTargetCharacter();

			if (not TargetCharacter or TargetCharacter->IsDead())
			{
				return false;
			}

			const btl::GroupBladeData& GroupBlade = Group->GetBlade(BladeSlot);

			if (not GroupBlade.IsActive())
			{
				return false;
			}

			bool bApplied = false;

			if (GroupBlade.IsFightComboOpportunity())
			{
				btl::FightComboType FightComboType = TargetCharacter->GetFightComboType();

				if (FightComboType != btl::FightComboType_None)
				{
					TargetCharacter->Parameter->ExtendFightCombo(OutEnhanceEffect.Rate * BTL_FightCombo_BaseTime(FightComboType));

					bApplied = true;
				}
			}

			if (GroupBlade.IsElementalComboOpportunity())
			{
				if (uint32 ElementalComboId = TargetCharacter->Parameter->GetElementalComboId())
				{
					float TimeBonus = OutEnhanceEffect.Rate * 100.0f;
					int32 TimeBonusInt = mm::Math::Trunc(TimeBonus);

					if (mm::Math::Frac(TimeBonus) >= 0.99f)
					{
						TimeBonusInt++;
					}

					TargetCharacter->GetElementalCombo().ApplyBonus(ElementalComboId, 0, TimeBonusInt);

					bApplied = true;
				}
			}

			if (not bApplied)
			{
				return false;
			}

			break;
		}
		case btl::EnhanceType_BladeChangeReadyArtsCoolDown:
		{
			if (not IsPlayer())
			{
				return false;
			}

			btl::GroupData* Group = GetGroup();

			if (not Group)
			{
				return false;
			}

			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(Group->GetObjHandle());

			if (not DriverCharacter)
			{
				return false;
			}

			const btl::ArtsPaletteData& ArtsPalette = DriverCharacter->GetArtsPalette();
			uint32 ReadyArtsCount = 0;

			for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
			{
				const btl::ArtsSlotData& ArtsSlot = ArtsPalette.GetSlot(i);

				if (ArtsSlot.IsRecastReady())
				{
					ReadyArtsCount++;
				}
			}

			OutEnhanceEffect.Rate *= ReadyArtsCount;

			break;
		}
		case btl::EnhanceType_CancelComboDamageSelf:
		{
			uint32 MaxHp = Parameter->GetMaxHp();

			if (MaxHp == 0)
			{
				return false;
			}

			btl::NotifyDirectDamageData DirectDamageData;

			DirectDamageData.Type = btl::DirectDamageType_Hp;
			DirectDamageData.Damage = mm::Math::Clamp(mm::Math::Trunc(MaxHp * mm::Math::FNext(OutEnhanceEffect.Rate)), 1, MaxHp);
			DirectDamageData.bIgnoreArmor = true;

			NotifyDirectDamage(DirectDamageData);

			break;
		}
		case btl::EnhanceType_PartyGaugeDown:
		{
			btl::DataManager::AddPartyGauge(mm::Math::Min(-OutEnhanceEffect.Rate, 0.0f));
			btl::UIManager::DamagePartyGauge();

			break;
		}
		case btl::EnhanceType_AutoAttackArtsSpeedUp:
		case btl::EnhanceType_DamageDealtUpDamageTakenUp:
		case btl::EnhanceType_DamageUpDamageTakenDown:
		{
			if (InParamInt)
			{
				OutEnhanceEffect.Rate = OutEnhanceEffect.Value / 100.0f;
			}

			break;
		}
		case btl::EnhanceType_SpAttackAccumDamageUp:
		{
			float PrevRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_SpAttackDamageUp);
			float NewRate = mm::Math::Min(PrevRate + OutEnhanceEffect.Rate, OutEnhanceEffect.Value / 100.0f);

			if (NewRate > 0.0f and PrevRate <= 0.0f)
			{
				NewRate = MM_SMALL_FLOAT;
			}

			Parameter->SetSpecialEnhanceRate(btl::SpecialEnhanceType_SpAttackDamageUp, NewRate, 0);

			break;
		}
		case btl::EnhanceType_CriticalAccumDamageUp:
		{
			float PrevRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_CriticalDamageUp);
			float NewRate = mm::Math::Min(PrevRate + OutEnhanceEffect.Rate, OutEnhanceEffect.Value / 100.0f);

			Parameter->SetSpecialEnhanceRate(btl::SpecialEnhanceType_CriticalDamageUp, NewRate, 0);

			break;
		}
		case btl::EnhanceType_EvadeAreaDamage:
		{
			btl::NotifyDirectDamageData DirectDamageData;

			DirectDamageData.SourceCharacter = this;
			DirectDamageData.Type = btl::DirectDamageType_Hp;
			DirectDamageData.Damage = mm::Math::Max(mm::Math::Trunc(Parameter->GetEther() * OutEnhanceEffect.Rate), 1);

			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Foe,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
				[&](btl::Character* IterCharacter)
			{
				IterCharacter->NotifyDirectDamage(DirectDamageData);

				return false;
			});

			break;
		}
		case btl::EnhanceType_EvadeHealChance:
		{
			if ((OutEnhanceEffect.Value / 100.0f) < mm::ThreadRand::Float())
			{
				return false;
			}

			HealByRate(Parameter->GetMaxHp(), mm::Math::FNext(OutEnhanceEffect.Rate / 100.0f), btl::DirectDamageType_Hp, this);

			break;
		}
		case btl::EnhanceType_EvadeArtsRecastUp:
		{
			AddSlotRecast(ARTS_SLOT_ALL, OutEnhanceEffect.Rate, false, false);

			break;
		}
		case btl::EnhanceType_HealPotionDamageUp:
		{
			float PrevRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_HealPotionDamageUp);
			float NewRate = mm::Math::Min(PrevRate + OutEnhanceEffect.Rate, OutEnhanceEffect.Value / 100.0f);

			Parameter->SetSpecialEnhanceRate(btl::SpecialEnhanceType_HealPotionDamageUp, NewRate, 0);

			break;
		}
		case btl::EnhanceType_CancelComboDamageUp:
		{
			float PrevRate = Parameter->GetSpecialEnhanceRate(btl::SpecialEnhanceType_CancelComboDamageUp);
			float NewRate = mm::Math::Min(PrevRate + OutEnhanceEffect.Rate, OutEnhanceEffect.Value / 100.0f);

			Parameter->SetSpecialEnhanceRate(btl::SpecialEnhanceType_CancelComboDamageUp, NewRate, 0);

			break;
		}
	}

	if (bInShowUI)
	{
		DispEnhanceName(OutEnhanceEffect);
	}

	return true;
}

float btl::Character::SatisfyEnhanceCondition(btl::EnhanceType InType, int32 InParamInt, float InParamFloat, btl::Character* InParamCharacter, bool bInShowUI)
{
	btl::EnhanceEffect EnhanceEffect;

	if (not SatisfyEnhanceCondition(EnhanceEffect, InType, InParamInt, InParamFloat, InParamCharacter, bInShowUI))
	{
		return 0.0f;
	}

	return EnhanceEffect.Rate;
}

bool btl::Character::CheckRandSatisfyEnhanceCondition(btl::EnhanceEffect& OutEnhanceEffect, btl::EnhanceType InType, int32 InParamInt, float InParamFloat, btl::Character* InParamCharacter)
{
	if (not SatisfyEnhanceCondition(OutEnhanceEffect, InType, InParamInt, InParamFloat, InParamCharacter, false))
	{
		return false;
	}

	if (OutEnhanceEffect.Rate > 0.0f and OutEnhanceEffect.Rate >= mm::ThreadRand::Float())
	{
		DispEnhanceName(OutEnhanceEffect);

		return true;
	}

	return false;
}

bool btl::Character::CheckRandSatisfyEnhanceCondition(btl::EnhanceType InType, int32 InParamInt, float InParamFloat, btl::Character* InParamCharacter)
{
	btl::EnhanceEffect EnhanceEffect;

	if (not SatisfyEnhanceCondition(EnhanceEffect, InType, InParamInt, InParamFloat, InParamCharacter, false))
	{
		return false;
	}

	if (EnhanceEffect.Rate > 0.0f and EnhanceEffect.Rate >= mm::ThreadRand::Float())
	{
		DispEnhanceName(EnhanceEffect);

		return true;
	}

	return false;
}

bool btl::Character::CheckRandFriendSatisfyEnhanceCondition(btl::EnhanceType InType)
{
	float Rate = GetFriendEnhanceRate(InType);

	return Rate > 0.0f and Rate >= mm::ThreadRand::Float();
}

float btl::Character::GetFriendEnhanceRate(btl::EnhanceType InType, bool bInFirstOnly, bool bInInvert)
{
	btl::CharacterListMode Mode = bInInvert ? btl::CharacterListMode_Foe : btl::CharacterListMode_Friend;
	btl::CharacterListSkipFlags SkipFlags = btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward;

	if (IsPlayer() == bInInvert)
	{
		SkipFlags |= btl::CharacterListSkipFlag_NotBattle;
	}

	float Rate = 0.0f;

	btl::CharacterManager::ForEachCharacter(ObjHandle, Mode, SkipFlags, [&](btl::Character* IterCharacter)
	{
		if (InType == btl::EnhanceType_KizunaMaxPartyAccuracyAvoidUp)
		{
			if (not IterCharacter->IsKizunaMax())
			{
				return false;
			}
		}

		Rate += IterCharacter->SatisfyEnhanceCondition(InType);

		if (bInFirstOnly and Rate > 0.0f)
		{
			return true;
		}

		return false;
	});

	return Rate;
}

float btl::Character::GetFoeEnhanceRate(btl::EnhanceType InType, bool bInFirstOnly)
{
	return GetFriendEnhanceRate(InType, bInFirstOnly, true);
}

void btl::Character::DispEnhanceName(const btl::EnhanceEffect& InEffect) const
{
	DispEnhanceNameDirect(InEffect.NameId, InEffect.bBuff);
}

void btl::Character::DispEnhanceNameDirect(uint32 InTextId, bool bInBuff) const
{
	if (not InTextId)
	{
		return;
	}

	GfMenuObjBuffOpenParams OpenParams;

	OpenParams.Type = bInBuff ? GfMenuObjBuffType_Buff : GfMenuObjBuffType_Debuff;
	OpenParams.TextSheet = btl_buff_ms;
	OpenParams.TextId = InTextId;
	OpenParams.Position = GetCenterPosition();

	GfMenuObjBuff::Open(OpenParams);
}

void btl::Character::AchieveCondition(btl::AchievementType InType, uint32 InParam) const
{
	if (not IsPlayer())
	{
		return;
	}

	GfObjHandle AchieveObjHandle;

	if (InType == btl::AchievementType_BladeChange)
	{
		if (IsBlade())
		{
			AchieveObjHandle = ObjHandle;
		}
		else
		{
			AchieveObjHandle = GetBuddyObjHandleNoDummy();
		}
	}
	else
	{
		if (IsBlade())
		{
			AchieveObjHandle = GetBuddyObjHandleNoDummy();
		}
		else
		{
			AchieveObjHandle = ObjHandle;
		}
	}

	if (AchieveObjHandle)
	{
		btl::Utility::AchieveCondition(InType, AchieveObjHandle, InParam);
	}
}

btl::CharacterIKState btl::Character::GetIKData(float& OutPitch, float& OutYaw)
{
	if (IKState != btl::CharacterIKState_Off)
	{
		OutPitch = IKSpinePitch;
		OutYaw = IKSpineYaw;
	}
	else
	{
		OutPitch = 0.0f;
		OutYaw = 0.0f;
	}

	return IKState;
}

btl::AttackHandle btl::Character::GetAttackHandle() const
{
	return AttackHandle;
}

uint32 btl::Character::GetAttackArtsSlotIndex() const
{
	return mm::IndexCast<uint32>(AttackArtsSlotIndex);
}

uint32 btl::Character::GetChainAttackSlotSelect() const
{
	return mm::IndexCast<uint32>(ChainAttackSlotSelect);
}

btl::ElementalComboManager& btl::Character::GetElementalCombo()
{
	return ElementalComboManager;
}

bool btl::Character::IsInvalidDead(bool bInNoBattleCheck) const
{
	if (not bInNoBattleCheck and not btl::BattleGlobal::IsEnableBattle())
	{
		return true;
	}

	if (ObjHandle == btl::BattleGlobal::GetElementalComboImmortalObjHandle())
	{
		return true;
	}

	if (IsPlayer())
	{
		if (btl::ChainAttackManager::IsProc(true))
		{
			return true;
		}

		if (btl::BladeArtsManager::IsRegister(ObjHandle)
			and GetGroupIndex() == btl::DataManager::GetPermitGroupIndex()
			and btl::DataManager::GetPermitElementalComboStage() == btl::ELEM_COMBO_STAGE_MAX)
		{
			return true;
		}
	}

	return false;
}

bool btl::Character::IsDead(bool bInIgnoreHpLimit, bool bInIgnoreChainAttack) const
{
	if (not bInIgnoreChainAttack)
	{
		if (btl::ChainAttackManager::IsProc(true)
			and not btl::ChainAttackManager::IsResult()
			and ObjHandle == btl::ChainAttackManager::GetTargetObjHandle())
		{
			return false;
		}
	}

	if (IsBattle())
	{
		if (not IsPlayer() and AttackFlags.Test(btl::AttackFlag_DeadProc))
		{
			return true;
		}

		if (Flags.Test(btl::CharacterFlag_SelfDestruct)
			or Flags.Test(btl::CharacterFlag_Escape)
			or Flags.Test(btl::CharacterFlag_FallOutDead)
			or Flags.Test(btl::CharacterFlag_FloatLandDead))
		{
			return true;
		}

		if (bNoDead)
		{
			return false;
		}

		if (btl::SpAttackManager::IsTarget(ObjHandle))
		{
			return false;
		}
	}

	if (IsBlade())
	{
		if (not Parameter->IsDummyBuddy() and not btl::BladeChangeManager::IsRegister(ObjHandle))
		{
			btl::Character* BuddyCharacter = GetBuddyCharacter();

			if (not BuddyCharacter)
			{
				return true;
			}

			if (BuddyCharacter->IsDead())
			{
				return true;
			}
		}
	}
	else
	{
		const btl::Character* HpCheckCharacter = nullptr;

		if (Parameter->IsInvalidTarget())
		{
			btl::CharacterManager::ForEachCharacter(
				ObjHandle,
				btl::CharacterListMode_Friend,
				btl::CharacterListSkipFlag_Blade | btl::CharacterListSkipFlag_Self,
				[&](btl::Character* IterCharacter)
			{
				if (IterCharacter->Flags.Test(btl::CharacterFlag_KizunaLinkEffect))
				{
					HpCheckCharacter = IterCharacter;

					return true;
				}

				return false;
			});
		}
		else
		{
			HpCheckCharacter = this;
		}

		if (not HpCheckCharacter)
		{
			return true;
		}

		uint32 DeadHp = 0;

		if (not bInIgnoreHpLimit)
		{
			DeadHp = Parameter->GetLimitHp();
		}

		if (Parameter->GetHp() <= DeadHp)
		{
			return true;
		}
	}

	return false;
}

bool btl::Character::IsFallHitDead() const
{
	return Flags.Test(btl::CharacterFlag_FallHitDead);
}

bool btl::Character::IsSlide(bool bInBladeChangeNoSlide)
{
	if (mm::OneOf(Action, btl::ActionType_Down, btl::ActionType_Knockback, btl::ActionType_Break, btl::ActionType_Dead))
	{
		return true;
	}

	if (btl::BladeChangeManager::IsRegister(ObjHandle))
	{
		if (bInBladeChangeNoSlide or IsBlade() or Action == btl::ActionType_BladeChange)
		{
			return false;
		}
	}

	if (btl::BladeArtsManager::IsRegister(ObjHandle))
	{
		if (IsBlade() or Animation != btl::AnimationType_Run)
		{
			return false;
		}
	}

	if (btl::SpAttackManager::IsRegister(ObjHandle))
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	return btl::Utility::IsValidLandHeight(Position, GetLandHeight());
}

bool btl::Character::IsWeaponJustDistance() const
{
	return AttackFlags.Test(btl::AttackFlag_WeaponJustDistance);
}

bool btl::Character::IsAwakening() const
{
	if (btl::BattleGlobal::IsAwakening())
	{
		if (IsPlayer())
		{
			if (IsDriver())
			{
				return ObjId == GfDriverId_Rex;
			}
			else
			{
				return ObjId == GfBladeId_Pneuma;
			}
		}
	}

	return false;
}

bool btl::Character::IsAwakeningParty() const
{
	if (btl::BattleGlobal::IsAwakening())
	{
		return IsPlayer();
	}

	return false;
}

bool btl::Character::IsAlwaysHikari() const
{
	if (not IsPlayer())
	{
		return false;
	}

	if (not btl::BattleGlobal::IsAlwaysHikari())
	{
		return false;
	}

	if (IsDriver())
	{
		if (ObjId == GfDriverId_Rex and GetBuddyObjId() == GfBladeId_Hikari)
		{
			return true;
		}
	}
	else
	{
		if (ObjId == GfBladeId_Hikari)
		{
			return true;
		}
	}

	return false;
}

bool btl::Character::IsOnSlide() const
{
	if (not IsPlayer())
	{
		return false;
	}

	return GetObj()->GetPropertyPcComponent()->IsOnSlide();
}

bool btl::Character::IsAnimationState(const char* InName) const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		return mm::String::Equals(AsmComponent->GetState() + 2, InName + 2);
	}

	return false;
}

bool btl::Character::IsAnimationEnd() const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		return AsmComponent->IsEnd();
	}

	return true;
}

bool btl::Character::IsAnimationLoop() const
{
	return Flags.Test(btl::CharacterFlag_AnimationLoop);
}

bool btl::Character::IsAnimationLoopEnd() const
{
	return Flags.Test(btl::CharacterFlag_AnimationLoopEnd);
}

bool btl::Character::IsAnimationLoopCountEnd(const btl::ArtsData& InArtsData) const
{
	if (not IsAnimationLoopEnd())
	{
		return false;
	}

	if (not btl::BattleGlobal::IsBattle())
	{
		return true;
	}

	uint32 LoopCount = InArtsData.GetLoopCount();

	if (LoopCount == 0)
	{
		LoopCount = 1;
	}

	return AnimationLoopIndex >= LoopCount;
}

bool btl::Character::IsControlCharacter()
{
	if (not Flags.Test(btl::CharacterFlag_ControlCharacterCached))
	{
		Flags.Set(btl::CharacterFlag_ControlCharacter, IsPlayer() and ObjHandle == btl::BattleGlobal::GetControlCharacterObjHandle());
		Flags.Set(btl::CharacterFlag_ControlCharacterCached);
	}

	return Flags.Test(btl::CharacterFlag_ControlCharacter);
}

bool btl::Character::IsControlCharacterGroup()
{
	if (not Flags.Test(btl::CharacterFlag_ControlGroupCached))
	{
		bool bControlGroup = false;

		if (IsPlayer())
		{
			if (IsControlCharacter())
			{
				bControlGroup = true;
			}
			else
			{
				uint32 GroupIndex = GetGroupIndex();

				if (GroupIndex != NO_INDEX)
				{
					if (btl::Character* ControlCharacter = btl::CharacterManager::GetCharacter(btl::BattleGlobal::GetControlCharacterObjHandle()))
					{
						bControlGroup = GroupIndex == ControlCharacter->GetGroupIndex();
					}
				}
			}
		}

		Flags.Set(btl::CharacterFlag_ControlGroup, bControlGroup);
	}

	return Flags.Test(btl::CharacterFlag_ControlGroup);
}

bool btl::Character::IsLocomotionRotation() const
{
	return Flags.Test(btl::CharacterFlag_AnimationLocomotionRotation);
}

bool btl::Character::IsForward() const
{
	return Parameter->IsForward();
}

bool btl::Character::IsBackward() const
{
	return Parameter->IsBlade();
}

bool btl::Character::IsDriver() const
{
	return Parameter->IsDriver();
}

bool btl::Character::IsBlade() const
{
	return Parameter->IsBlade();
}

bool btl::Character::IsBoss() const
{
	return Parameter->IsBoss();
}

bool btl::Character::IsNamed() const
{
	return Parameter->IsNamed();
}

bool btl::Character::IsBossOrNamed() const
{
	return Parameter->IsBossOrNamed();
}

bool btl::Character::IsPlayer() const
{
	return Flags.Test(btl::CharacterFlag_Player);
}

bool btl::Character::IsBattle() const
{
	return Flags.Test(btl::CharacterFlag_Battle);
}

bool btl::Character::IsAutoHeal() const
{
	return IsPlayer() and not IsBattle();
}

bool btl::Character::IsScout() const
{
	return AIMoveData.Mode == btl::AIMoveMode_Goal and AIMoveData.Flags.Test(btl::AIMoveFlag_Scout);
}

bool btl::Character::IsAngry() const
{
	return Parameter->IsAngry();
}

bool btl::Character::IsTurn() const
{
	return TurnState >= 0;
}

bool btl::Character::IsSendPower() const
{
	return SendPowerState != NO_INDEX;
}

bool btl::Character::IsFullBurst() const
{
	return FullBurstState != NO_INDEX;
}

bool btl::Character::IsMove() const
{
	return Action == btl::ActionType_Move or AIMoveData.Mode == btl::AIMoveMode_Goal;
}

bool btl::Character::IsMoveFree() const
{
	return MoveAmountXZ >= mm::Math::Trunc(0.6f * UINT8_MAX);
}

bool btl::Character::IsFlyEnable() const
{
	return Flags.Test(btl::CharacterFlag_FlyEnable);
}

bool btl::Character::IsFlying() const
{
	return Flags.Test(btl::CharacterFlag_Flying);
}

bool btl::Character::IsFloating() const
{
	return Flags.Test(btl::CharacterFlag_Floating);
}

bool btl::Character::IsFieldReaction() const
{
	return Flags.Test(btl::CharacterFlag_FieldReaction);
}

bool btl::Character::IsTargetChange() const
{
	return Flags.Test(btl::CharacterFlag_TargetChange);
}

bool btl::Character::IsAction(btl::ActionType InActionType, bool bInCheckMove) const
{
	if (Action == InActionType)
	{
		return true;
	}

	if (bInCheckMove and IsMoveAction(InActionType))
	{
		return true;
	}

	return false;
}

bool btl::Character::IsMoveAction(btl::ActionType InActionType) const
{
	return Action == btl::ActionType_Move and AIMoveData.Mode == btl::AIMoveMode_Goal and AIMoveData.ActionType == InActionType;
}

bool btl::Character::IsAttackAction(btl::ActionType InActionType, bool bInForceBlade) const
{
	switch (InActionType)
	{
		case btl::ActionType_Attack:
		case btl::ActionType_Arts:
		case btl::ActionType_SpAttack:
			return true;
		case btl::ActionType_BladeArts:
			return bInForceBlade or IsBlade();
	}

	return false;
}

bool btl::Character::IsModifyMoveLanding() const
{
	return Flags.Test(btl::CharacterFlag_ModifyMoveLanding);
}

bool btl::Character::IsRescue() const
{
	return IsAction(btl::ActionType_Rescue, true);
}

bool btl::Character::IsEnableRescueTarget() const
{
	return not IsBattle() or Flags.Test(btl::CharacterFlag_EnableRescueTarget);
}

bool btl::Character::IsEnableGravity() const
{
	return Flags.Test(btl::CharacterFlag_EnableGravity);
}

bool btl::Character::IsElementalAwake() const
{
	return Parameter->IsElementalAwake();
}

bool btl::Character::IsLanding() const
{
	return Flags.Test(btl::CharacterFlag_Landing);
}

bool btl::Character::IsExitBattle() const
{
	return Flags.Test(btl::CharacterFlag_ExitBattle);
}

bool btl::Character::IsExitBattleForce() const
{
	return Flags.Test(btl::CharacterFlag_ExitBattleForce);
}

bool btl::Character::IsReturnField() const
{
	return Flags.Test(btl::CharacterFlag_ReturnField);
}

bool btl::Character::IsBanOperate() const
{
	if (Flags.Test(btl::CharacterFlag_ReturnField))
	{
		return true;
	}

	if (BanOperateFlags)
	{
		if (not btl::ChainAttackManager::IsSelectAction())
		{
			return true;
		}
	}

	if (btl::Utility::IsCameraProc())
	{
		return true;
	}

	if (btl::UIManager::IsTutorialBanOperate())
	{
		return true;
	}

	if (btl::BattleGlobal::IsFutureView())
	{
		return true;
	}

	return false;
}

bool btl::Character::IsBladeArtsEnd() const
{
	if (IsDriver())
	{
		return BladeActionType != btl::BladeActionType_Arts;
	}

	return false;
}

bool btl::Character::IsStop() const
{
	return Flags.Test(btl::CharacterFlag_Stop);
}

bool btl::Character::IsShackle() const
{
	return IsBuff(IsBlade() ? btl::BuffType_ShackleBlade : btl::BuffType_ShackleDriver);
}

bool btl::Character::IsWeaponMount() const
{
	return Flags.Test(btl::CharacterFlag_WeaponMount);
}

bool btl::Character::IsDeadVanish() const
{
	return Flags.Test(btl::CharacterFlag_DeadVanish);
}

bool btl::Character::IsWarp() const
{
	return Flags.Test(btl::CharacterFlag_Warp);
}

bool btl::Character::IsWarpRotation() const
{
	return Flags.Test(btl::CharacterFlag_WarpRotation);
}

bool btl::Character::IsWarpBattle() const
{
	return Flags.Test(btl::CharacterFlag_WarpBattle);
}

bool btl::Character::IsAutoAttack() const
{
	return AttackFlags.Test(btl::AttackFlag_AutoAttack);
}

bool btl::Character::IsCancelComboEnable() const
{
	return bCancelComboEnable;
}

bool btl::Character::IsCancelComboTime() const
{
	return CancelComboRemaining > 0.0f;
}

bool btl::Character::IsHitAnyTarget() const
{
	return AttackFlags.Test(btl::AttackFlag_HitAnyTarget);
}

bool btl::Character::IsEnterBattleDamage() const
{
	return AttackFlags.Test(btl::AttackFlag_EnterBattleDamage);
}

bool btl::Character::IsEnterBattleNow() const
{
	return AttackFlags.Test(btl::AttackFlag_EnterBattleNow);
}

bool btl::Character::IsInsideBattleLock() const
{
	return Flags.Test(btl::CharacterFlag_InsideBattleLock);
}

bool btl::Character::IsSufferDamage() const
{
	return Flags.Test(btl::CharacterFlag_SufferDamage);
}

bool btl::Character::IsBackHome() const
{
	return Flags.Test(btl::CharacterFlag_BackHome);
}

bool btl::Character::IsEnableBackHome() const
{
	return Action == btl::ActionType_Idle;
}

bool btl::Character::IsEnableBattleFace() const
{
	return IsPlayer();
}

bool btl::Character::IsHanaBusterReboot() const
{
	return ObjId == GfBladeId_Hanabuster and Flags.Test(btl::CharacterFlag_HanaBusterReboot);
}
