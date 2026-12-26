#include "CharaCmdPlayFacial.h"

#include "Chara.h"
#include "CharaFacialUtil.h"
#include "SkipManager.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayFacial::ICmd_Initialize()
{
	Flags.Clear();
}

void event::CharaCmdPlayFacial::ICmd_Finalize()
{
	Idle();
}

event::CmdResult event::CharaCmdPlayFacial::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		event::CharaFacialType FacialType = (event::CharaFacialType)InUpdateParams.Params.Args[1].GetInt();
		float Duration = InUpdateParams.Params.Args[2].GetFloat();
		int32 BrowId = InUpdateParams.Params.Args[3].GetInt();
		float BrowWeight = InUpdateParams.Params.Args[4].GetFloat();
		int32 EyeId = InUpdateParams.Params.Args[5].GetInt();
		float EyeWeight = InUpdateParams.Params.Args[6].GetFloat();
		int32 LipId = InUpdateParams.Params.Args[7].GetInt();
		float LipWeight = InUpdateParams.Params.Args[8].GetFloat();
		float BlendInDuration = InUpdateParams.Params.Args[9].GetFloat();
		float BlendOutDuration = InUpdateParams.Params.Args[10].GetFloat();

		Play(FacialType, Duration, BrowId, BrowWeight, EyeId, EyeWeight, LipId, LipWeight, BlendInDuration, BlendOutDuration);
	}

	if (not Flags.Test(event::CharaPlayFacialFlag_Endless))
	{
		Life -= DeltaFrame;

		if (Life < 0.0f)
		{
			Idle();

			return event::CmdResult_Done;
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayFacial::Setup(GfObjHandle InGameObjHandle, event::CharaWeightPlayer* InWeightPlayer)
{
	GameObjHandle = InGameObjHandle;
	WeightPlayer = InWeightPlayer;
}

void event::CharaCmdPlayFacial::Play(event::CharaFacialType InType, float InDuration, int32 InBrowId, float InBrowWeight, int32 InEyeId, float InEyeWeight, int32 InLipId, float InLipWeight, float InBlendInDuration, float InBlendOutDuration)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		const char* SheetName = event::CharaFacialUtil::GetSheetName(GameObj);

		if (not mm::String::IsEmpty(SheetName))
		{
			const bdat::Sheet* Sheet = fw::BdatManager::GetSheet(SheetName);

			Type = InType;
			Life = InDuration;

			if (InBrowId < 0)
			{
				InBrowId = Sheet->GetInt16Check("brow_type", InType);
			}

			if (InBrowWeight < 0.0f)
			{
				InBrowWeight = Sheet->GetFloatCheck("brow_weight", InType);
			}

			if (InEyeId < 0)
			{
				InEyeId = Sheet->GetInt16Check("eye_type", InType);
			}

			if (InEyeWeight < 0.0f)
			{
				InEyeWeight = Sheet->GetFloatCheck("eye_weight", InType);
			}

			if (InLipId < 0)
			{
				InLipId = Sheet->GetInt16Check("lip_type", InType);
			}

			if (InLipWeight < 0.0f)
			{
				InLipWeight = Sheet->GetFloatCheck("lip_weight", InType);
			}

			if (InBlendInDuration < 0.0f)
			{
				BlendInDuration = Sheet->GetInt16Check("facial_blend", InType);
			}
			else
			{
				BlendInDuration = InBlendInDuration;
			}

			if (InBlendOutDuration < 0.0f)
			{
				BlendOutDuration = Sheet->GetInt16Check("facial_blend", Type);
			}
			else
			{
				BlendOutDuration = InBlendOutDuration;
			}

			BrowState = event::CharaFacialUtil::GetBrowStateName(InBrowId);
			EyeState = event::CharaFacialUtil::GetEyeStateName(InEyeId);
			LipState = event::CharaFacialUtil::GetLipStateName(InLipId);

			if (event::CharaFacialUtil::IsLipDisableTalk(InLipId))
			{
				Flags.Set(event::CharaPlayFacialFlag_DisableTalk);
			}
			else
			{
				Flags.Clear(event::CharaPlayFacialFlag_DisableTalk);
			}

			if (event::CharaFacialUtil::IsEyeDisableWink(InEyeId))
			{
				Flags.Set(event::CharaPlayFacialFlag_DisableWink);
			}
			else
			{
				Flags.Clear(event::CharaPlayFacialFlag_DisableWink);
			}

			bool bBlendIn = not event::SkipManager::Get().IsSkip();

			if (not mm::String::IsEmpty(BrowState))
			{
				WeightPlayer->EaseIn(GfAnimLayer_Brow, BrowState, bBlendIn ? BlendInDuration : 0.0f, InBrowWeight, 1.0f, event::Curve_Linear, 0);
			}

			if (not mm::String::IsEmpty(EyeState))
			{
				WeightPlayer->EaseIn(GfAnimLayer_Eye, EyeState, bBlendIn ? BlendInDuration : 0.0f, InEyeWeight, 1.0f, event::Curve_Linear, 0);
			}

			if (not mm::String::IsEmpty(LipState))
			{
				WeightPlayer->EaseIn(GfAnimLayer_Lip, LipState, bBlendIn ? BlendInDuration : 0.0f, InLipWeight, 1.0f, event::Curve_Linear, 0);
			}
		}
	}

	Flags.Set(event::CharaPlayFacialFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Clear(event::CharaPlayFacialFlag_Endless);
	}
	else
	{
		Flags.Set(event::CharaPlayFacialFlag_Endless);
	}
}

void event::CharaCmdPlayFacial::Idle()
{
	if (GfObjUtil::GetObj(GameObjHandle) and Flags.Test(event::CharaPlayFacialFlag_Play))
	{
		bool bBlendOut = not event::SkipManager::Get().IsSkip();

		if (not mm::String::IsEmpty(BrowState))
		{
			WeightPlayer->EaseOut(GfAnimLayer_Brow, BrowState, bBlendOut ? BlendOutDuration : 0.0f, event::Curve_Linear, 0);
		}

		if (not mm::String::IsEmpty(EyeState))
		{
			WeightPlayer->EaseOut(GfAnimLayer_Eye, EyeState, bBlendOut ? BlendOutDuration : 0.0f, event::Curve_Linear, 0);
		}

		if (not mm::String::IsEmpty(LipState))
		{
			WeightPlayer->EaseOut(GfAnimLayer_Lip, LipState, bBlendOut ? BlendOutDuration : 0.0f, event::Curve_Linear, 0);
		}

		Type = event::CharaFacialType_Idle;
		Life = -1.0f;
	}

	Flags.Clear();
}

event::CharaFacialType event::CharaCmdPlayFacial::GetType() const
{
	return Type;
}

bool event::CharaCmdPlayFacial::IsDisableTalk() const
{
	return Flags.Test(event::CharaPlayFacialFlag_DisableTalk);
}

bool event::CharaCmdPlayFacial::IsDisableWink() const
{
	return Flags.Test(event::CharaPlayFacialFlag_DisableWink);
}
