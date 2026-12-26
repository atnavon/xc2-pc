#include "CharaCmdPlayMotion.h"

#include "Chara.h"
#include "CharaManager.h"
#include "Extend.h"
#include "FrameManager.h"
#include "MotionStreamManager.h"
#include "ResourceManager.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfComEventAnim.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayMotion::ICmd_Finalize()
{
	if (not Flags.Test(event::CharaPlayMotionFlag_Active))
	{
		return;
	}

	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		Stop(GameObj);
	}

	IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Motion);

	if (BinData)
	{
		if (event::CharaManager::Get().IsStreamMode())
		{
			event::MotionStreamManager::Get().Free(BinData);
		}

		BinData = nullptr;
	}

	Flags.Clear(event::CharaPlayMotionFlag_Active);
}

event::CmdResult event::CharaCmdPlayMotion::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		if (BinData)
		{
			if (event::CharaManager::Get().IsStreamMode())
			{
				event::MotionStreamManager::Get().Free(BinData);
			}

			BinData = nullptr;
		}

		Flags.Clear(event::CharaPlayMotionFlag_Active);
		Flags.Clear(event::CharaPlayMotionFlag_Play);

		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		const char* AnimPath = event::Extend::Anm(InUpdateParams.Params.Args[1].GetString());

		if (event::CharaManager::Get().IsStreamMode())
		{
			BinData = event::MotionStreamManager::Get().Address(AnimPath);
		}
		else
		{
			BinData = event::ResourceManager::Get().Address(AnimPath);
		}

		if (not BinData)
		{
			return event::CmdResult_Done;
		}

		Speed = InUpdateParams.Params.Args[3].GetFloat();
		FrameSpeed = 0.0f;

		float StartFrame = InUpdateParams.Params.Args[4].GetFloat();

		Play(GameObj, StartFrame);

		IkUpdater->SetFootEnable(false, event::CharaIkUpdaterFootType_Motion);

		Life = InUpdateParams.Params.Args[2].GetFloat();
		Flags.Set(event::CharaPlayMotionFlag_Active);

		if (Life > 0.0f)
		{
			Flags.Clear(event::CharaPlayMotionFlag_Endless);
		}
		else
		{
			Flags.Set(event::CharaPlayMotionFlag_Endless);
		}

		ElapsedFrame = StartFrame;
		LastFrame = StartFrame + (Speed * (Life - 1.0f));
	}

	if (Flags.Test(event::CharaPlayMotionFlag_Play))
	{
		if (GfComEventAnim* AnimComponent = GameObj->GetEventAnimComponent())
		{
			AnimComponent->SetSpeed(event::FrameManager::Get().GetPlaySpeed(FrameSpeed));
		}
	}

	FrameSpeed = Speed * Chara->GetFrameInfo().RenderDeltaFrame;

	if (event::CharaManager::Get().IsStreamMode() and not Flags.Test(event::CharaPlayMotionFlag_Endless))
	{
		FrameSpeed = mm::Math::Clamp(FrameSpeed, 0.0f, mm::Math::Max(LastFrame - ElapsedFrame, 0.0f));
		ElapsedFrame += FrameSpeed;
	}

	if (not Flags.Test(event::CharaPlayMotionFlag_Endless))
	{
		Life -= DeltaFrame;

		if (Life < 0.0f)
		{
			Stop(GameObj);

			IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Motion);

			if (BinData)
			{
				if (event::CharaManager::Get().IsStreamMode())
				{
					event::MotionStreamManager::Get().Free(BinData);
				}

				BinData = nullptr;
			}

			Flags.Clear(event::CharaPlayMotionFlag_Active);

			return event::CmdResult_Done;
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayMotion::Setup(GfObjHandle InGameObjHandle, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater, bool bInEnable)
{
	Flags.Clear();
	GameObjHandle = InGameObjHandle;
	IkUpdater = InIkUpdater;
	DynamicsUpdater = InDynamicsUpdater;

	if (bInEnable)
	{
		Flags.Set(event::CharaPlayMotionFlag_Enable);
	}
}

void event::CharaCmdPlayMotion::Cleanup()
{
	Flags.Clear();
	GameObjHandle = GfObjHandle();
	IkUpdater = nullptr;
	DynamicsUpdater = nullptr;
}

void event::CharaCmdPlayMotion::Play(GfObj* InGameObj, float InStartFrame)
{
	if (not Flags.Test(event::CharaPlayMotionFlag_Enable))
	{
		return;
	}

	if (GfComEventAnim* AnimComponent = InGameObj->GetEventAnimComponent())
	{
		AnimComponent->Play(BinData, ml::FrameToTime(InStartFrame));
	}

	DynamicsUpdater->ResetDynamics(0);

	Flags.Set(event::CharaPlayMotionFlag_Play);
}

void event::CharaCmdPlayMotion::Stop(GfObj* InGameObj)
{
	if (not Flags.Test(event::CharaPlayMotionFlag_Play))
	{
		return;
	}

	if (GfComEventAnim* AnimComponent = InGameObj->GetEventAnimComponent())
	{
		AnimComponent->Stop();
		AnimComponent->SetSpeed(1.0f);
	}

	DynamicsUpdater->ResetDynamics(0);

	Flags.Clear(event::CharaPlayMotionFlag_Play);
}
