#include "ScriptPluginPay.h"

#include "UIManager.h"

#include "mm/InlineVector.h"

#include "vm/Script.h"

static const char* Label;
static const char* CancelLabel;
static mm::InlineVector<uint32, 3> SelectAmounts;
static mm::InlineVector<const char*, 3> SelectLabels;

static void Begin(vm::Thread* InThread)
{
	Label = nullptr;
	SelectAmounts.Clear();
	SelectLabels.Clear();
	CancelLabel = nullptr;
}

static void SetText(vm::Thread* InThread)
{
	Label = vm::ArgStringGet(InThread, 1);
}

static void SetMoney(vm::Thread* InThread)
{
	uint32 Amount = vm::ArgIntGet(InThread, 1);

	SelectAmounts.Add(Amount);
}

static void SetSelect(vm::Thread* InThread)
{
	const char* Label = vm::ArgStringGet(InThread, 1);

	SelectLabels.Add(Label);
}

static void SetCancel(vm::Thread* InThread)
{
	CancelLabel = vm::ArgStringGet(InThread, 1);
}

static void Play(vm::Thread* InThread)
{
	if (not event::UIManager::Get().OpenMoneySelect(Label, CancelLabel, SelectAmounts, SelectLabels))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void GetResult(vm::Thread* InThread)
{
	int32 Result = event::UIManager::Get().GetMoneySelectResult();

	vm::RetValPushInt(InThread, Result);
}

static vm::PluginFunction Functions[] =
{
	{ "begin", Begin },
	{ "setText", SetText },
	{ "setMoney", SetMoney },
	{ "setSelect", SetSelect },
	{ "setCancel", SetCancel },
	{ "play", Play },
	{ "getResult", GetResult },
	{ nullptr, nullptr },
};

void event::RegisterPluginPay()
{
	vm::PluginRegister("evt_pay", Functions);
}
