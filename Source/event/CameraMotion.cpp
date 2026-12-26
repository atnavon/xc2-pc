#include "CameraMotion.h"

#include "Extend.h"
#include "FrameManager.h"
#include "MotionStreamManager.h"
#include "ResourceManager.h"
#include "SkipManager.h"

event::CameraMotion::CameraMotion(bool bInFocal, bool bInStream)
	: event::CameraBase(bInFocal)
{
	Flags.Set(event::CameraMotionFlag_Stream, bInStream);
}

event::CameraMotion::~CameraMotion()
{
	Stop();
}

void event::CameraMotion::Update(const event::FrameInfo& InFrameInfo)
{
	if (Flags.Test(event::CameraMotionFlag_Play))
	{
		Player.Update(InFrameInfo.RenderDeltaFrame);
	}

	if (Flags.Test(event::CameraMotionFlag_PlayEffect))
	{
		EffectPlayer.Update(InFrameInfo.RenderDeltaFrame);
	}
}

void event::CameraMotion::Play(const char* InPath, const mm::Vec3& InOffset)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Stop();

	const char* EvaPath = event::Extend::Eva(InPath);

	if (Flags.Test(event::CameraMotionFlag_Stream))
	{
		BinData = event::MotionStreamManager::Get().Address(EvaPath);
	}
	else
	{
		BinData = event::ResourceManager::Get().Address(EvaPath);
	}

	const char* EvaEffectPath = event::Extend::EffEva(mm::Str256::Replace(InPath, "event", "effect"));

	if (Flags.Test(event::CameraMotionFlag_Stream))
	{
		BinEffectData = event::MotionStreamManager::Get().Address(EvaEffectPath);
	}
	else
	{
		BinEffectData = event::ResourceManager::Get().Address(EvaEffectPath);
	}

	Player.Play(this, BinData, InOffset);
	Flags.Set(event::CameraMotionFlag_Play);

	if (BinEffectData)
	{
		EffectPlayer.Play(BinEffectData);
		Flags.Set(event::CameraMotionFlag_PlayEffect);
	}
}

void event::CameraMotion::Stop()
{
	Player.Stop();
	EffectPlayer.Stop();

	if (Flags.Test(event::CameraMotionFlag_Stream))
	{
		if (BinData)
		{
			event::MotionStreamManager::Get().Free(BinData);
		}

		if (BinEffectData)
		{
			event::MotionStreamManager::Get().Free(BinEffectData);
		}
	}

	BinData = nullptr;
	BinEffectData = nullptr;

	Flags.Clear(event::CameraMotionFlag_Play);
	Flags.Clear(event::CameraMotionFlag_PlayEffect);
}

bool event::CameraMotion::IsPlay() const
{
	return Flags.Test(event::CameraMotionFlag_Play);
}
