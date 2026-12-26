#include "ScriptPluginEx.h"

#include "UIManager.h"

#include "mm/InlineVector.h"

#include "vm/Script.h"

static const char* Label;
static const char* CancelLabel;
static uint32 Crystal;
static mm::InlineVector<uint32, 3> SelectAmounts;
static mm::InlineVector<const char*, 3> SelectLabels;
static mm::InlineVector<uint32, 3> SelectAddItemIds;

static void Begin(vm::Thread* InThread)
{
	Label = nullptr;
	Crystal = 0;
	SelectAmounts.Clear();
	SelectLabels.Clear();
	SelectAddItemIds.Clear();
	CancelLabel = nullptr;
}

static void SetText(vm::Thread* InThread)
{
	Label = vm::ArgStringGet(InThread, 1);
}

static void SetCrystal(vm::Thread* InThread)
{
	Crystal = vm::ArgIntGet(InThread, 1);
}

static void SetExp(vm::Thread* InThread)
{
	uint32 Amount = vm::ArgIntGet(InThread, 1);

	SelectAmounts.Add(Amount);
}

static void SetSelect(vm::Thread* InThread)
{
	const char* Label = vm::ArgStringGet(InThread, 1);

	SelectLabels.Add(Label);
}

static void SetItem(vm::Thread* InThread)
{
	uint32 AddItemId = vm::ArgIntGet(InThread, 1);

	SelectAddItemIds.Add(AddItemId);
}

static void SetCancel(vm::Thread* InThread)
{
	CancelLabel = vm::ArgStringGet(InThread, 1);
}

static void Play(vm::Thread* InThread)
{
	if (not event::UIManager::Get().OpenExpSelect(Label, CancelLabel, Crystal, SelectAmounts, SelectLabels, SelectAddItemIds))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void GetResult(vm::Thread* InThread)
{
	int32 Result = event::UIManager::Get().GetExpSelectResult();

	vm::RetValPushInt(InThread, Result);
}

static vm::PluginFunction Functions[] =
{
	{ "begin", Begin },
	{ "setText", SetText },
	{ "setEther", SetCrystal },
	{ "setExp", SetExp },
	{ "setSelect", SetSelect },
	{ "setItem", SetItem },
	{ "setCancel", SetCancel },
	{ "play", Play },
	{ "getResult", GetResult },
	{ nullptr, nullptr },
};

void event::RegisterPluginEx()
{
	vm::PluginRegister("evt_ex", Functions);
}
