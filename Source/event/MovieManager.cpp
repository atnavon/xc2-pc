#include "MovieManager.h"

#include "Extend.h"
#include "Manager.h"
#include "SkipManager.h"
#include "StatusManager.h"

#include "gf/GfMenuManager.h"
#include "gf/GfMovieManager.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::MovieManager::MovieManager()
{
}

event::MovieManager::~MovieManager()
{
}

void event::MovieManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_UpdateAlways:
		{
			Update();

			break;
		}
	}
}

void event::MovieManager::Clear()
{
	Close();
	SetPersistScreen(false);
}

void event::MovieManager::Update()
{
	if (Flags.TestAll(event::MovieManagerFlag_Play, event::MovieManagerFlag_AutoStop))
	{
		if (not GfMovieManager::IsPlaying())
		{
			Stop();
		}
	}

	if (Flags.Test(event::MovieManagerFlag_Disp))
	{
		--DispFrameCounter;

		if (DispFrameCounter <= 0)
		{
			Flags.Clear(event::MovieManagerFlag_Disp);
		}
	}

	if (Flags.Test(event::MovieManagerFlag_Stop))
	{
		--StopFrameCounter;

		if (StopFrameCounter <= 0)
		{
			Close();
		}
	}
}

void event::MovieManager::Preload(const char* InPath, bool bInOffscreen)
{
	if (event::SkipManager::Get().IsSkip())
	{
		Clear();

		return;
	}

	if (not Flags.Test(event::MovieManagerFlag_Preload) or not IsSame(PreloadPath, InPath) or bPreloadOffscreen != bInOffscreen)
	{
		GfMovieManager::Stop();
		GfMovieManager::Close();
		GfMovieManager::Open(bInOffscreen);

		if (not GfMovieManager::Load(event::Extend::Webm(InPath)))
		{
			GfMovieManager::Close();

			return;
		}

		Flags.Clear(event::MovieManagerFlag_Stop);
		Flags.Set(event::MovieManagerFlag_Open);
		Flags.Set(event::MovieManagerFlag_Preload);
		PreloadPath = InPath;
		bPreloadOffscreen = bInOffscreen;
	}
}

void event::MovieManager::PreloadAuto(const char* InName, bool bInOffscreen)
{
	mm::Str256 Path;

	MakePath(Path, InName);
	Preload(Path, bInOffscreen);
}

void event::MovieManager::Play(const char* InPath, bool bInOffscreen, bool bInAutoStop)
{
	if (event::SkipManager::Get().IsSkip())
	{
		Clear();

		return;
	}

	if (not Flags.Test(event::MovieManagerFlag_Preload) or not IsSame(PreloadPath, InPath) or bPreloadOffscreen != bInOffscreen)
	{
		GfMovieManager::Stop();
		GfMovieManager::Close();
		GfMovieManager::Open(bInOffscreen);

		if (not GfMovieManager::Load(event::Extend::Webm(InPath)))
		{
			GfMovieManager::Close();

			return;
		}

		GfMovieManager::Play();

		Path = InPath;
	}
	else
	{
		GfMovieManager::Play();

		Path = InPath;
		Flags.Clear(event::MovieManagerFlag_Preload);
		PreloadPath.Clear();
		bPreloadOffscreen = false;
	}

	Flags.Clear(event::MovieManagerFlag_Disp);
	Flags.Clear(event::MovieManagerFlag_Stop);
	Flags.Set(event::MovieManagerFlag_Open);
	Flags.Set(event::MovieManagerFlag_Play);

	if (bInAutoStop)
	{
		Flags.Set(event::MovieManagerFlag_AutoStop);
	}
	else
	{
		Flags.Clear(event::MovieManagerFlag_AutoStop);
	}

	if (not bInOffscreen)
	{
		DispFrameCounter = 1;
		Flags.Set(event::MovieManagerFlag_Disp);
	}
}

void event::MovieManager::PlayAuto(const char* InName, bool bInOffscreen, bool bInAutoStop)
{
	mm::Str256 Path;

	MakePath(Path, InName);
	Play(Path, bInOffscreen, bInAutoStop);
}

void event::MovieManager::Pause(bool bInPause)
{
	if (Flags.Test(event::MovieManagerFlag_Play))
	{
		if (bInPause)
		{
			if (not GfMovieManager::IsPause())
			{
				GfMovieManager::Pause();
			}
		}
		else
		{
			if (GfMovieManager::IsPause())
			{
				GfMovieManager::Play();
			}
		}
	}
}

void event::MovieManager::Stop()
{
	if (Flags.Test(event::MovieManagerFlag_Preload) or Flags.Test(event::MovieManagerFlag_Play))
	{
		StopFrameCounter = 2;
		Flags.Clear(event::MovieManagerFlag_Preload);
		Flags.Clear(event::MovieManagerFlag_Play);
		Flags.Clear(event::MovieManagerFlag_Disp);
		Flags.Set(event::MovieManagerFlag_Stop);
	}
}

void event::MovieManager::Close()
{
	Stop();

	if (Flags.Test(event::MovieManagerFlag_Open))
	{
		GfMovieManager::Stop();
		GfMovieManager::Close();
	}

	Flags.Clear(event::MovieManagerFlag_Open);
	Flags.Clear(event::MovieManagerFlag_Stop);
}

void event::MovieManager::MakePath(mm::Str256& OutPath, const char* InName) const
{
	mm::Str256 Name = InName;

	static constexpr const char* CategoryPrefixes[] =
	{
		"bf",
		"qst",
		"fev",
		"deb",
	};

	for (uint32 i = 0; i < mm::CountOf(CategoryPrefixes); ++i)
	{
		Name.RemoveSingle(CategoryPrefixes[i]);
	}

	OutPath = mm::Str256::Format("/stream/movie/mv%s", Name);

	if (mm::String::Equals(InName, "bf10480100"))
	{
		if (event::StatusManager::Get().IsPneumaNameHikari())
		{
			OutPath.Append("_s");
		}
		else
		{
			OutPath.Append("_h");
		}

		if (GfMenuManager::IsRegionUS())
		{
			OutPath.Append("_us");
		}
	}
}

void event::MovieManager::SetPersistScreen(bool bInEnable)
{
	if (bInEnable)
	{
		if (not Flags.Test(event::MovieManagerFlag_PersistScreen))
		{
			ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

			SystemAcc.SetPersistImage(true);

			Flags.Set(event::MovieManagerFlag_PersistScreen);
		}
	}
	else
	{
		if (Flags.Test(event::MovieManagerFlag_PersistScreen))
		{
			ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

			SystemAcc.SetPersistImage(false);

			Flags.Clear(event::MovieManagerFlag_PersistScreen);
		}
	}
}

void event::MovieManager::SetScriptLoad(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::MovieManagerFlag_ScriptLoad);
	}
	else
	{
		Flags.Clear(event::MovieManagerFlag_ScriptLoad);
	}
}

bool event::MovieManager::IsLoaded(const char* InPath, bool bInOffscreen) const
{
	if (not Flags.Test(event::MovieManagerFlag_Preload))
	{
		return false;
	}

	if (not PreloadPath.Equals(InPath))
	{
		return false;
	}

	if (bPreloadOffscreen != bInOffscreen)
	{
		return false;
	}

	if (not GfMovieManager::IsStandby())
	{
		return false;
	}

	return true;
}

bool event::MovieManager::IsLoadedAuto(const char* InName, bool bInOffscreen) const
{
	mm::Str256 Path;

	MakePath(Path, InName);

	return IsLoaded(Path, bInOffscreen);
}

bool event::MovieManager::IsSame(const char* InPath1, const char* InPath2) const
{
	mm::Str256 Path1;
	mm::Str256 Path2;

	if (not mm::String::StartsWith(InPath1, '/'))
	{
		Path1.Append('/');
		Path1.Append(InPath1);

		InPath1 = Path1;
	}

	if (not mm::String::StartsWith(InPath2, '/'))
	{
		Path2.Append('/');
		Path2.Append(InPath2);

		InPath2 = Path2;
	}

	return mm::String::Equals(InPath1, InPath2);
}

bool event::MovieManager::IsLoading() const
{
	if (not Flags.Test(event::MovieManagerFlag_Preload))
	{
		return false;
	}

	if (GfMovieManager::IsStandby())
	{
		return false;
	}

	return true;
}

bool event::MovieManager::IsPlay() const
{
	return Flags.Test(event::MovieManagerFlag_Play);
}

bool event::MovieManager::IsPersistScreen() const
{
	return Flags.Test(event::MovieManagerFlag_PersistScreen);
}

bool event::MovieManager::IsScriptLoad() const
{
	return Flags.Test(event::MovieManagerFlag_ScriptLoad);
}
