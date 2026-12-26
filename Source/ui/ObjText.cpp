#include "ObjText.h"

#include "FontManager.h"
#include "Manager.h"
#include "ObjLayout.h"
#include "Str.h"
#include "TagParser.h"
#include "Util.h"

#include "layer/AccFontObj.h"
#include "layer/AccLayoutObj.h"
#include "layer/AccObj.h"
#include "layer/ObjFont.h"

ui::ObjText* ui::ObjText::Create(ui::ObjLayout* InLayoutObj, const ui::Name& InName)
{
	layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());
	layer::Obj* LayerObj = LayoutAcc.CreateFontObj();

	if (not LayerObj)
	{
		return nullptr;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	layer::AccFontObj FontAcc(LayerObj);

	FontAcc.SetBorderWeight(0.5f);
	FontAcc.SetSlopeRotation(mm::Math::DegToRad(12.0f));

	ui::ObjText* TextObj = mm::New<ui::ObjText>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	return TextObj;
}

ui::ObjText::ObjText(layer::Obj* InLayerObj, const ui::Name& InName)
	: ui::Obj(InLayerObj, InName, ui::ObjType_Text)
{
}

ui::ObjText::~ObjText()
{
}

mm::Vec2i16 ui::ObjText::GetDisplayOffset(bool bInCenter) const
{
	mm::Vec2i16 Offset = ui::Obj::GetDisplayOffset(bInCenter);

	layer::AccFontObj FontAcc(LayerObj);

	Offset += FontAcc.GetTextPixelPosition();

	return Offset;
}

mm::Vec2 ui::ObjText::GetTransformOffset() const
{
	mm::Vec2 Offset = mm::Vec2::Zero;
	mm::Vec2 Scale;

	if (ui::FontManager::Get().GetFontStyleScale(StyleIndex, Scale))
	{
		Offset.Y -= Scale.Y * 4.0f;
	}

	return Offset;
}

ui::ObjHandle ui::ObjText::CreateDuplicate(ui::ObjHandle InLayoutHandle) const
{
	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(InLayoutHandle);

	if (not LayoutObj)
	{
		return ui::ObjHandle();
	}

	ui::ObjText* DuplicateObj = ui::ObjText::Create(LayoutObj, ui::Name(Name, NameHash));

	if (not DuplicateObj)
	{
		return ui::ObjHandle();
	}

	DuplicateObj->SetAlignHor(GetAlignHor());
	DuplicateObj->SetAlignVert(GetAlignVert());
	DuplicateObj->SetBorderWeight(GetBorderWeight());
	DuplicateObj->SetSlopeRotation(GetSlopeRotation());
	DuplicateObj->StyleIndex = StyleIndex;

	if (FacePatternIndex != NO_INDEX)
	{
		DuplicateObj->SetFacePattern(FacePatternIndex);
	}

	DuplicateObj->SetText(BaseText);

	ui::ObjHandle DuplicateHandle = LayoutObj->AddChild(DuplicateObj, InLayoutHandle);

	DuplicateObj->Release();

	return DuplicateHandle;
}

void ui::ObjText::SetAlignHor(ui::TextAlignHor InAlign)
{
	layer::AccFontObj FontAcc(LayerObj);

	switch (InAlign)
	{
		case ui::TextAlignHor_Left:
			FontAcc.SetAlignHor(layer::FontAlignHor_Left);
			break;
		case ui::TextAlignHor_Center:
			FontAcc.SetAlignHor(layer::FontAlignHor_Center);
			break;
		case ui::TextAlignHor_Right:
			FontAcc.SetAlignHor(layer::FontAlignHor_Right);
			break;
	}
}

void ui::ObjText::SetAlignVert(ui::TextAlignVert InAlign)
{
	layer::AccFontObj FontAcc(LayerObj);

	switch (InAlign)
	{
		case ui::TextAlignVert_Bottom:
			FontAcc.SetAlignVert(layer::FontAlignVert_Bottom);
			break;
		case ui::TextAlignVert_Center:
			FontAcc.SetAlignVert(layer::FontAlignVert_Center);
			break;
		case ui::TextAlignVert_Top:
			FontAcc.SetAlignVert(layer::FontAlignVert_Top);
			break;
	}
}

void ui::ObjText::SetDirection(ui::TextDirection InAlign)
{
	layer::AccFontObj FontAcc(LayerObj);

	switch (InAlign)
	{
		case ui::TextDirection_HorizontalLeftToRight:
			FontAcc.SetDirection(layer::FontDirection_HorizontalLeftToRight);
			break;
		case ui::TextDirection_VerticalLeftToRight:
			FontAcc.SetDirection(layer::FontDirection_VerticalLeftToRight);
			break;
		case ui::TextDirection_VerticalRightToLeft:
			FontAcc.SetDirection(layer::FontDirection_VerticalRightToLeft);
			break;
	}
}

void ui::ObjText::SetBorderWeight(float InWeight)
{
	layer::AccFontObj FontAcc(LayerObj);

	FontAcc.SetBorderWeight(InWeight + 0.5f);
}

void ui::ObjText::SetSlopeRotation(float InRotation)
{
	layer::AccFontObj FontAcc(LayerObj);

	FontAcc.SetSlopeRotation(InRotation + mm::Math::DegToRad(12.0f));
}

void ui::ObjText::SetFacePattern(uint32 InIndex)
{
	layer::AccFontObj FontAcc(LayerObj);

	FontAcc.SetColorMap(ui::FontManager::Get().GetColorMap(), InIndex);

	FacePatternIndex = InIndex;
}

void ui::ObjText::SetText(const ui::Str& InText)
{
	if (not InText)
	{
		return;
	}

	BaseText = InText;

	if (StyleIndex == NO_INDEX)
	{
		StyleIndex = InText.GetStyle();
	}

	if (not GetBaseTextStr())
	{
		return;
	}

	ui::TagParser& TagParser = ui::TagParser::Get();

	TagParser.SetUserParam(InText.GetTag());
	TagParser.Parse(GetBaseTextStr());

	Text.DeepCopy(ui::Str(TagParser.GetResult(), false));

	if (not GetTextStr())
	{
		return;
	}

	ApplyText(Text.GetStr());
}

void ui::ObjText::ApplyText(const char* InText)
{
	mm::Vec2i16 PrevPixelSize = DisplayInfo.GetPixelSize();
	layer::AccFontObj FontAcc(LayerObj);

	if (StyleIndex == NO_INDEX)
	{
		FontAcc.SetText(InText);
	}
	else
	{
		layer::Base* FontFamily = ui::FontManager::Get().GetFontFamilyFromStyle(StyleIndex);

		if (not FontFamily)
		{
			return;
		}

		FontAcc.SetText(InText, FontFamily, StyleIndex);
	}

	ImportDisplaySize();

	if (DisplayInfo.IsCenter())
	{
		Transform.SetPosition(Transform.GetPosition() + (DisplayInfo.GetPixelSize() / 2) - (PrevPixelSize / 2));
	}
}

uint32 ui::ObjText::GetFacePattern() const
{
	return FacePatternIndex;
}

ui::TextAlignHor ui::ObjText::GetAlignHor() const
{
	layer::AccFontObj FontAcc(LayerObj);

	switch (FontAcc.GetAlignHor())
	{
		case layer::FontAlignHor_Left:
			return ui::TextAlignHor_Left;
		case layer::FontAlignHor_Center:
			return ui::TextAlignHor_Center;
		case layer::FontAlignHor_Right:
			return ui::TextAlignHor_Right;
	}

	return ui::TextAlignHor_Left;
}

ui::TextAlignVert ui::ObjText::GetAlignVert() const
{
	layer::AccFontObj FontAcc(LayerObj);

	switch (FontAcc.GetAlignVert())
	{
		case layer::FontAlignVert_Bottom:
			return ui::TextAlignVert_Bottom;
		case layer::FontAlignVert_Center:
			return ui::TextAlignVert_Center;
		case layer::FontAlignVert_Top:
			return ui::TextAlignVert_Top;
	}

	return ui::TextAlignVert_Bottom;
}

float ui::ObjText::GetBorderWeight() const
{
	layer::AccFontObj FontAcc(LayerObj);

	return FontAcc.GetBorderWeight() - 0.5f;
}

float ui::ObjText::GetSlopeRotation() const
{
	layer::AccFontObj FontAcc(LayerObj);

	return FontAcc.GetSlopeRotation() - mm::Math::DegToRad(12.0f);
}

const ui::Str& ui::ObjText::GetBaseText() const
{
	return BaseText;
}

const ui::Str& ui::ObjText::GetText() const
{
	return Text;
}

const char* ui::ObjText::GetBaseTextStr() const
{
	return BaseText.GetStr();
}

const char* ui::ObjText::GetTextStr() const
{
	return Text.GetStr();
}
