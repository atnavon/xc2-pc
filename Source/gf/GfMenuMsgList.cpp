#include "GfMenuMsgList.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

GfMenuMsgList* GfMenuMsgList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuMsgList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuMsgList::GfMenuMsgList()
	: ui::ListInfo<GfMenuMsgInfo>(GfMem_Program)
{
}

void GfMenuMsgList::SetSheets(const bdat::Sheet* InListSheet, const bdat::Sheet* InTextSheet)
{
	ListSheet = InListSheet;
	TextSheet = InTextSheet;
}

void GfMenuMsgList::SortByUserData(bool bInDescending)
{
	if (IsEmpty())
	{
		return;
	}

	if (bInDescending)
	{
		Sort([](const GfMenuMsgInfo& InItem1, const GfMenuMsgInfo& InItem2)
		{
			if (InItem1.UserData != InItem2.UserData)
			{
				return InItem1.UserData > InItem2.UserData;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
	else
	{
		Sort([](const GfMenuMsgInfo& InItem1, const GfMenuMsgInfo& InItem2)
		{
			if (InItem1.UserData == InItem2.UserData)
			{
				return InItem1.UserData < InItem2.UserData;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
}

void GfMenuMsgList::AddMsgId(uint32 InId, uint32 InSortKey)
{
	GfMenuMsgInfo MsgInfo;

	MsgInfo.Id = InId;
	MsgInfo.UserData = InSortKey;

	AddContents(MsgInfo);
}

uint32 GfMenuMsgList::GetSelectId() const
{
	return GetId(NO_INDEX, false);
}

bool GfMenuMsgList::GetSelectText(ui::Str& OutText) const
{
	return GetText(OutText, NO_INDEX, false);
}

uint32 GfMenuMsgList::GetId(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Id;
}

bool GfMenuMsgList::GetText(ui::Str& OutText, uint32 InIndex, bool bInPageRelative) const
{
	if (not TextSheet)
	{
		return false;
	}

	uint32 ListId = GetId(InIndex, bInPageRelative);

	if (not ListId)
	{
		return false;
	}

	uint32 TextId;

	if (ListSheet)
	{
		if (not ListSheet->IsValidRowId(ListId))
		{
			return false;
		}

		TextId = ListSheet->GetUInt16("name", ListId);
	}
	else
	{
		TextId = ListId;
	}

	if (not TextId)
	{
		return false;
	}

	if (not TextSheet->IsValidRowId(TextId))
	{
		return false;
	}

	OutText.InitializeBdat(TextSheet, TextId);

	return true;
}

uint32 GfMenuMsgList::FindId(uint32 InId) const
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		if (GetId(i) == InId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

const bdat::Sheet* GfMenuMsgList::GetListSheet() const
{
	return ListSheet;
}

const bdat::Sheet* GfMenuMsgList::GetTextSheet() const
{
	return TextSheet;
}
