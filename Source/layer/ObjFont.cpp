#include "ObjFont.h"

#include "FontPlotter.h"
#include "Manager.h"

layer::ObjFont::ObjFont()
{
}

layer::ObjFont::~ObjFont()
{
	FreeDrawData(DrawData);
	FreeDrawData(PendingAddDrawData_Dbl[0]);
	FreeDrawData(PendingAddDrawData_Dbl[1]);
	FreeDrawData(PendingDeleteDrawData);
}

void layer::ObjFont::SetText(const char* InText, layer::FontFamily* InFamily, layer::FontStyleSet* InStyleSet, layer::FontIconSet* InIconSet, uint32 InStyleIndex)
{
	FreeDrawData(PendingAddDrawData_Dbl[layer::DblNext]);

	Family = InFamily;
	StyleSet = InStyleSet;
	IconSet = InIconSet;
	StyleIndex = InStyleIndex;

	layer::FontPlotter Plotter(this);

	PendingAddDrawData_Dbl[layer::DblNext] = Plotter.Plot(InText);
}

void layer::ObjFont::FreeDrawData(layer::FontDrawData*& InDrawData)
{
	layer::FontPlotter::FreeDrawData(InDrawData);

	InDrawData = nullptr;
}

void layer::ObjFont::SetDirection(layer::FontDirection InDirection)
{
	Direction = InDirection;
}

void layer::ObjFont::SetAlignHor(layer::FontAlignHor InAlign)
{
	AlignHor = InAlign;
}

void layer::ObjFont::SetAlignVert(layer::FontAlignVert InAlign)
{
	AlignVert = InAlign;
}

void layer::ObjFont::SetBorderWeight(float InWeight)
{
	PendingBorderWeight_Dbl[layer::DblNext] = InWeight;
	FontUpdateFlags_Dbl[layer::DblNext].Set(layer::FontUpdateFlag_BorderWeight);
}

void layer::ObjFont::SetSlopeRotation(float InRotation)
{
	PendingSlopeRotation_Dbl[layer::DblNext] = InRotation;
	FontUpdateFlags_Dbl[layer::DblNext].Set(layer::FontUpdateFlag_SlopeRotation);
}

void layer::ObjFont::SetTextPixelPosition(const mm::Vec2i16& InPosition)
{
	TextPixelPosition = InPosition;
}

void layer::ObjFont::SetTextPixelSize(const mm::Vec2i16& InSize)
{
	TextPixelSize = InSize;
}

void layer::ObjFont::SetColorMap(layer::FontIconSet* InColorMap, uint32 InIndex)
{
	ColorMap = InColorMap;
	ColorMapIndex = InIndex;
}

layer::FontFamily* layer::ObjFont::GetFamily() const
{
	return Family;
}

layer::FontStyleSet* layer::ObjFont::GetStyleSet() const
{
	return StyleSet;
}

layer::FontIconSet* layer::ObjFont::GetIconSet() const
{
	return IconSet;
}

uint32 layer::ObjFont::GetStyleIndex() const
{
	return StyleIndex;
}

layer::FontDirection layer::ObjFont::GetDirection() const
{
	return Direction;
}

layer::FontAlignHor layer::ObjFont::GetAlignHor() const
{
	return AlignHor;
}

layer::FontAlignVert layer::ObjFont::GetAlignVert() const
{
	return AlignVert;
}

float layer::ObjFont::GetBorderWeight() const
{
	if (FontUpdateFlags_Dbl[layer::DblNext].Test(layer::FontUpdateFlag_BorderWeight))
	{
		return PendingBorderWeight_Dbl[layer::DblNext];
	}
	else if (FontUpdateFlags_Dbl[layer::DblNow].Test(layer::FontUpdateFlag_BorderWeight))
	{
		return PendingBorderWeight_Dbl[layer::DblNow];
	}
	else
	{
		return BorderWeight;
	}
}

float layer::ObjFont::GetSlopeRotation() const
{
	if (FontUpdateFlags_Dbl[layer::DblNext].Test(layer::FontUpdateFlag_SlopeRotation))
	{
		return PendingSlopeRotation_Dbl[layer::DblNext];
	}
	else if (FontUpdateFlags_Dbl[layer::DblNow].Test(layer::FontUpdateFlag_SlopeRotation))
	{
		return PendingSlopeRotation_Dbl[layer::DblNow];
	}
	else
	{
		return SlopeRotation;
	}
}

mm::Vec2i16 layer::ObjFont::GetTextPixelPosition()
{
	return TextPixelPosition;
}

mm::Vec2i16 layer::ObjFont::GetTextPixelSize()
{
	return TextPixelSize;
}
