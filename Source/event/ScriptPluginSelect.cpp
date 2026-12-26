#include "ScriptPluginSelect.h"

#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "SelectManager.h"

#include "vm/Script.h"

static event::SelectType SelectType;
static const char* SelectTextLabel;
static mm::InlineVector<const char*, 16> SelectItemLabels;

static void Begin(vm::Thread* InThread)
{
	int32 Type = vm::ArgIntGet(InThread, 1);

	SelectType = event::SelectType(Type);
	SelectTextLabel = nullptr;
	SelectItemLabels.Clear();
}

static void SetText(vm::Thread* InThread)
{
	SelectTextLabel = vm::ArgStringGet(InThread, 1);
}

static void SetItem(vm::Thread* InThread)
{
	const char* Label = vm::ArgStringGet(InThread, 1);

	SelectItemLabels.Add(Label);
}

static void Play(vm::Thread* InThread)
{
	event::Chara* TalkerChara = nullptr;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		TalkerChara = CharacterObject->GetCharacter();
	}

	if (not event::SelectManager::Get().Play(SelectType, SelectTextLabel, SelectItemLabels.GetData(), SelectItemLabels.GetSize(), TalkerChara))
	{
		return vm::WaitModeSet(InThread);
	}
}

static void GetResult(vm::Thread* InThread)
{
	int32 Result = event::SelectManager::Get().GetResult();

	vm::RetValPushInt(InThread, Result);
}

static vm::PluginFunction Functions[] =
{
	{ "begin", Begin },
	{ "setText", SetText },
	{ "setItem", SetItem },
	{ "play", Play },
	{ "getResult", GetResult },
	{ nullptr, nullptr },
};

void event::RegisterPluginSelect()
{
	vm::PluginRegister("evt_sel", Functions);
}
