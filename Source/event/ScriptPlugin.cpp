#include "ScriptPlugin.h"

#include "FrameManager.h"
#include "Manager.h"

#include "vm/Script.h"

static void Init(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);

	if (not event::Manager::Get().Init(Name))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void SetupScene(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);

	if (not event::Manager::Get().SetupScene(Name))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void SetupSceneEnd(vm::Thread* InThread)
{
	if (not event::Manager::Get().SetupSceneEnd())
	{
		return vm::WaitModeSet(InThread);
	}
}

static void StartScene(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	int32 PageCount = vm::ArgIntOptGet(InThread, 2, 1);

	if (not event::Manager::Get().StartScene(Name, PageCount))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void StartPage(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	int32 MaxFrame = vm::ArgIntOptGet(InThread, 2, 1);
	int32 Index = vm::ArgIntOptGet(InThread, 3, 1);

	if (not event::Manager::Get().StartPage(Name, Index, MaxFrame))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void EndScene(vm::Thread* InThread)
{
	if (not event::Manager::Get().EndScene())
	{
		return vm::WaitModeSet(InThread);
	}
}

static void End(vm::Thread* InThread)
{
	if (not event::Manager::Get().End())
	{
		return vm::WaitModeSet(InThread);
	}
}

static void Wait(vm::Thread* InThread)
{
	int32 Frame = vm::ArgIntGet(InThread, 1);

	event::FrameManager::Get().SetSkipAbleFrame(Frame);

	if (event::FrameManager::Get().GetFrame() < Frame and event::FrameManager::Get().GetFrame() < event::FrameManager::Get().GetMaxFrame())
	{
		return vm::WaitModeSet(InThread);
	}
}

static void Print(vm::Thread* InThread)
{
	const char* Text = vm::ArgStringGet(InThread, 1);

	mm::Log::Debug("ScriptPlugin", Text);
}

static void BeginJP(vm::Thread* InThread)
{
	event::Manager::Get().SetLanguageMode(event::LanguageMode_Japanese);
}

static void EndJP(vm::Thread* InThread)
{
	event::Manager::Get().SetLanguageMode(event::LanguageMode_Any);
}

static void BeginUS(vm::Thread* InThread)
{
	event::Manager::Get().SetLanguageMode(event::LanguageMode_English);
}

static void EndUS(vm::Thread* InThread)
{
	event::Manager::Get().SetLanguageMode(event::LanguageMode_Any);
}

static vm::PluginFunction Functions[] =
{
	{ "init", Init },
	{ "setupScene", SetupScene },
	{ "setupSceneEnd", SetupSceneEnd },
	{ "startScene", StartScene },
	{ "startPage", StartPage },
	{ "endScene", EndScene },
	{ "end", End },
	{ "wait", Wait },
	{ "print", Print },
	{ "beginJP", BeginJP },
	{ "endJP", EndJP },
	{ "beginUS", BeginUS },
	{ "endUS", EndUS },
	{ nullptr, nullptr },
};

void event::RegisterPlugin()
{
	vm::PluginRegister("evt", Functions);
}
