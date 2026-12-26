#include "ScriptPluginMovie.h"

#include "FrameManager.h"
#include "MovieManager.h"
#include "SkipManager.h"

#include "vm/Script.h"

static void Preload(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::MovieManager::Get().Preload(Path, false);
}

static void PreloadObj(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::MovieManager::Get().Preload(Path, true);
}

static void Play(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	if (not event::MovieManager::Get().IsScriptLoad())
	{
		if (not event::SkipManager::Get().IsSkip() and not event::MovieManager::Get().IsLoaded(Path, false))
		{
			event::FrameManager::Get().Pause(event::FramePauseType_Movie, true);
			event::MovieManager::Get().SetPersistScreen(true);
			event::MovieManager::Get().SetScriptLoad(true);

			return vm::WaitModeSet(InThread);
		}
	}

	event::MovieManager::Get().Preload(Path, false);

	if (event::MovieManager::Get().IsLoading())
	{
		event::FrameManager::Get().Pause(event::FramePauseType_Movie, true);
		event::MovieManager::Get().SetPersistScreen(true);

		return vm::WaitModeSet(InThread);
	}

	event::MovieManager::Get().Play(Path, false, true);
	event::FrameManager::Get().Pause(event::FramePauseType_Movie, false);
	event::MovieManager::Get().SetPersistScreen(false);
	event::MovieManager::Get().SetScriptLoad(false);
}

static void PlayObj(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	if (not event::MovieManager::Get().IsScriptLoad())
	{
		if (not event::SkipManager::Get().IsSkip() and not event::MovieManager::Get().IsLoaded(Path, true))
		{
			event::FrameManager::Get().Pause(event::FramePauseType_Movie, true);
			event::MovieManager::Get().SetPersistScreen(true);
			event::MovieManager::Get().SetScriptLoad(true);

			return vm::WaitModeSet(InThread);
		}
	}

	event::MovieManager::Get().Preload(Path, true);

	if (event::MovieManager::Get().IsLoading())
	{
		event::FrameManager::Get().Pause(event::FramePauseType_Movie, true);
		event::MovieManager::Get().SetPersistScreen(true);

		return vm::WaitModeSet(InThread);
	}

	event::MovieManager::Get().Play(Path, true, true);
	event::FrameManager::Get().Pause(event::FramePauseType_Movie, false);
	event::MovieManager::Get().SetPersistScreen(false);
	event::MovieManager::Get().SetScriptLoad(false);
}

static vm::PluginFunction Functions[] =
{
	{ "preload", Preload },
	{ "preloadObj", PreloadObj },
	{ "play", Play },
	{ "playObj", PlayObj },
	{ nullptr, nullptr },
};

void event::RegisterPluginMovie()
{
	vm::PluginRegister("evt_movie", Functions);
}
