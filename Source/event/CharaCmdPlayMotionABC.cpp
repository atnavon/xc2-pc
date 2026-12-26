#include "CharaCmdPlayMotionABC.h"

#include "Chara.h"
#include "CharaDynamicsUpdater.h"
#include "Extend.h"
#include "FrameManager.h"
#include "ResourceManager.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfComEventAnim.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayMotionABC::ICmd_Finalize()
{
	if (not Flags.Test(event::CharaPlayMotionABCFlag_Active))
	{
		return;
	}

	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		Stop(GameObj);
	}

	IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Motion);

	Flags.Clear(event::CharaPlayMotionABCFlag_Active);
}

event::CmdResult event::CharaCmdPlayMotionABC::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		const void* ResourceData[event::CharaMotionABCAnimType_COUNT] = {};
		uint32 AnimCount = 0;

		for (uint32 i = 0; i < event::CharaMotionABCAnimType_COUNT; ++i)
		{
			AnimIndices[i] = NO_INDEX;
			AnimPaths[i] = InUpdateParams.Params.Args[i + 1].GetString();
		}

		for (uint32 i = 0; i < event::CharaMotionABCAnimType_COUNT; ++i)
		{
			if (not mm::String::IsEmpty(AnimPaths[i]))
			{
				ResourceData[AnimCount] = event::ResourceManager::Get().Address(event::Extend::Anm(AnimPaths[i]));

				if (not ResourceData[AnimCount])
				{
					return event::CmdResult_Done;
				}

				AnimIndices[i] = AnimCount;
				AnimCount++;
			}
		}

		Speed = InUpdateParams.Params.Args[6].GetFloat();
		FrameSpeed = 0.0f;

		if (GfComEventAnim* AnimComponent = GameObj->GetEventAnimComponent())
		{
			AnimComponent->InitMulti(ResourceData, AnimCount);
		}

		DynamicsUpdater->ResetDynamics(0);

		ActiveAnimType = event::CharaMotionABCAnimType_In;
		BlendElapsed = 0.0f;

		for (uint32 i = 0; i < event::CharaMotionABCAnimType_COUNT; ++i)
		{
			BlendWeights[i] = 0.0f;
			BlendFactors[i] = 0.0f;
		}

		float StartFrame = InUpdateParams.Params.Args[9].GetFloat();

		if (Play(GameObj, event::CharaMotionABCAnimType_In, StartFrame))
		{
			State = event::CharaMotionABCState_In;
		}
		else if (Play(GameObj, event::CharaMotionABCAnimType_Loop, 0.0f))
		{
			State = event::CharaMotionABCState_Loop;
		}
		else
		{
			return event::CmdResult_Done;
		}

		IkUpdater->SetFootEnable(false, event::CharaIkUpdaterFootType_Motion);

		LifeIn = InUpdateParams.Params.Args[4].GetFloat();
		LifeOut = InUpdateParams.Params.Args[5].GetFloat();
		Flags.Set(event::CharaPlayMotionABCFlag_Active);
	}

	if (GfComEventAnim* AnimComponent = GameObj->GetEventAnimComponent())
	{
		AnimComponent->SetSpeed(event::FrameManager::Get().GetPlaySpeed(FrameSpeed));
	}

	FrameSpeed = Speed * Chara->GetFrameInfo().RenderDeltaFrame;

	if (State == event::CharaMotionABCState_In)
	{
		if (GameObj->GetEventAnimComponent()->IsEndMulti())
		{
			if (Play(GameObj, event::CharaMotionABCAnimType_Loop, 0.0f))
			{
				State = event::CharaMotionABCState_Loop;
			}
		}
	}

	if (mm::OneOf(State, event::CharaMotionABCState_In, event::CharaMotionABCState_Loop))
	{
		LifeIn -= DeltaFrame;

		if (LifeIn < 0.0f)
		{
			if (Play(GameObj, event::CharaMotionABCAnimType_Out, 0.0f))
			{
				State = event::CharaMotionABCState_Out;
			}
			else
			{
				State = event::CharaMotionABCState_Stop;
			}
		}
	}
	else if (State == event::CharaMotionABCState_Out)
	{
		LifeOut -= DeltaFrame;

		if (LifeOut <= 0.0f or Speed <= 0.0f)
		{
			State = event::CharaMotionABCState_Stop;
		}
	}

	float BlendIn = InUpdateParams.Params.Args[7].GetFloat();
	float BlendOut = InUpdateParams.Params.Args[8].GetFloat();

	UpdateBlend(GameObj, BlendIn, BlendOut, Chara->GetFrameInfo().RenderDeltaFrame);

	if (State == event::CharaMotionABCState_Stop)
	{
		Stop(GameObj);

		IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Motion);

		State = event::CharaMotionABCState_None;

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayMotionABC::Setup(GfObjHandle InGameObjHandle, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	GameObjHandle = InGameObjHandle;
	IkUpdater = InIkUpdater;
	DynamicsUpdater = InDynamicsUpdater;
}

void event::CharaCmdPlayMotionABC::UpdateBlend(GfObj* InGameObj, float InBlendInDuration, float InBlendOutDuration, float InDeltaFrame)
{
	float BlendAlpha = 1.0f;

	switch (ActiveAnimType)
	{
		case event::CharaMotionABCAnimType_Loop:
		{
			if (InBlendInDuration >= 0.0f)
			{
				BlendAlpha = mm::Math::Min((BlendElapsed + 1.0f) / mm::Math::Max(InBlendInDuration, 1.0f), 1.0f);
			}

			break;
		}
		case event::CharaMotionABCAnimType_Out:
		{
			if (InBlendOutDuration >= 0.0f)
			{
				BlendAlpha = mm::Math::Min((BlendElapsed + 1.0f) / mm::Math::Max(InBlendOutDuration, 1.0f), 1.0f);
			}
			else
			{
				BlendAlpha = mm::Math::Min((BlendElapsed + 1.0f) / 10.0f, 1.0f);
			}

			break;
		}
	}

	BlendElapsed += InDeltaFrame;

	mm::Mem::Set(BlendWeights, 0.0f);

	BlendWeights[ActiveAnimType] = BlendAlpha;

	float BlendAlphaInv = 1.0f - BlendAlpha;

	if (BlendAlphaInv > 0.0f)
	{
		for (uint32 i = 0; i < event::CharaMotionABCAnimType_COUNT; ++i)
		{
			BlendWeights[i] += BlendAlphaInv * BlendFactors[i];
		}
	}

	float Weights[event::CharaMotionABCAnimType_COUNT];

	for (uint32 i = 0; i < event::CharaMotionABCAnimType_COUNT; ++i)
	{
		if (AnimIndices[i] != NO_INDEX)
		{
			Weights[AnimIndices[i]] = BlendWeights[i];
		}
	}

	InGameObj->GetEventAnimComponent()->SetWeightsMulti(Weights);
}

bool event::CharaCmdPlayMotionABC::Play(GfObj* InGameObj, event::CharaMotionABCAnimType InType, float InStartFrame)
{
	uint32 AnimIndex = AnimIndices[InType];

	if (AnimIndex == NO_INDEX)
	{
		return false;
	}

	if (GfComEventAnim* AnimComponent = InGameObj->GetEventAnimComponent())
	{
		AnimComponent->PlayMulti(AnimIndex, ml::FrameToTime(InStartFrame));
	}

	ActiveAnimType = InType;
	BlendElapsed = 0.0f;

	float TotalBlendWeight = mm::Math::ArraySum(BlendWeights);

	if (TotalBlendWeight > 0.0f)
	{
		for (uint32 i = 0; i < event::CharaMotionABCAnimType_COUNT; ++i)
		{
			BlendFactors[i] = BlendWeights[i] / TotalBlendWeight;
		}
	}
	else
	{
		mm::Mem::Set(BlendFactors, 0.0f);

		BlendFactors[InType] = 1.0f;
	}

	return true;
}

void event::CharaCmdPlayMotionABC::Stop(GfObj* InGameObj)
{
	if (GfComEventAnim* AnimComponent = InGameObj->GetEventAnimComponent())
	{
		AnimComponent->StopMulti();
		AnimComponent->SetSpeed(1.0f);
	}

	DynamicsUpdater->ResetDynamics(0);
}
