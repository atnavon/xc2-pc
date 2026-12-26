#include "Manager.h"

#include "AnimationManager.h"
#include "ColorLibrary.h"
#include "ControlManager.h"
#include "EventManager.h"
#include "FontManager.h"
#include "InputManager.h"
#include "IUpdateCallback.h"
#include "MotionLibrary.h"
#include "ObjFactory.h"
#include "ObjList.h"
#include "ParticleManager.h"
#include "StreamManager.h"
#include "TagParser.h"
#include "TextManager.h"
#include "TimerManager.h"
#include "UIOLibrary.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "layer/AccManager.h"

#include "mm/InlineString.h"

ui::Manager::Manager(mm::MemHandle InMemHandle, ui::IPadRead* InPadRead)
{
	PadRead = InPadRead;

	ui::Util::InitializeMemory(InMemHandle);

	mm::New<ui::FontManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::TextManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::ObjFactory>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::EventManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::InputManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::ControlManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::TimerManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::AnimationManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::ColorLibrary>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::MotionLibrary>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::UIOLibrary>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::StreamManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::ParticleManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<ui::TagParser>(MM_TAG_ALLOC(fw::Mem_Proc));

	ResetData();

	for (uint32 i = 0; i < ui::GroupType_COUNT; ++i)
	{
		Groups[i].Initialize(mm::OneOf(i, ui::GroupType_Field, ui::GroupType_Dialog) ? 32 : 4);
		Groups[i].Suspend(false);
	}
}

ui::Manager::~Manager()
{
	for (uint32 i = 0; i < ui::GroupType_COUNT; ++i)
	{
		Groups[i].Finalize();
	}

	mm::Delete(fw::Mem_Proc, ui::TagParser::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::ParticleManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::StreamManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::ColorLibrary::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::AnimationManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::TimerManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::InputManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::ControlManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::MotionLibrary::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::UIOLibrary::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::EventManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::ObjFactory::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::TextManager::GetPtr());
	mm::Delete(fw::Mem_Proc, ui::FontManager::GetPtr());
}

void ui::Manager::Update(float InDeltaTime)
{
	layer::AccManager ManagerAcc;

	ManagerAcc.SetFrameRate(1.0f / InDeltaTime);

	ui::FontManager::Get().Update();

	if (ui::FontManager::Get().IsLoading())
	{
		return;
	}

	ui::ObjFactory::Get().Update();
	ui::MotionLibrary::Get().Update();
	ui::InputManager::Get().Update();
	ui::UIOLibrary::Get().Update();
	ui::TimerManager::Get().Update(InDeltaTime);
	ui::StreamManager::Get().Update();
	ui::AnimationManager::Get().Update();
	ui::EventManager::Get().Update(InDeltaTime);
	ui::ControlManager::Get().Update(InDeltaTime);
	ui::ParticleManager::Get().Update(InDeltaTime);

	if (UpdateCallback)
	{
		UpdateCallback->IUpdateCallback_BeginUpdate(InDeltaTime);
	}

	for (uint32 i = 0; i < ui::GroupType_COUNT; ++i)
	{
		Groups[i].Update();
	}

	if (UpdateCallback)
	{
		UpdateCallback->IUpdateCallback_EndUpdate(InDeltaTime);
	}

	if (not ui::ObjFactory::Get().IsLoading())
	{
		for (auto Iter = ActiveLayers.Iter(); Iter; ++Iter)
		{
			const ui::ActiveLayer& ActiveLayer = *Iter;

			if (not Groups[ActiveLayer.GroupType].IsActiveLayer(ActiveLayer.LayerId))
			{
				ui::EventManager::Get().PushGameEvent(ui::GameEvent_LayerTerm(ActiveLayer.LayerId), ui::ObjHandle());

				Iter.RemoveCurrent();
			}
		}
	}

	if (UpdateCallback)
	{
		UpdateCallback->IUpdateCallback_BeginApply();
	}

	for (uint32 i = 0; i < ui::GroupType_COUNT; ++i)
	{
		Groups[i].Apply();
	}

	if (UpdateCallback)
	{
		UpdateCallback->IUpdateCallback_EndApply();
	}
}

void ui::Manager::Terminate()
{
	for (uint32 i = 0; i < ui::GroupType_COUNT; ++i)
	{
		Groups[i].TerminateAll(true);
	}
}

void ui::Manager::SetGameEventListener(ui::IGameEventListener* InListener)
{
	ui::EventManager::Get().SetGameEventListener(InListener);
}

void ui::Manager::SetUpdateCallback(ui::IUpdateCallback* InCallback)
{
	UpdateCallback = InCallback;
}

void ui::Manager::ResetData()
{
	ui::Util::InitializeBdat();

	ui::ColorLibrary& ColorLibrary = ui::ColorLibrary::Get();

	ColorLibrary.Clear();

	if (const bdat::Sheet* Sheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ColorList))
	{
		for (uint32 IterColorId : Sheet)
		{
			if (const char* Name = mm::String::NullIfEmpty(Sheet->GetString("name", IterColorId)))
			{
				mm::Col3 Value;

				Value.R = Sheet->GetUInt8("col_r", IterColorId) / 255.0f;
				Value.G = Sheet->GetUInt8("col_g", IterColorId) / 255.0f;
				Value.B = Sheet->GetUInt8("col_b", IterColorId) / 255.0f;

				ColorLibrary.Add(Name, Value);
			}
		}
	}

	ui::MotionLibrary& MotionLibrary = ui::MotionLibrary::Get();

	MotionLibrary.Clear();

	if (const bdat::Sheet* Sheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResMotion))
	{
		for (uint32 IterMotionId : Sheet)
		{
			const char* Name = Sheet->GetString("file", IterMotionId);

			MotionLibrary.Add(Name);
		}
	}

	ui::UIOLibrary& UIOLibrary = ui::UIOLibrary::Get();

	UIOLibrary.Clear();

	if (const bdat::Sheet* Sheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResUio))
	{
		for (uint32 IterUioId : Sheet)
		{
			const char* Name = Sheet->GetString("file", IterUioId);

			UIOLibrary.Add(Name);
		}
	}
}

void ui::Manager::ClearPreload()
{
	ui::ObjFactory::Get().ClearPreloadResources();
}

void ui::Manager::SetGroupDisp(ui::GroupType InType, bool bInDisp)
{
	Groups[InType].SetDisp(bInDisp);
}

void ui::Manager::PreloadLayer(uint32 InLayerId)
{
	int32 ExpansionIndex = InLayerId / 100;

	if (not ui::Util::IsEnableExpansion(ExpansionIndex))
	{
		return;
	}

	return PreloadLayerEx(InLayerId, ui::Util::GetLayerBdatSheet(ExpansionIndex));
}

void ui::Manager::PreloadLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet)
{
	uint32 SheetCount = mm::Math::Max(InPropertySheet->GetPropertyCount() - 1, 0) / 2;

	for (uint32 i = 0; i < SheetCount; ++i)
	{
		if (const bdat::Property* NameProperty = InPropertySheet->GetProperty(mm::Str32::Format("sheet%02d", i + 1)))
		{
			if (const char* SheetFileName = mm::String::NullIfEmpty(InPropertySheet->GetString(NameProperty, InLayerId)))
			{
				ui::ObjFactory::Get().AddPreloadResource(ui::ObjBuildInfoType_UIO, SheetFileName);
			}
		}
	}
}

bool ui::Manager::CreateLayer(uint32 InLayerId)
{
	uint32 ExpansionIndex = InLayerId / 100;

	if (not ui::Util::IsEnableExpansion(ExpansionIndex))
	{
		return false;
	}

	return CreateLayerEx(InLayerId, ui::Util::GetLayerBdatSheet(ExpansionIndex), false);
}

bool ui::Manager::CreateLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet, bool bInReopen)
{
	if (not InPropertySheet)
	{
		return false;
	}

	bool bNew = true;

	for (const ui::ActiveLayer& ActiveLayer : ActiveLayers)
	{
		if (ActiveLayer.LayerId == InLayerId)
		{
			bNew = false;

			break;
		}
	}

	if (not bNew and not bInReopen)
	{
		return false;
	}

	ui::GroupType GroupType = ui::GroupType(InPropertySheet->GetUInt8("group", InLayerId));
	ui::Group& Group = Groups[GroupType];
	uint32 SheetCount = mm::Math::Max(InPropertySheet->GetPropertyCount() - 1, 0) / 2;

	for (uint32 i = 0; i < SheetCount; ++i)
	{
		if (const bdat::Property* NameProperty = InPropertySheet->GetProperty(mm::Str32::Format("sheet%02d", i + 1)))
		{
			if (const char* SheetFileName = mm::String::NullIfEmpty(InPropertySheet->GetString(NameProperty, InLayerId)))
			{
				if (const bdat::Property* PriorityProperty = InPropertySheet->GetProperty(mm::Str32::Format("prio%02d", i + 1)))
				{
					if (uint8 Priority = InPropertySheet->GetUInt8(PriorityProperty, InLayerId))
					{
						if (not Group.SearchObj(SheetFileName) or Group.IsTerminating(SheetFileName))
						{
							ui::ObjBuildParams BuildParams;

							BuildParams.Priority = Priority - 1;
							BuildParams.GroupType = GroupType;
							BuildParams.LayerId = InLayerId;
							BuildParams.InfoType = ui::ObjBuildInfoType_UIO;
							BuildParams.Name = SheetFileName;
							BuildParams.Group = &Groups[GroupType];

							ui::ObjFactory::Get().AddBuild(BuildParams);
						}
					}
				}
			}
		}
	}

	if (bNew)
	{
		ui::ActiveLayer& ActiveLayer = ActiveLayers.Add();

		ActiveLayer.GroupType = GroupType;
		ActiveLayer.LayerId = InLayerId;
	}

	return true;
}

void ui::Manager::TerminateLayer(uint32 InLayerId, bool bInRelease)
{
	uint32 ExpansionIndex = InLayerId / 100;

	if (not ui::Util::IsEnableExpansion(ExpansionIndex))
	{
		return;
	}

	TerminateLayerEx(InLayerId, ui::Util::GetLayerBdatSheet(ExpansionIndex), bInRelease);
}

void ui::Manager::TerminateLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet, bool bInRelease)
{
	if (not InPropertySheet)
	{
		return;
	}

	for (const ui::ActiveLayer& ActiveLayer : ActiveLayers)
	{
		if (ActiveLayer.LayerId == InLayerId)
		{
			ui::GroupType GroupType = ui::GroupType(InPropertySheet->GetUInt8("group", InLayerId));
			ui::Group& Group = Groups[GroupType];
			uint32 SheetCount = mm::Math::Max(InPropertySheet->GetPropertyCount() - 1, 0) / 2;

			for (uint32 i = 0; i < SheetCount; ++i)
			{
				if (const bdat::Property* NameProperty = InPropertySheet->GetProperty(mm::Str32::Format("sheet%02d", i + 1)))
				{
					if (const char* SheetFileName = mm::String::NullIfEmpty(InPropertySheet->GetString(NameProperty, InLayerId)))
					{
						if (Group.IsAssignedLayer(SheetFileName, InLayerId))
						{
							Group.TerminateObj(SheetFileName, bInRelease);
						}
					}
				}
			}

			return;
		}
	}
}

void ui::Manager::ReleaseLayer(uint32 InLayerId)
{
	uint32 ExpansionIndex = InLayerId / 100;

	if (not ui::Util::IsEnableExpansion(ExpansionIndex))
	{
		return;
	}

	ReleaseLayerEx(InLayerId, ui::Util::GetLayerBdatSheet(ExpansionIndex));
}

void ui::Manager::ReleaseLayerEx(uint32 InLayerId, const bdat::Sheet* InPropertySheet)
{
	if (not InPropertySheet)
	{
		return;
	}

	for (const ui::ActiveLayer& ActiveLayer : ActiveLayers)
	{
		if (ActiveLayer.LayerId == InLayerId)
		{
			ui::GroupType GroupType = ui::GroupType(InPropertySheet->GetUInt8("group", InLayerId));
			ui::Group& Group = Groups[GroupType];
			uint32 SheetCount = mm::Math::Max(InPropertySheet->GetPropertyCount() - 1, 0) / 2;

			for (uint32 i = 0; i < SheetCount; ++i)
			{
				if (const bdat::Property* NameProperty = InPropertySheet->GetProperty(mm::Str32::Format("sheet%02d", i + 1)))
				{
					if (const char* SheetFileName = mm::String::NullIfEmpty(InPropertySheet->GetString(NameProperty, InLayerId)))
					{
						Group.ReleaseObj(SheetFileName);
					}
				}
			}

			return;
		}
	}
}

void ui::Manager::RequestGameEvent(ui::ObjHandle InObjHandle, const ui::GameEvent& InEvent)
{
	if (not ui::Util::IsValidObj(InObjHandle))
	{
		return;
	}

	ui::EventManager::Get().PushGameEvent(InEvent, InObjHandle);
}

void ui::Manager::RequestObjEvent(ui::ObjHandle InObjHandle, const ui::ObjEvent& InEvent, float InDelayTime)
{
	if (not ui::Util::IsValidObj(InObjHandle))
	{
		return;
	}

	ui::EventManager::Get().PushObjEvent(InEvent, InObjHandle, InDelayTime);
}

bool ui::Manager::IsLoading() const
{
	return ui::ObjFactory::Get().IsLoading();
}

bool ui::Manager::IsTerminated() const
{
	for (uint32 i = 0; i < ui::GroupType_COUNT; ++i)
	{
		if (not Groups[i].IsTerminated())
		{
			return false;
		}
	}

	return true;
}

ui::IPadRead* ui::Manager::GetPadRead() const
{
	return PadRead;
}
