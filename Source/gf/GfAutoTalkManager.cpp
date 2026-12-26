#include "GfAutoTalkManager.h"

#include "GfAutoTalkList.h"
#include "GfBdat_RSC_GmkSetList.h"
#include "GfFieldGimmick.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

#include "gmk/Manager.h"
#include "gmk/Set.h"

void GfAutoTalkManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateFunc.TryInvoke(This, InUpdateInfo.ElapsedGameTime);
}

void GfAutoTalkManager::Create()
{
	This->ClearAutoTalkLists();

	This->UpdateFunc = &GfAutoTalkManager::SeqInit;
}

GfAutoTalk* GfAutoTalkManager::FindAutoTalk(const bdat::Sheet* InSheet, uint32 InId)
{
	for (GfAutoTalkList* AutoTalkList : This->AutoTalkLists)
	{
		if (AutoTalkList->GetSheet() == InSheet)
		{
			return &AutoTalkList->GetAutoTalk(InId - InSheet->GetFirstRowId());
		}
	}

	return nullptr;
}

GfAutoTalkManager::GfAutoTalkManager()
{
	UpdateFunc = &GfAutoTalkManager::SeqInit;
}

GfAutoTalkManager::~GfAutoTalkManager()
{
	ClearAutoTalkLists();
}

void GfAutoTalkManager::ClearAutoTalkLists()
{
	AutoTalkLists.DeleteAll(GfMem_Program);
}

void GfAutoTalkManager::CreateAutoTalkList(uint32 InSetId)
{
	for (GfAutoTalkList* AutoTalkList : AutoTalkLists)
	{
		if (AutoTalkList->GetSetId() == InSetId)
		{
			AutoTalkLists.Delete(GfMem_Program, AutoTalkList);

			break;
		}
	}

	const char* SheetName = RSC_GmkSetList_autoTalk(InSetId);

	if (mm::String::IsNullOrEmpty(SheetName))
	{
		return;
	}

	const bdat::Sheet* Sheet = bdat::Manager::GetSheet(SheetName);

	if (not Sheet)
	{
		return;
	}

	const char* TextSheetName = RSC_GmkSetList_autoTalk_ms(InSetId);

	if (mm::String::IsNullOrEmpty(TextSheetName))
	{
		return;
	}

	const bdat::Sheet* TextSheet = bdat::Manager::GetSheet(TextSheetName);

	if (not TextSheet or not InSetId)
	{
		return;
	}

	GfAutoTalkListParams ListParams;

	ListParams.SetId = InSetId;
	ListParams.Sheet = Sheet;
	ListParams.TextSheet = TextSheet;

	GfAutoTalkList* AutoTalkList = mm::New<GfAutoTalkList>(MM_TAG_ALLOC(GfMem_Program));

	AutoTalkList->Create(ListParams);

	AutoTalkLists.Add(AutoTalkList);
}

void GfAutoTalkManager::SeqInit(float InDeltaTime)
{
	if (not GfFieldGimmick::IsGmkSetReady())
	{
		return;
	}

	gmk::Manager& GmkManager = gmk::Manager::Get();

	for (uint32 i = 0; i < GmkManager.GetSetCount(); ++i)
	{
		CreateAutoTalkList(GmkManager.GetSet(i)->GetId());
	}

	UpdateFunc = &GfAutoTalkManager::SeqUpdate;
}

void GfAutoTalkManager::SeqUpdate(float InDeltaTime)
{
	for (GfAutoTalkList* AutoTalkList : AutoTalkLists)
	{
		AutoTalkList->Update(InDeltaTime);
	}
}
