#pragma once

#include "ui.h"

#include "Obj.h"
#include "Str.h"

MM_NAMESPACE(ui)

enum TextAlignHor : uint8
{
	TextAlignHor_Left,
	TextAlignHor_Center,
	TextAlignHor_Right,
};

enum TextAlignVert : uint8
{
	TextAlignVert_Bottom,
	TextAlignVert_Center,
	TextAlignVert_Top,
};

enum TextDirection : uint8
{
	TextDirection_HorizontalLeftToRight,
	TextDirection_VerticalLeftToRight,
	TextDirection_VerticalRightToLeft,
};

class ObjText : public ui::Obj
{
public:
	MM_RTTI_CHILD(ui::ObjText, ui::Obj);

	static ui::ObjText* Create(ui::ObjLayout* InLayoutObj, const ui::Name& InName);

	explicit ObjText(layer::Obj* InLayerObj, const ui::Name& InName);
	virtual ~ObjText() override;
	virtual mm::Vec2i16 GetDisplayOffset(bool bInCenter) const override;
	virtual mm::Vec2 GetTransformOffset() const override;
	virtual ui::ObjHandle CreateDuplicate(ui::ObjHandle InLayoutHandle) const override;
	void SetAlignHor(ui::TextAlignHor InAlign);
	void SetAlignVert(ui::TextAlignVert InAlign);
	void SetDirection(ui::TextDirection InAlign);
	void SetBorderWeight(float InWeight);
	void SetSlopeRotation(float InRotation);
	void SetFacePattern(uint32 InIndex);
	void SetText(const ui::Str& InText);
	void ApplyText(const char* InText);
	uint32 GetFacePattern() const;
	ui::TextAlignHor GetAlignHor() const;
	ui::TextAlignVert GetAlignVert() const;
	float GetBorderWeight() const;
	float GetSlopeRotation() const;
	const ui::Str& GetBaseText() const;
	const ui::Str& GetText() const;
	const char* GetBaseTextStr() const;
	const char* GetTextStr() const;

private:
	ui::Str BaseText;
	ui::Str Text;
	uint16 StyleIndex = NO_INDEX;
	uint32 FacePatternIndex = NO_INDEX;
};

MM_NAMESPACE_END()
