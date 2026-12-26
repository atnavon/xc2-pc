#include "ShakeManager.h"

#include "FrameManager.h"

event::ShakeManager::ShakeManager()
{
}

event::ShakeManager::~ShakeManager()
{
}

void event::ShakeManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
		case event::MessageType_Tail:
		{
			Tail();

			break;
		}
	}
}

void event::ShakeManager::Create()
{
	Clear();

	IdleShakeIndex = Shaker.Register("event/cam/cm_cam_noise_idle.eva");
	ShakeIndices[0] = Shaker.Register("event/cam/cm_cam_noise_ss.eva");
	ShakeIndices[1] = Shaker.Register("event/cam/cm_cam_noise_s.eva");
	ShakeIndices[2] = Shaker.Register("event/cam/cm_cam_noise_m.eva");
	ShakeIndices[3] = Shaker.Register("event/cam/cm_cam_noise_l.eva");
}

void event::ShakeManager::Destroy()
{
	Clear();

	Shaker.Cleanup();

	mm::Mem::Zero(ShakeIndices);

	IdleShakeIndex = 0;
}

void event::ShakeManager::Clear()
{
	Shaker.Clear();

	Flags.Clear();
}

void event::ShakeManager::Update()
{
	if (Flags.Test(event::ShakeManagerFlag_Play))
	{
		if (not Shaker.IsPlay())
		{
			Idle();
		}
	}

	const event::FrameInfo& FrameInfo = event::FrameManager::Get().GetFrameInfo();

	if (FrameInfo.RenderDeltaFrame > 0.0f)
	{
		Shaker.Update(FrameInfo.DeltaFrame, FrameInfo.RenderDeltaFrame);
	}
}

void event::ShakeManager::Tail()
{
	Shaker.Tail();
}

void event::ShakeManager::Idle()
{
	if (Flags.Test(event::ShakeManagerFlag_IdleShake))
	{
		Shaker.Play(IdleShakeIndex, -1.0f, -1.0f, -1.0f);
	}
	else
	{
		Shaker.Stop();
	}

	Flags.Clear(event::ShakeManagerFlag_Play);
}

void event::ShakeManager::Play(const char* InName, float InDuration, float InBlendInDuration, float InBlendOutDuration)
{
	static constexpr const char* Names[] =
	{
		"TYPE_SS",
		"TYPE_S",
		"TYPE_M",
		"TYPE_L",
	};

	uint32 Index = NO_INDEX;

	for (uint32 i = 0; i < mm::CountOf(Names); ++i)
	{
		if (mm::String::Equals(Names[i], InName))
		{
			Index = i;

			break;
		}
	}

	if (Index == NO_INDEX)
	{
		return;
	}

	Shaker.Play(ShakeIndices[Index], InDuration, InBlendInDuration, InBlendOutDuration);

	Flags.Set(event::ShakeManagerFlag_Play);
}

void event::ShakeManager::SetIdleShake(bool bInEnable)
{
	if (Flags.Set(event::ShakeManagerFlag_IdleShake, bInEnable))
	{
		if (not Flags.Test(event::ShakeManagerFlag_Play))
		{
			Idle();
		}
	}
}
