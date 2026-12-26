#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class DisplayInfo : public mm::NoCopy
{
public:
	DisplayInfo();
	~DisplayInfo();
	void Copy(const ui::DisplayInfo& InOther);
	void SetDisp(bool bInEnable);
	void SetCenter(bool bInEnable);
	void SetPriority(uint16 InPriority);
	void SetPixelSize(const mm::Vec2i16& InSize);
	void SetColorMul(const mm::Col4& InColor);
	void SetColorAdd(const mm::Col3& InColor);
	void SetColorLink(ui::DisplayInfo* InDisplayInfo);
	void SetAlpha(float InAlpha);
	void SetBlendAdd(bool bInEnable);
	void SetSizeDirty(bool bInDirty);
	void LoadDefaultColor();
	void SaveDefaultColor();
	bool IsDisp() const;
	bool IsSizeDirty() const;
	bool IsCenter() const;
	bool IsBlendAdd() const;
	uint16 GetPriority() const;
	mm::Vec2i16 GetPixelSize() const;
	mm::Col4 GetColorMul() const;
	mm::Col3 GetColorAdd() const;
	float GetAlpha() const;

private:
	bool bSizeDirty = false;
	bool bDisp = true;
	bool bCenter = false;
	bool bBlendAdd = false;
	uint16 Priority = 0;
	mm::Vec2i16 PixelSize = mm::Vec2i16::Zero;
	mm::Col4 ColorMul = mm::Col4(1.0f);
	mm::Col3 ColorAdd = mm::Col3(0.0f);
	ui::DisplayInfo* ColorLink = nullptr;
	ui::SavedColor* DefaultColor = nullptr;
};

struct SavedColor
{
	mm::Col3 ColorMul = mm::Col3::Black;
	mm::Col3 ColorAdd = mm::Col3::Black;
};

MM_NAMESPACE_END()
