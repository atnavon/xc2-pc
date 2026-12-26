#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccFontObj : public mm::NoCopy
{
public:
	explicit AccFontObj(layer::Obj* InObj);
	void SetText(const char* InText);
	void SetText(const char* InText, layer::Base* InFamily, uint32 InStyleIndex);
	void SetDirection(layer::FontDirection InDirection);
	void SetAlignHor(layer::FontAlignHor InAlign);
	void SetAlignVert(layer::FontAlignVert InAlign);
	void SetBorderWeight(float InWeight);
	void SetSlopeRotation(float InRotation);
	void SetColorMap(layer::Base* InColorMap, uint32 InIndex);
	layer::FontDirection GetDirection() const;
	layer::FontAlignHor GetAlignHor() const;
	layer::FontAlignVert GetAlignVert() const;
	float GetBorderWeight() const;
	float GetSlopeRotation() const;
	mm::Vec2i16 GetTextPixelPosition() const;
	mm::Vec2i16 GetTextPixelSize() const;

private:
	layer::ObjTopFont* Obj = nullptr;
};

MM_NAMESPACE_END()
