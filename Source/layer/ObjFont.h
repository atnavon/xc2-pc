#pragma once

#include "layer.h"

#include "Obj.h"

MM_NAMESPACE(layer)

enum FontDirection : uint8
{
	FontDirection_HorizontalLeftToRight,
	FontDirection_VerticalLeftToRight,
	FontDirection_VerticalRightToLeft,
};

enum FontAlignHor : uint8
{
	FontAlignHor_Left,
	FontAlignHor_Center,
	FontAlignHor_Right,
};

enum FontAlignVert : uint8
{
	FontAlignVert_Bottom,
	FontAlignVert_Center,
	FontAlignVert_Top,
};

enum FontUpdateFlag : uint8
{
	FontUpdateFlag_BorderWeight,
	FontUpdateFlag_SlopeRotation,
	FontUpdateFlag_COUNT,
};

MM_ENUM_BITMAP(FontUpdateFlag, FontUpdateFlags);

class ObjFont : public layer::Obj
{
public:
	ObjFont();
	virtual ~ObjFont() override;
	void SetText(const char* InText, layer::FontFamily* InFamily, layer::FontStyleSet* InStyleSet, layer::FontIconSet* InIconSet, uint32 InStyleIndex);
	void FreeDrawData(layer::FontDrawData*& InDrawData);
	void SetDirection(layer::FontDirection InDirection);
	void SetAlignHor(layer::FontAlignHor InAlign);
	void SetAlignVert(layer::FontAlignVert InAlign);
	void SetBorderWeight(float InWeight);
	void SetSlopeRotation(float InRotation);
	void SetTextPixelPosition(const mm::Vec2i16& InPosition);
	void SetTextPixelSize(const mm::Vec2i16& InSize);
	void SetColorMap(layer::FontIconSet* InColorMap, uint32 InIndex);
	layer::FontFamily* GetFamily() const;
	layer::FontStyleSet* GetStyleSet() const;
	layer::FontIconSet* GetIconSet() const;
	uint32 GetStyleIndex() const;
	layer::FontDirection GetDirection() const;
	layer::FontAlignHor GetAlignHor() const;
	layer::FontAlignVert GetAlignVert() const;
	float GetBorderWeight() const;
	float GetSlopeRotation() const;
	mm::Vec2i16 GetTextPixelPosition();
	mm::Vec2i16 GetTextPixelSize();

protected:
	layer::FontFamily* Family = nullptr;
	layer::FontStyleSet* StyleSet = nullptr;
	layer::FontIconSet* IconSet = nullptr;
	layer::FontIconSet* ColorMap = nullptr;
	uint32 StyleIndex = 0;
	uint32 ColorMapIndex = 0;
	layer::FontDirection Direction = layer::FontDirection_HorizontalLeftToRight;
	layer::FontAlignHor AlignHor = layer::FontAlignHor_Left;
	layer::FontAlignVert AlignVert = layer::FontAlignVert_Bottom;
	layer::FontUpdateFlags FontUpdateFlags_Dbl[2];
	float PendingBorderWeight_Dbl[2] = {};
	float BorderWeight = 0.0f;
	float PendingSlopeRotation_Dbl[2] = {};
	float SlopeRotation = 0.0f;
	mm::Vec2i16 TextPixelPosition = mm::Vec2i16::Zero;
	mm::Vec2i16 TextPixelSize = mm::Vec2i16::Zero;
	layer::FontDrawData* DrawData = nullptr;
	layer::FontDrawData* PendingAddDrawData_Dbl[2] = {};
	layer::FontDrawData* PendingDeleteDrawData = nullptr;
};

MM_NAMESPACE_END()
