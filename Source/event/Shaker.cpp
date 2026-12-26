#include "Shaker.h"

#include "RchaCamera.h"

event::Shaker::Shaker()
{
}

event::Shaker::~Shaker()
{
	Cleanup();
}

void event::Shaker::Setup()
{
	Clear();
}

void event::Shaker::Cleanup()
{
	for (uint32 i = 0; i < ResourceCount; ++i)
	{
		Resources[i].Cleanup();
	}

	Clear();
}

void event::Shaker::Clear()
{
	CmdQueue.Clear();
	Flags.Clear();
	ActiveResource = nullptr;
}

void event::Shaker::Tail()
{
	CmdQueue.Update();
}

void event::Shaker::Update(float InDeltaFrame, float InRenderDeltaFrame)
{
	for (uint32 i = 0; i < ResourceCount; ++i)
	{
		Resources[i].Update();
	}

	if (not Flags.Test(event::ShakerFlag_Play))
	{
		return;
	}

	if (Flags.Test(event::ShakerFlag_Life))
	{
		Life -= InDeltaFrame;

		if (Life < 0.0f)
		{
			Stop();

			return;
		}
	}

	if (event::RchaCamera* Animation = ActiveResource->GetAnimation())
	{
		ElapsedFrame += InRenderDeltaFrame;

		while (ElapsedFrame >= Animation->GetFrameCount())
		{
			ElapsedFrame -= Animation->GetFrameCount();
		}

		mm::Vec3 Position = Animation->GetPosition(ElapsedFrame);
		mm::Vec3 Rotation = Animation->GetRotation(ElapsedFrame);
		float Alpha = GetAlpha();

		event::CmdParams CmdParams;

		CmdParams.Args[0].SetFloat(Position.X * Alpha);
		CmdParams.Args[1].SetFloat(Position.Y * Alpha);
		CmdParams.Args[2].SetFloat(Position.Z * Alpha);
		CmdParams.Args[3].SetFloat(Rotation.X * Alpha);
		CmdParams.Args[4].SetFloat(Rotation.Y * Alpha);
		CmdParams.Args[5].SetFloat(Rotation.Z * Alpha);

		CmdQueue.Add(&CmdUpdate, CmdParams);
	}

	Elapsed = mm::Math::Min(Elapsed + InDeltaFrame, 99999.0f);
}

void event::Shaker::Play(uint32 InIndex, float InDuration, float InBlendInDuration, float InBlendOutDuration)
{
	Elapsed = 0.0f;
	ElapsedFrame = 0.0f;
	Life = InDuration;
	BlendInDuration = InBlendInDuration;
	BlendOutDuration = InBlendOutDuration;
	Flags.Set(event::ShakerFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Set(event::ShakerFlag_Life);
	}

	ActiveResource = &Resources[InIndex];
}

void event::Shaker::Stop()
{
	Flags.Clear();
}

uint32 event::Shaker::Register(const char* InPath)
{
	for (uint32 i = 0; i < mm::CountOf(Resources); ++i)
	{
		if (mm::String::Equals(Resources[i].GetPath(), InPath))
		{
			return i;
		}
	}

	uint32 Index = ResourceCount;

	ResourceCount++;

	Resources[Index].Setup(InPath);

	return Index;
}

float event::Shaker::GetAlpha() const
{
	if (BlendOutDuration > 0.0f and Flags.Test(event::ShakerFlag_Life))
	{
		if (Life <= BlendOutDuration)
		{
			return mm::Math::Max(Life - 1.0f, 0.0f) / BlendOutDuration;
		}
	}

	if (BlendInDuration > 0.0f and Elapsed < BlendInDuration)
	{
		return Elapsed / BlendInDuration;
	}

	return 1.0f;
}

bool event::Shaker::IsPlay() const
{
	return Flags.Test(event::ShakerFlag_Play);
}
