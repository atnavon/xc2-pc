#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuMsgInfo
{
	uint32 Id;
	uint32 UserData = 0;
};

class GfMenuMsgList : public ui::ListInfo<GfMenuMsgInfo>
{
public:
	static GfMenuMsgList* Create(const mm::CallInfo& InCallInfo);

	GfMenuMsgList();
	void SetSheets(const bdat::Sheet* InListSheet, const bdat::Sheet* InTextSheet);
	void SortByUserData(bool bInDescending);
	void AddMsgId(uint32 InId, uint32 InSortKey = 0);
	uint32 GetSelectId() const;
	bool GetSelectText(ui::Str& OutText) const;
	uint32 GetId(uint32 InIndex, bool bInPageRelative = false) const;
	bool GetText(ui::Str& OutText, uint32 InIndex, bool bInPageRelative = false) const;
	uint32 FindId(uint32 InId) const;
	const bdat::Sheet* GetListSheet() const;
	const bdat::Sheet* GetTextSheet() const;

private:
	const bdat::Sheet* ListSheet = nullptr;
	const bdat::Sheet* TextSheet = nullptr;
};

MM_NAMESPACE_END()
