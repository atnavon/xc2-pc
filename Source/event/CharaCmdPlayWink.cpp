#include "CharaCmdPlayWink.h"

#include "AttachActor.h"
#include "Chara.h"
#include "CharaTargetUtil.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "SkipManager.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayWink::ICmd_Initialize()
{
	Flags.Clear();
}

void event::CharaCmdPlayWink::ICmd_Finalize()
{
	Idle();
}

event::CmdResult event::CharaCmdPlayWink::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return event::CmdResult_Done;
	}

	if (not CmdPlayFacial)
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		event::CharaWinkType Type = (event::CharaWinkType)InUpdateParams.Params.Args[1].GetInt();
		float Duration = InUpdateParams.Params.Args[2].GetFloat();
		bool bManual = InUpdateParams.Params.Args[3].GetBool();
		float LensTargetX = InUpdateParams.Params.Args[4].GetFloat();
		float LensTargetY = InUpdateParams.Params.Args[5].GetFloat();
		uint32 CharacterIndex = InUpdateParams.Params.Args[6].GetInt();
		bool bBlendIn = InUpdateParams.Params.Args[7].GetBool();
		bool bBlendOut = InUpdateParams.Params.Args[8].GetBool();

		event::ObjectCharacter* CharacterObject = nullptr;

		if (bManual and CharacterIndex != NO_INDEX)
		{
			uint32 CharacterCount = event::ObjectManager::Get().GetCharacterCount();

			if (CharacterIndex >= CharacterCount)
			{
				CharacterIndex = CharacterCount - 1;
			}

			CharacterObject = event::ObjectManager::Get().GetCharacter(CharacterIndex);
		}

		Play(Type, Duration, bManual, mm::Vec2(LensTargetX, LensTargetY), CharacterObject, bBlendIn, bBlendOut);
	}
	else
	{
		if (Flags.Test(event::CharaPlayWinkFlag_Manual) and TargetCharacterObject)
		{
			bool bBlendIn = not event::SkipManager::Get().IsSkip();
			mm::Vec2 ManualLensTarget = CalcLensTargetFromPos(TargetCharacterObject->GetEyePosition());

			LensPlayer->SetManualTarget(true, ManualLensTarget, not bBlendIn);
		}
	}

	WinkPlayer->SetIdleWink(not CmdPlayFacial->IsDisableWink());

	if (not Flags.Test(event::CharaPlayWinkFlag_Endless))
	{
		Life -= DeltaFrame;

		if (Life < 0.0f)
		{
			Play(event::CharaWinkType_Idle, -1.0f, false, mm::Vec2::Zero, nullptr, Flags.Test(event::CharaPlayWinkFlag_BlendOut), false);
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayWink::Setup(GfObjHandle InGameObjHandle, event::CharaCmdPlayFacial* InCmdPlayFacial, event::CharaWinkPlayer* InWinkPlayer, event::CharaLensPlayer* InLensPlayer, event::AttachActor* InAttachActor)
{
	GameObjHandle = InGameObjHandle;
	CmdPlayFacial = InCmdPlayFacial;
	WinkPlayer = InWinkPlayer;
	LensPlayer = InLensPlayer;
	AttachActor = InAttachActor;
	EyeDirection = event::CharaTargetUtil::GetDefaultEyeVector(InGameObjHandle);
}

void event::CharaCmdPlayWink::Play(event::CharaWinkType InType, float InDuration, bool bInManual, const mm::Vec2& InLensTarget, event::ObjectCharacter* InTargetCharacterObject, bool bInBlendIn, bool bInBlendOut)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		bool bBlendIn = not event::SkipManager::Get().IsSkip();

		switch (InType)
		{
			case event::CharaWinkType_Idle:
			{
				WinkPlayer->Idle(not bBlendIn);

				break;
			}
			case event::CharaWinkType_Open:
			{
				WinkPlayer->Open(not bBlendIn);

				break;
			}
			case event::CharaWinkType_Close:
			{
				WinkPlayer->Close(not bBlendIn);

				break;
			}
		}

		mm::Vec2 ManualLensTarget = InLensTarget;

		if (bInManual and InTargetCharacterObject)
		{
			ManualLensTarget = CalcLensTargetFromPos(InTargetCharacterObject->GetEyePosition());
		}

		LensPlayer->SetManualTarget(bInManual, ManualLensTarget, not bBlendIn or not bInBlendIn);

		Life = InDuration;
		LensTarget = InLensTarget;
		TargetCharacterObject = InTargetCharacterObject;
		Flags.Clear();

		if (bInManual)
		{
			Flags.Set(event::CharaPlayWinkFlag_Manual);
		}
		else
		{
			Flags.Clear(event::CharaPlayWinkFlag_Manual);
		}

		if (bInBlendOut)
		{
			Flags.Set(event::CharaPlayWinkFlag_BlendOut);
		}
		else
		{
			Flags.Clear(event::CharaPlayWinkFlag_BlendOut);
		}
	}

	Flags.Set(event::CharaPlayWinkFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Clear(event::CharaPlayWinkFlag_Endless);
	}
	else
	{
		Flags.Set(event::CharaPlayWinkFlag_Endless);
	}
}

void event::CharaCmdPlayWink::Idle()
{
	if (GfObjUtil::GetObj(GameObjHandle) and Flags.Test(event::CharaPlayWinkFlag_Play))
	{
		bool bBlendOut = not event::SkipManager::Get().IsSkip();

		WinkPlayer->Idle(not bBlendOut);

		if (Flags.Test(event::CharaPlayWinkFlag_Manual))
		{
			LensPlayer->SetManualTarget(false, mm::Vec2::Zero, not bBlendOut);
		}

		LensTarget = mm::Vec2::Zero;
		TargetCharacterObject = nullptr;
		Life = -1.0f;
	}

	Flags.Clear();
}

void event::CharaCmdPlayWink::SetEyePosition(const mm::Vec3& InPosition)
{
	EyePosition = InPosition;
}

mm::Vec2 event::CharaCmdPlayWink::CalcLensTargetFromPos(const mm::Vec3& InTargetPos)
{
	mm::Mat44 HeadBoneMatrix;

	if (AttachActor and AttachActor->GetBoneMatrixGlobal(HeadBoneMatrix, "JU_head"))
	{
		EyePosition = mm::Mat44::GetTranslation(HeadBoneMatrix);

		if (mm::Vec3::IsNearlyEqual(EyePosition, InTargetPos))
		{
			return mm::Vec2::Zero;
		}

		mm::Vec3 TargetVector = InTargetPos - EyePosition;
		float TargetDistance = mm::Vec3::Length(TargetVector);
		mm::Vec3 EyeVector = mm::Mat44::TransformDir(HeadBoneMatrix, EyeDirection * TargetDistance);

		return event::CharaTargetUtil::CalcLensTarget(EyeVector, TargetVector);
	}

	return mm::Vec2::Zero;
}
