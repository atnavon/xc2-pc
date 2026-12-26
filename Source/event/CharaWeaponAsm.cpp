#include "CharaWeaponAsm.h"

#include "FrameManager.h"

#include "gf/GfEventModelBlade.h"
#include "gf/GfEventModelDriver.h"
#include "gf/GfEventModelWeapon.h"
#include "gf/GfObjUtil.h"

event::CharaWeaponAsm::CharaWeaponAsm()
{
}

event::CharaWeaponAsm::~CharaWeaponAsm()
{
}

void event::CharaWeaponAsm::Clear()
{
	ModeQueue.Clear();
	GameModel = nullptr;
	BinAnimData = nullptr;
	ActiveMode = event::CharaWeaponMode_Normal;
}

void event::CharaWeaponAsm::Update(float InDeltaFrame)
{
	if (GameModel and GfObjUtil::GetObj(GameModel->GetObjHandle()))
	{
		if (Flags.Test(event::CharaWeaponAsmFlag_Play))
		{
			if (IsPlayEnd(GameModel, Hand))
			{
				Flags.Clear(event::CharaWeaponAsmFlag_Play);
			}
		}

		if (not Flags.Test(event::CharaWeaponAsmFlag_Play) and not ModeQueue.IsEmpty())
		{
			Play(GameModel, ModeQueue[0], Hand, BinAnimData);

			ModeQueue.RemoveAt(0);

			if (not ModeQueue.IsEmpty())
			{
				Flags.Set(event::CharaWeaponAsmFlag_Play);
			}
		}

		SetSpeed(GameModel, event::FrameManager::Get().GetPlaySpeed(AnimDeltaFrame), Hand);

		AnimDeltaFrame = InDeltaFrame;
	}
	else
	{
		Clear();
	}
}

void event::CharaWeaponAsm::Mount(GfEventModel* InGameModel, bool bInEnable, uint8 InHand)
{
	ModeQueue.Clear();

	if (bInEnable)
	{
		ModeQueue.Add(event::CharaWeaponMode_Normal);
	}
	else
	{
		ModeQueue.Add(event::CharaWeaponMode_Idle);
	}

	ActiveMode = ModeQueue[0];
	Flags.Clear(event::CharaWeaponAsmFlag_Play);

	if (bInEnable)
	{
		Flags.Set(event::CharaWeaponAsmFlag_Mount);
	}
	else
	{
		Flags.Clear(event::CharaWeaponAsmFlag_Mount);
	}

	Hand = InHand;
	GameModel = InGameModel;
}

void event::CharaWeaponAsm::ExecCommand(GfEventModel* InGameModel, event::CharaWeaponCommand InCommand, uint8 InHand, const void* InBinAnimData)
{
	if (mm::OneOf(InGameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade))
	{
		if (not Flags.Test(event::CharaWeaponAsmFlag_Mount))
		{
			return;
		}
	}

	ModeQueue.Clear();

	switch (InCommand)
	{
		case event::CharaWeaponCommand_Normal:
		{
			ModeQueue.Add(event::CharaWeaponMode_Normal);

			break;
		}
		case event::CharaWeaponCommand_BattleStart:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleStart);
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_BattleIdle:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_BattleEnd:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleEnd);
			ModeQueue.Add(event::CharaWeaponMode_Normal);

			break;
		}
		case event::CharaWeaponCommand_Mode1Start:
		{
			switch (ActiveMode)
			{
				case event::CharaWeaponMode_Normal:
				case event::CharaWeaponMode_BattleIdle:
				case event::CharaWeaponMode_BattleMode1:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleModeChange);

					return;
				};
				case event::CharaWeaponMode_BattleMode2:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode2End);

					return;
				};
				case event::CharaWeaponMode_BattleMode3:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode3End);

					return;
				};
				case event::CharaWeaponMode_BattleMode4:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode4End);

					return;
				};
				case event::CharaWeaponMode_BattleMode5:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode5End);

					return;
				};
			}

			ModeQueue.Add(event::CharaWeaponMode_BattleMode1Start);
			ModeQueue.Add(event::CharaWeaponMode_BattleMode1);

			break;
		}
		case event::CharaWeaponCommand_Mode1:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode1);

			break;
		}
		case event::CharaWeaponCommand_Mode1End:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode1End);
			ModeQueue.Add(event::CharaWeaponMode_BattleModeStart);
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_Mode2Start:
		{
			switch (ActiveMode)
			{
				case event::CharaWeaponMode_Normal:
				case event::CharaWeaponMode_BattleIdle:
				case event::CharaWeaponMode_BattleMode2:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleModeChange);

					return;
				};
				case event::CharaWeaponMode_BattleMode1:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode1End);

					return;
				};
				case event::CharaWeaponMode_BattleMode3:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode3End);

					return;
				};
				case event::CharaWeaponMode_BattleMode4:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode4End);

					return;
				};
				case event::CharaWeaponMode_BattleMode5:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode5End);

					return;
				};
			}

			ModeQueue.Add(event::CharaWeaponMode_BattleMode2Start);
			ModeQueue.Add(event::CharaWeaponMode_BattleMode2);

			break;
		}
		case event::CharaWeaponCommand_Mode2:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode2);

			break;
		}
		case event::CharaWeaponCommand_Mode2End:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode2End);
			ModeQueue.Add(event::CharaWeaponMode_BattleModeStart);
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_Mode3Start:
		{
			switch (ActiveMode)
			{
				case event::CharaWeaponMode_Normal:
				case event::CharaWeaponMode_BattleIdle:
				case event::CharaWeaponMode_BattleMode3:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleModeChange);

					return;
				};
				case event::CharaWeaponMode_BattleMode1:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode1End);

					return;
				};
				case event::CharaWeaponMode_BattleMode2:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode2End);

					return;
				};
				case event::CharaWeaponMode_BattleMode4:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode4End);

					return;
				};
				case event::CharaWeaponMode_BattleMode5:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode5End);

					return;
				};
			}

			ModeQueue.Add(event::CharaWeaponMode_BattleMode3Start);
			ModeQueue.Add(event::CharaWeaponMode_BattleMode3);

			break;
		}
		case event::CharaWeaponCommand_Mode3:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode3);

			break;
		}
		case event::CharaWeaponCommand_Mode3End:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode3End);
			ModeQueue.Add(event::CharaWeaponMode_BattleModeStart);
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_Mode4Start:
		{
			switch (ActiveMode)
			{
				case event::CharaWeaponMode_Normal:
				case event::CharaWeaponMode_BattleIdle:
				case event::CharaWeaponMode_BattleMode4:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleModeChange);

					return;
				};
				case event::CharaWeaponMode_BattleMode1:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode1End);

					return;
				};
				case event::CharaWeaponMode_BattleMode2:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode2End);

					return;
				};
				case event::CharaWeaponMode_BattleMode3:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode3End);

					return;
				};
				case event::CharaWeaponMode_BattleMode5:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode5End);

					return;
				};
			}

			ModeQueue.Add(event::CharaWeaponMode_BattleMode4Start);
			ModeQueue.Add(event::CharaWeaponMode_BattleMode4);

			break;
		}
		case event::CharaWeaponCommand_Mode4:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode4);

			break;
		}
		case event::CharaWeaponCommand_Mode4End:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode4End);
			ModeQueue.Add(event::CharaWeaponMode_BattleModeStart);
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_Mode5Start:
		{
			switch (ActiveMode)
			{
				case event::CharaWeaponMode_Normal:
				case event::CharaWeaponMode_BattleIdle:
				case event::CharaWeaponMode_BattleMode5:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleModeChange);

					return;
				};
				case event::CharaWeaponMode_BattleMode1:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode1End);

					return;
				};
				case event::CharaWeaponMode_BattleMode2:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode2End);

					return;
				};
				case event::CharaWeaponMode_BattleMode3:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode3End);

					return;
				};
				case event::CharaWeaponMode_BattleMode4:
				{
					ModeQueue.Add(event::CharaWeaponMode_BattleMode4End);

					return;
				};
			}

			ModeQueue.Add(event::CharaWeaponMode_BattleMode5Start);
			ModeQueue.Add(event::CharaWeaponMode_BattleMode5);

			break;
		}
		case event::CharaWeaponCommand_Mode5:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode5);

			break;
		}
		case event::CharaWeaponCommand_Mode5End:
		{
			ModeQueue.Add(event::CharaWeaponMode_BattleMode5End);
			ModeQueue.Add(event::CharaWeaponMode_BattleModeStart);
			ModeQueue.Add(event::CharaWeaponMode_BattleIdle);

			break;
		}
		case event::CharaWeaponCommand_Special:
		{
			ModeQueue.Add(event::CharaWeaponMode_Special);

			break;
		}
	}

	AnimDeltaFrame = 0.0f;
	GameModel = InGameModel;
	BinAnimData = InBinAnimData;
	ActiveMode = ModeQueue[0];
	Flags.Clear(event::CharaWeaponAsmFlag_Play);
	Hand = InHand;
}

void event::CharaWeaponAsm::Play(GfEventModel* InGameModel, event::CharaWeaponMode InMode, uint8 InHand, const void* InBinAnimData)
{
	static constexpr const char* AnimNames[] =
	{
		"%s_%s_idle",
		"%s_normal",
		"%s_btstart",
		"%s_btidle",
		"%s_btend",
		"%s_btmdch",
		"%s_btmdstart",
		"%s_btstmode1",
		"%s_btmode1",
		"%s_btedmode1",
		"%s_btstmode2",
		"%s_btmode2",
		"%s_btedmode2",
		"%s_btstmode3",
		"%s_btmode3",
		"%s_btedmode3",
		"%s_btstmode4",
		"%s_btmode4",
		"%s_btedmode4",
		"%s_btstmode5",
		"%s_btmode5",
		"%s_btedmode5",
		"special",
	};

	if (InGameModel->AsDriver() or InGameModel->AsBlade())
	{
		GfObjHandle WeaponObjHandle = InGameModel->GetWeaponObjHandle(InHand);
		GfObjHandle GameObjHandle = InGameModel->GetObjHandle();

		if (not WeaponObjHandle or not GameObjHandle)
		{
			return;
		}

		const char* MotionResourceName = mm::String::NullIfEmpty(GfObjUtil::GetAssetMotionResourceName(WeaponObjHandle));
		const char* ModelBaseName = mm::String::NullIfEmpty(GfObjUtil::GetModelBaseName(GameObjHandle));

		if (not MotionResourceName or not ModelBaseName or InMode > event::CharaWeaponMode_BattleMode5End)
		{
			return;
		}

		mm::Str64 AnimName;

		if (InMode == event::CharaWeaponMode_Idle)
		{
			AnimName = mm::Str64::Format(AnimNames[InMode], MotionResourceName, ModelBaseName);
		}
		else
		{
			AnimName = mm::Str64::Format(AnimNames[InMode], MotionResourceName);
		}

		InGameModel->PlayWeaponAnim(InHand, AnimName);

		if (InMode == event::CharaWeaponMode_Idle)
		{
			InGameModel->SetWeaponFieldMount();
		}
		else
		{
			InGameModel->SetWeaponBattleMount();
		}
	}
	else if (GfEventModelWeapon* WeaponGameModel = InGameModel->AsWeapon())
	{
		if (GfObjHandle GameObjHandle = WeaponGameModel->GetObjHandle())
		{
			if (const char* MotionResourceName = mm::String::NullIfEmpty(GfObjUtil::GetAssetMotionResourceName(GameObjHandle)))
			{
				if (InMode == event::CharaWeaponMode_Special)
				{
					WeaponGameModel->PlayAnim(InBinAnimData);
				}
				else
				{
					if (InMode == event::CharaWeaponMode_Idle)
					{
						InMode = event::CharaWeaponMode_Normal;
					}

					WeaponGameModel->PlayAnim(mm::Str64::Format(AnimNames[InMode], MotionResourceName));
				}
			}
		}
	}
}

void event::CharaWeaponAsm::ResetSpeed()
{
	if (GameModel and GfObjUtil::GetObj(GameModel->GetObjHandle()))
	{
		SetSpeed(GameModel, 1.0f, Hand);
	}
}

void event::CharaWeaponAsm::SetSpeed(GfEventModel* InGameModel, float InSpeed, uint8 InHand)
{
	if (GfEventModelDriver* DriverGameModel = InGameModel->AsDriver())
	{
		DriverGameModel->SetWeaponAnimSpeed(InHand, InSpeed);
	}
	else if (GfEventModelBlade* BladeGameModel = InGameModel->AsBlade())
	{
		BladeGameModel->SetWeaponAnimSpeed(InHand, InSpeed);
	}
	else if (GfEventModelWeapon* WeaponGameModel = InGameModel->AsWeapon())
	{
		WeaponGameModel->SetAnimSpeed(InSpeed);
	}
}

bool event::CharaWeaponAsm::IsPlayEnd(GfEventModel* InGameModel, uint8 InHand)
{
	if (GfEventModelDriver* DriverGameModel = InGameModel->AsDriver())
	{
		return DriverGameModel->IsWeaponAnimPlayEnd(InHand);
	}
	else if (GfEventModelBlade* BladeGameModel = InGameModel->AsBlade())
	{
		return BladeGameModel->IsWeaponAnimPlayEnd(InHand);
	}
	else if (GfEventModelWeapon* WeaponGameModel = InGameModel->AsWeapon())
	{
		return WeaponGameModel->IsAnimPlayEnd();
	}

	return true;
}
