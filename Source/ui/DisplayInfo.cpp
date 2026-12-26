#include "DisplayInfo.h"

ui::DisplayInfo::DisplayInfo()
{
}

ui::DisplayInfo::~DisplayInfo()
{
	mm::Delete(ui::Mem_Proc, DefaultColor);
}

void ui::DisplayInfo::Copy(const ui::DisplayInfo& InOther)
{
	bDisp = InOther.bDisp;
	bCenter = InOther.bCenter;
	Priority = InOther.Priority;
	ColorMul = InOther.ColorMul;
	ColorAdd = InOther.ColorAdd;
	PixelSize = InOther.PixelSize;
	bSizeDirty = true;

	if (InOther.DefaultColor)
	{
		SaveDefaultColor();
	}
}

void ui::DisplayInfo::SetDisp(bool bInEnable)
{
	if (bDisp == bInEnable)
	{
		return;
	}

	bDisp = bInEnable;
	bSizeDirty = true;
}

void ui::DisplayInfo::SetCenter(bool bInEnable)
{
	bCenter = bInEnable;
}

void ui::DisplayInfo::SetPriority(uint16 InPriority)
{
	Priority = InPriority;
}

void ui::DisplayInfo::SetPixelSize(const mm::Vec2i16& InSize)
{
	if (PixelSize == InSize)
	{
		return;
	}

	PixelSize = InSize;
	bSizeDirty = true;
}

void ui::DisplayInfo::SetColorMul(const mm::Col4& InColor)
{
	ColorMul = InColor;
}

void ui::DisplayInfo::SetColorAdd(const mm::Col3& InColor)
{
	ColorAdd = InColor;
}

void ui::DisplayInfo::SetColorLink(ui::DisplayInfo* InDisplayInfo)
{
	ColorLink = InDisplayInfo;
}

void ui::DisplayInfo::SetAlpha(float InAlpha)
{
	ColorMul.A = InAlpha;
}

void ui::DisplayInfo::SetBlendAdd(bool bInEnable)
{
	bBlendAdd = bInEnable;
}

void ui::DisplayInfo::SetSizeDirty(bool bInDirty)
{
	bSizeDirty = bInDirty;
}

void ui::DisplayInfo::LoadDefaultColor()
{
	if (not DefaultColor)
	{
		return;
	}

	ColorAdd = DefaultColor->ColorAdd;
	ColorMul = mm::Col4(DefaultColor->ColorMul, GetColorMul().A);
}

void ui::DisplayInfo::SaveDefaultColor()
{
	if (not DefaultColor)
	{
		DefaultColor = mm::New<ui::SavedColor>(MM_TAG_ALLOC(ui::Mem_Proc));
	}

	DefaultColor->ColorAdd = GetColorAdd();
	DefaultColor->ColorMul = GetColorMul().RGB;
}

bool ui::DisplayInfo::IsDisp() const
{
	return bDisp;
}

bool ui::DisplayInfo::IsSizeDirty() const
{
	return bSizeDirty;
}

bool ui::DisplayInfo::IsCenter() const
{
	return bCenter;
}

bool ui::DisplayInfo::IsBlendAdd() const
{
	return bBlendAdd;
}

uint16 ui::DisplayInfo::GetPriority() const
{
	return Priority;
}

mm::Vec2i16 ui::DisplayInfo::GetPixelSize() const
{
	return PixelSize;
}

mm::Col4 ui::DisplayInfo::GetColorMul() const
{
	const ui::DisplayInfo* LinkedDisplayInfo = this;

	while (LinkedDisplayInfo->ColorLink)
	{
		LinkedDisplayInfo = LinkedDisplayInfo->ColorLink;
	}

	return LinkedDisplayInfo->ColorMul;
}

mm::Col3 ui::DisplayInfo::GetColorAdd() const
{
	const ui::DisplayInfo* LinkedDisplayInfo = this;

	while (LinkedDisplayInfo->ColorLink)
	{
		LinkedDisplayInfo = LinkedDisplayInfo->ColorLink;
	}

	return LinkedDisplayInfo->ColorAdd;
}

float ui::DisplayInfo::GetAlpha() const
{
	const ui::DisplayInfo* LinkedDisplayInfo = this;

	while (LinkedDisplayInfo->ColorLink)
	{
		LinkedDisplayInfo = LinkedDisplayInfo->ColorLink;
	}

	return LinkedDisplayInfo->ColorMul.A;
}
