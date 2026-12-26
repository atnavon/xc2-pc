#include "GfAutoTalkList.h"

#include "bdat/Sheet.h"

GfAutoTalkList::GfAutoTalkList()
{
}

GfAutoTalkList::~GfAutoTalkList()
{
	Dispose();
}

void GfAutoTalkList::Create(const GfAutoTalkListParams& InParams)
{
	Dispose();

	Params = InParams;

	uint32 RowCount = Params.Sheet->GetRowCount();
	uint32 FirstRowId = Params.Sheet->GetFirstRowId();

	AutoTalks.Initialize(fw::Mem_Proc, RowCount);
	AutoTalks.Resize(RowCount);

	for (uint32 i = 0; i < RowCount; ++i)
	{
		GfAutoTalkParams AutoTalkParams;

		AutoTalkParams.Sheet = Params.Sheet;
		AutoTalkParams.TextSheet = Params.TextSheet;
		AutoTalkParams.Id = FirstRowId + i;

		AutoTalks[i].Create(AutoTalkParams);
	}
}

void GfAutoTalkList::Dispose()
{
	AutoTalks.Clear();

	Params = GfAutoTalkListParams();
}

void GfAutoTalkList::Update(float InDeltaTime)
{
	if (not Params.SetId or not Params.Sheet or not Params.TextSheet)
	{
		return;
	}

	for (GfAutoTalk& AutoTalk : AutoTalks)
	{
		AutoTalk.Update(InDeltaTime);
	}
}

GfAutoTalk& GfAutoTalkList::GetAutoTalk(uint32 InIndex)
{
	return AutoTalks[InIndex];
}

uint32 GfAutoTalkList::GetSetId() const
{
	return Params.SetId;
}

const bdat::Sheet* GfAutoTalkList::GetSheet() const
{
	return Params.Sheet;
}
