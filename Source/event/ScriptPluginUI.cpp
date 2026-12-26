#include "ScriptPluginUI.h"

#include "UIManager.h"

#include "gf/GfManager.h"

#include "vm/Script.h"

static void OpenChapterTelop(vm::Thread* InThread)
{
	uint32 Chapter = vm::ArgIntGet(InThread, 1);

	event::UIManager::Get().OpenChapterTelop(Chapter);
}

static void OpenAvanTitle(vm::Thread* InThread)
{
	uint32 Chapter = vm::ArgIntGet(InThread, 1);

	event::UIManager::Get().OpenAvantTitle(Chapter);
}

static void CloseAvanTitle(vm::Thread* InThread)
{
	event::UIManager::Get().CloseAvantTitle(10);
}

static void OpenZoneTelop(vm::Thread* InThread)
{
	uint32 TextId = vm::ArgIntGet(InThread, 1);

	event::UIManager::Get().OpenZoneTelop(TextId);
}

static void OpenOpeningTelopCenter(vm::Thread* InThread)
{
	uint32 ImageIndex = vm::ArgIntGet(InThread, 1);

	event::UIManager::Get().OpenOpeningTelop(event::UIOpeningTelopType_Center, ImageIndex);
}

static void OpenOpeningTelopLeft(vm::Thread* InThread)
{
	uint32 ImageIndex = vm::ArgIntGet(InThread, 1);

	event::UIManager::Get().OpenOpeningTelop(event::UIOpeningTelopType_Left, ImageIndex);
}

static void OpenOpeningTelopRight(vm::Thread* InThread)
{
	uint32 ImageIndex = vm::ArgIntGet(InThread, 1);

	event::UIManager::Get().OpenOpeningTelop(event::UIOpeningTelopType_Right, ImageIndex);
}

static void CloseOpeningTelopCenter(vm::Thread* InThread)
{
	event::UIManager::Get().CloseOpeningTelop(event::UIOpeningTelopType_Center);
}

static void CloseOpeningTelopLeft(vm::Thread* InThread)
{
	event::UIManager::Get().CloseOpeningTelop(event::UIOpeningTelopType_Left);
}

static void CloseOpeningTelopRight(vm::Thread* InThread)
{
	event::UIManager::Get().CloseOpeningTelop(event::UIOpeningTelopType_Right);
}

static void StartStaffroll(vm::Thread* InThread)
{
	float Duration = vm::ArgFixedGet(InThread, 1);
	int32 Offset = vm::ArgIntGet(InThread, 2);

	event::UIManager::Get().StartStaffroll(Duration, Offset);
}

static void EndStaffroll(vm::Thread* InThread)
{
	event::UIManager::Get().EndStaffroll();
}

static void OpenPneumaNameSelect(vm::Thread* InThread)
{
	if (not GfManager::IsExecModeTheater())
	{
		if (not event::UIManager::Get().OpenPneumaNameSelect())
		{
			vm::WaitModeSet(InThread);
		}
	}
}

static void OpenMinigame(vm::Thread* InThread)
{
	if (not event::UIManager::Get().OpenMinigame())
	{
		vm::WaitModeSet(InThread);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "openChapTelop", OpenChapterTelop },
	{ "openAvanTitle", OpenAvanTitle },
	{ "closeAvanTitle", CloseAvanTitle },
	{ "openZoneTelop", OpenZoneTelop },
	{ "openOpeningTelopC", OpenOpeningTelopCenter },
	{ "openOpeningTelopLB", OpenOpeningTelopLeft },
	{ "openOpeningTelopRT", OpenOpeningTelopRight },
	{ "closeOpeningTelopC", CloseOpeningTelopCenter },
	{ "closeOpeningTelopLB", CloseOpeningTelopLeft },
	{ "closeOpeningTelopRT", CloseOpeningTelopRight },
	{ "startStaffroll", StartStaffroll },
	{ "endStaffroll", EndStaffroll },
	{ "openHomuraHikari", OpenPneumaNameSelect },
	{ "openMiniGame", OpenMinigame },
	{ nullptr, nullptr },
};

void event::RegisterPluginUI()
{
	vm::PluginRegister("evt_ui", Functions);
}
