#include "SeObj.h"

#include "FrameManager.h"
#include "SkipManager.h"

#include "gf/GfInfo.h"
#include "gf/GfSoundManager.h"

event::SeObj::SeObj()
{
}

void event::SeObj::Clear()
{
	Stop();

	Pan = 0.0f;
	SoundName.Clear();
	Flags.Clear();
}

void event::SeObj::Update(const event::FrameInfo& InFrameInfo)
{
	if (not IsPlay() or IsEnd())
	{
		return;
	}

	if (not GfSoundManager::IsPlaying(SoundHandle))
	{
		Stop();

		Flags.Set(event::SeObjFlag_End);

		return;
	}

	Elapsed += InFrameInfo.RenderDeltaFrame;

	if (Flags.Test(event::SeObjFlag_VolumeAnim))
	{
		float DeltaTime;

		if (event::SkipManager::Get().IsSkip())
		{
			DeltaTime = 99999.0f;
		}
		else if (IsPause())
		{
			DeltaTime = 0.0f;
		}
		else
		{
			DeltaTime = ml::TimeToFrame(GfInfo::GetFrameTime());
		}

		VolumeAnim.Update(DeltaTime);

		Volume = mm::Math::Sat(VolumeAnim.GetValue());

		GfSoundManager::SetVolume(SoundHandle, Volume, 0.0f);

		if (not VolumeAnim.IsActive())
		{
			Flags.Clear(event::SeObjFlag_VolumeAnim);
		}
	}

	if (Flags.Test(event::SeObjFlag_FadeIn))
	{
		float FadeAlpha = mm::Math::Min(Elapsed / FadeIn, 1.0f);

		GfSoundManager::SetVolume(SoundHandle, mm::Math::Sat(Volume * FadeAlpha), 0.0f);

		if (Elapsed >= FadeIn)
		{
			Flags.Clear(event::SeObjFlag_FadeIn);
		}
	}

	if (Flags.Test(event::SeObjFlag_FadeOut))
	{
		float FadeAlpha = mm::Math::Max(Life / FadeOut, 0.0f);

		if (FadeAlpha < 1.0f)
		{
			GfSoundManager::SetVolume(SoundHandle, mm::Math::Sat(Volume * FadeAlpha), 0.0f);
		}
	}

	if (Flags.Test(event::SeObjFlag_PanAnim))
	{
		float DeltaTime;

		if (event::SkipManager::Get().IsSkip())
		{
			DeltaTime = 99999.0f;
		}
		else if (IsPause())
		{
			DeltaTime = 0.0f;
		}
		else
		{
			DeltaTime = ml::TimeToFrame(GfInfo::GetFrameTime());
		}

		PanAnim.Update(DeltaTime);

		Pan = PanAnim.GetValue();

		GfSoundManager::SetPan(SoundHandle, Pan, 0.0f);

		if (not PanAnim.IsActive())
		{
			Flags.Clear(event::SeObjFlag_PanAnim);
		}
	}

	if (Flags.Test(event::SeObjFlag_Life))
	{
		Life -= InFrameInfo.RenderDeltaFrame;

		if (Life < 0.0f)
		{
			Stop();

			Flags.Clear(event::SeObjFlag_Life);
			Flags.Set(event::SeObjFlag_End);

			return;
		}
	}
}

void event::SeObj::Play(const char* InSoundName, float InDuration, float InFadeIn, float InFadeOut, float InVolume)
{
	InVolume = mm::Math::Sat(InVolume);

	if (not IsPlay() or not mm::String::Equals(SoundName, InSoundName))
	{
		Clear();

		SoundHandle = GfSoundManager::PlaySe(InSoundName, fw::SoundCategory_EventSe);
	}

	Flags.Set(event::SeObjFlag_Play);

	if (InDuration > 0.0f)
	{
		Flags.Set(event::SeObjFlag_Life);
	}
	else
	{
		Flags.Clear(event::SeObjFlag_Life);
	}

	if (InFadeIn > 0.0f)
	{
		Flags.Set(event::SeObjFlag_FadeIn);
	}
	else
	{
		Flags.Clear(event::SeObjFlag_FadeIn);
	}

	if (InDuration > 0.0f and InFadeOut > 0.0f)
	{
		Flags.Set(event::SeObjFlag_FadeOut);
	}
	else
	{
		Flags.Clear(event::SeObjFlag_FadeOut);
	}

	SoundName = InSoundName;
	Elapsed = 0.0f;
	Life = InDuration;
	FadeIn = InFadeIn;
	FadeOut = InFadeOut;
	Volume = InVolume;
	Pan = 0.0f;

	GfSoundManager::SetVolume(SoundHandle, Volume, 0.0f);
}

void event::SeObj::Stop()
{
	if (SoundHandle)
	{
		GfSoundManager::Stop(SoundHandle, 0.0f);

		SoundHandle = GfSoundHandle();
	}
}

void event::SeObj::ChangePan(float InPan, float InDuration, event::Curve InCurve)
{
	if (not SoundHandle)
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InDuration = 0.0f;
	}

	if (InDuration > 0.0f)
	{
		PanAnim.Clear();
		PanAnim.Append(0.0f, Pan, event::Curve_LinearClamp);
		PanAnim.Append(InDuration, InPan, InCurve);

		Flags.Set(event::SeObjFlag_PanAnim);
		Flags.Set(event::SeObjFlag_Pan);
	}
	else
	{
		Pan = InPan;
		PanAnim.Clear();

		Flags.Clear(event::SeObjFlag_PanAnim);
		Flags.Set(event::SeObjFlag_Pan);

		GfSoundManager::SetPan(SoundHandle, Pan, 0.0f);
	}
}

void event::SeObj::ChangeVolume(float InVolume, float InDuration)
{
	if (not SoundHandle)
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InDuration = 0.0f;
	}

	InVolume = mm::Math::Sat(InVolume);

	if (InDuration > 0.0f)
	{
		VolumeAnim.Clear();
		VolumeAnim.Append(0.0f, Volume, event::Curve_LinearClamp);
		VolumeAnim.Append(InDuration, InVolume, event::Curve_Linear);

		Flags.Set(event::SeObjFlag_VolumeAnim);
	}
	else
	{
		Volume = InVolume;
		VolumeAnim.Clear();

		Flags.Clear(event::SeObjFlag_VolumeAnim);

		GfSoundManager::SetVolume(SoundHandle, Volume, 0.0f);
	}
}

bool event::SeObj::IsPlay() const
{
	return Flags.Test(event::SeObjFlag_Play);
}

bool event::SeObj::IsPause() const
{
	return Flags.Test(event::SeObjFlag_Pause);
}

bool event::SeObj::IsEnd() const
{
	return Flags.Test(event::SeObjFlag_End);
}
