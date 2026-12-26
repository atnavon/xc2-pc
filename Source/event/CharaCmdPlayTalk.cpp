#include "CharaCmdPlayTalk.h"

#include "Chara.h"
#include "CharaFacialUtil.h"
#include "LipsyncManager.h"
#include "SkipManager.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayTalk::ICmd_Initialize()
{
	Flags.Clear();
	LipBlendWeight = 1.0f;
	HeadBlendWeight = 1.0f;
	SyncBlendStartWeight = 0.0f;
	SyncBlendElapsed = 0.0f;
}

void event::CharaCmdPlayTalk::ICmd_Finalize()
{
	Idle();
}

event::CmdResult event::CharaCmdPlayTalk::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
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
	float GameDeltaFrame = Chara->GetFrameInfo().GameDeltaFrame;
	float PrevTalkVolume = TalkVolume;
	event::CharaFacialType PlayFacialType = CmdPlayFacial->GetType();

	if (InUpdateParams.IterIndex == 0)
	{
		bool bManual = InUpdateParams.Params.Args[1].GetBool();
		float Duration = InUpdateParams.Params.Args[2].GetFloat();
		bool bLipWeightCombine = InUpdateParams.Params.Args[3].GetBool();
		bool bLipsync = InUpdateParams.Params.Args[4].GetBool();
		float LipWeight = InUpdateParams.Params.Args[5].GetFloat();
		float LipSpeed = InUpdateParams.Params.Args[6].GetFloat();
		float HeadWeight = InUpdateParams.Params.Args[7].GetFloat();
		float HeadSpeed = InUpdateParams.Params.Args[8].GetFloat();

		Play(bManual, Duration, PlayFacialType, bLipWeightCombine, bLipsync, LipWeight, LipSpeed, HeadWeight, HeadSpeed);
	}

	if (FacialType != PlayFacialType)
	{
		if (Life > 0.0f)
		{
			bool bManual = InUpdateParams.Params.Args[1].GetBool();
			bool bLipWeightCombine = InUpdateParams.Params.Args[3].GetBool();
			bool bLipsync = InUpdateParams.Params.Args[4].GetBool();
			float LipWeight = InUpdateParams.Params.Args[5].GetFloat();
			float LipSpeed = InUpdateParams.Params.Args[6].GetFloat();
			float HeadWeight = InUpdateParams.Params.Args[7].GetFloat();
			float HeadSpeed = InUpdateParams.Params.Args[8].GetFloat();

			Idle();
			Play(bManual, Life, PlayFacialType, bLipWeightCombine, bLipsync, LipWeight, LipSpeed, HeadWeight, HeadSpeed);
		}
	}

	if (bLipsync)
	{
		if (event::LipsyncManager::Get().IsActive())
		{
			TalkVolume = event::LipsyncManager::Get().GetVolume(LipsyncElapsed);
			Flags.Set(event::CharaPlayTalkFlag_Lipsync);
			LipsyncElapsed += GameDeltaFrame;
		}
	}

	LipBlendWeight = TalkVolume;

	if (HeadBlendWeight > LipBlendWeight)
	{
		if (TalkVolume < PrevTalkVolume)
		{
			SyncBlendElapsed = 0.0f;
			SyncBlendStartWeight = HeadBlendWeight;
		}

		if (SyncBlendElapsed < BlendOutDuration)
		{
			SyncBlendElapsed += GameDeltaFrame;

			if (SyncBlendElapsed >= BlendOutDuration)
			{
				SyncBlendElapsed = BlendOutDuration;
			}
		}

		if (SyncBlendElapsed < BlendOutDuration)
		{
			HeadBlendWeight = mm::Math::Sat(mm::Math::Lerp(SyncBlendStartWeight, LipBlendWeight, ((SyncBlendElapsed / BlendOutDuration))));
		}
		else
		{
			HeadBlendWeight = LipBlendWeight;
		}
	}
	else
	{
		HeadBlendWeight = LipBlendWeight;
	}

	if (CmdPlayFacial->IsDisableTalk())
	{
		LipBlendWeight = 0.0f;
		HeadBlendWeight = 0.0f;
	}

	WeightPlayer->SetEaseWeight(event::CharaFacialUtil::GetLipTalkStateName(), LipBlendWeight * 0.5f, 0);
	WeightPlayer->SetEaseWeight(event::CharaFacialUtil::GetHeadTalkStateName(), HeadBlendWeight, 0);

	if (not Flags.Test(event::CharaPlayTalkFlag_Endless))
	{
		Life -= GameDeltaFrame;

		if (Life < 0.0f)
		{
			Idle();

			return event::CmdResult_Done;
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayTalk::Setup(GfObjHandle InGameObjHandle, event::CharaCmdPlayFacial* InCmdPlayFacial, event::CharaWeightPlayer* InWeightPlayer)
{
	GameObjHandle = InGameObjHandle;
	CmdPlayFacial = InCmdPlayFacial;
	WeightPlayer = InWeightPlayer;
}

void event::CharaCmdPlayTalk::Play(bool bInManual, float InDuration, event::CharaFacialType InFacialType, bool bInLipWeightCombine, bool bInLipsync, float InLipWeight, float InLipSpeed, float InHeadWeight, float InHeadSpeed)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		const char* SheetName = event::CharaFacialUtil::GetSheetName(GameObj);

		if (mm::String::IsEmpty(SheetName))
		{
			return;
		}

		const bdat::Sheet* Sheet = fw::BdatManager::GetSheet(SheetName);

		FacialType = InFacialType;
		Life = InDuration;
		bLipsync = bInLipsync;
		TalkVolume = 1.0f;
		LipsyncElapsed = 0.0f;

		if (InLipWeight < 0.0f)
		{
			InLipWeight = Sheet->GetFloatCheck("talk_lip_weight", InFacialType);
		}
		else if (bInLipWeightCombine)
		{
			InLipWeight *= Sheet->GetFloatCheck("talk_lip_weight", InFacialType);
		}

		if (InLipSpeed < 0.0f)
		{
			InLipSpeed = Sheet->GetFloatCheck("talk_lip_speed", InFacialType);
		}

		if (InHeadWeight < 0.0f)
		{
			InHeadWeight = Sheet->GetFloatCheck("talk_head_weight", InFacialType);
		}

		if (InHeadSpeed < 0.0f)
		{
			InHeadSpeed = Sheet->GetFloatCheck("talk_head_speed", InFacialType);
		}

		float BlendDuration = Sheet->GetInt16Check("talk_blend", InFacialType);

		BlendInDuration = BlendDuration;
		BlendOutDuration = BlendDuration;

		bool bBlendIn = not event::SkipManager::Get().IsSkip();

		WeightPlayer->EaseIn(GfAnimLayer_Lip, event::CharaFacialUtil::GetLipTalkStateName(), bBlendIn ? BlendInDuration : 0.0f, InLipWeight, InLipSpeed, event::Curve_Linear, 0);
		WeightPlayer->EaseIn(GfAnimLayer_Head, event::CharaFacialUtil::GetHeadTalkStateName(), bBlendIn ? BlendInDuration : 0.0f, InHeadWeight, InHeadSpeed, event::Curve_Linear, 0);
	}

	Flags.Clear();
	Flags.Set(event::CharaPlayTalkFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Clear(event::CharaPlayTalkFlag_Endless);
	}
	else
	{
		Flags.Set(event::CharaPlayTalkFlag_Endless);
	}

	if (bInManual)
	{
		Flags.Set(event::CharaPlayTalkFlag_Manual);
	}
}

void event::CharaCmdPlayTalk::Idle()
{
	if (GfObjUtil::GetObj(GameObjHandle) and Flags.Test(event::CharaPlayTalkFlag_Play))
	{
		bool bBlendOut = not event::SkipManager::Get().IsSkip();

		WeightPlayer->EaseOut(GfAnimLayer_Lip, event::CharaFacialUtil::GetLipTalkStateName(), bBlendOut ? BlendOutDuration : 0.0f, event::Curve_Linear, 0);
		WeightPlayer->EaseOut(GfAnimLayer_Head, event::CharaFacialUtil::GetHeadTalkStateName(), bBlendOut ? BlendOutDuration : 0.0f, event::Curve_Linear, 0);

		FacialType = event::CharaFacialType_Idle;
		Life = -1.0f;
		LipsyncElapsed = 0.0f;
		TalkVolume = 1.0f;
	}

	Flags.Clear();
}

bool event::CharaCmdPlayTalk::IsManual() const
{
	return Flags.Test(event::CharaPlayTalkFlag_Manual);
}
