#include "ScriptPluginVolume.h"

#include "VolumeManager.h"

#include "vm/Script.h"

static void ChangeBgmCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_Bgm, Volume, Duration);
}

static void ChangeFieldCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_Field, Volume, Duration);
}

static void ChangeGimmickCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_Gimmick, Volume, Duration);
}

static void ChangeEnvCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_Env, Volume, Duration);
}

static void ChangeWeatherCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_Weather, Volume, Duration);
}

static void ChangeEventSeCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_EventSe, Volume, Duration);
}

static void ChangeEventCutsceneCategory(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::VolumeManager::Get().ChangeCategoryVolume(event::VolumeCategory_EventCutscene, Volume, Duration);
}

static void ResetBgmCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_Bgm, Duration);
}

static void ResetFieldCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_Field, Duration);
}

static void ResetGimmickCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_Gimmick, Duration);
}

static void ResetEnvCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_Env, Duration);
}

static void ResetWeatherCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_Weather, Duration);
}

static void ResetEventSeCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_EventSe, Duration);
}

static void ResetEventCutsceneCategory(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory_EventCutscene, Duration);
}

static vm::PluginFunction Functions[] =
{
	{ "changeBgmCategory", ChangeBgmCategory },
	{ "changeFldCategory", ChangeFieldCategory },
	{ "changeGmkCategory", ChangeGimmickCategory },
	{ "changeEnvCategory", ChangeEnvCategory },
	{ "changeWeaCategory", ChangeWeatherCategory },
	{ "changeEvtSeCategory", ChangeEventSeCategory },
	{ "changeEvtCsCategory", ChangeEventCutsceneCategory },
	{ "resetBgmCategory", ResetBgmCategory },
	{ "resetFldCategory", ResetFieldCategory },
	{ "resetGmkCategory", ResetGimmickCategory },
	{ "resetEnvCategory", ResetEnvCategory },
	{ "resetWeaCategory", ResetWeatherCategory },
	{ "resetEvtSeCategory", ResetEventSeCategory },
	{ "resetEvtCsCategory", ResetEventCutsceneCategory },
	{ nullptr, nullptr },
};

void event::RegisterPluginVolume()
{
	vm::PluginRegister("evt_vol", Functions);
}
