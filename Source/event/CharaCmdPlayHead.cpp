#include "CharaCmdPlayHead.h"

#include "Chara.h"
#include "SkipManager.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfBdat_EVT_headtype.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayHead::ICmd_Initialize()
{
	Flags.Clear();
}

void event::CharaCmdPlayHead::ICmd_Finalize()
{
	Idle();
}

event::CmdResult event::CharaCmdPlayHead::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		event::CharaHeadType HeadType = (event::CharaHeadType)InUpdateParams.Params.Args[1].GetInt();
		float Duration = InUpdateParams.Params.Args[2].GetFloat();
		bool bBlendIn = InUpdateParams.Params.Args[3].GetBool();
		bool bBlendOut = InUpdateParams.Params.Args[4].GetBool();

		Play(HeadType, Duration, bBlendIn, bBlendOut);
	}

	if (not Flags.Test(event::CharaPlayHeadFlag_Endless))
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

void event::CharaCmdPlayHead::Setup(GfObjHandle InGameObjHandle, event::CharaWeightPlayer* InWeightPlayer)
{
	GameObjHandle = InGameObjHandle;
	WeightPlayer = InWeightPlayer;
}

void event::CharaCmdPlayHead::Play(event::CharaHeadType InType, float InDuration, bool bInBlendIn, bool bInBlendOut)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		Type = InType;
		State = EVT_headtype_stat(InType);
		Life = InDuration;

		float Weight = mm::Math::Sat(EVT_headtype_weight(InType));
		float BlendDuration = EVT_headtype_blend(InType);

		if (bInBlendIn)
		{
			BlendInDuration = BlendDuration;
		}
		else
		{
			BlendInDuration = 0.0f;
		}

		if (bInBlendOut)
		{
			BlendOutDuration = BlendDuration;
		}
		else
		{
			BlendOutDuration = 0.0f;
		}

		bool bBlendIn = not event::SkipManager::Get().IsSkip();

		WeightPlayer->EaseIn(GfAnimLayer_Head, State, bBlendIn ? BlendInDuration : 0.0f, Weight, 1.0f, event::Curve_EaseInOutQuadratic, 0);
	}

	Flags.Set(event::CharaPlayHeadFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Clear(event::CharaPlayHeadFlag_Endless);
	}
	else
	{
		Flags.Set(event::CharaPlayHeadFlag_Endless);
	}
}

void event::CharaCmdPlayHead::Idle()
{
	if (GfObjUtil::GetObj(GameObjHandle) and Flags.Test(event::CharaPlayHeadFlag_Play))
	{
		bool bBlendOut = not event::SkipManager::Get().IsSkip();

		WeightPlayer->EaseOut(GfAnimLayer_Head, State, bBlendOut ? BlendOutDuration : 0.0f, event::Curve_EaseInOutQuadratic, 0);

		Type = event::CharaHeadType_None;
		Life = -1.0f;
	}

	Flags.Clear();
}

event::CharaHeadType event::CharaCmdPlayHead::GetType() const
{
	return Type;
}
