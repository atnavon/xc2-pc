#include "ObjPluginPattern.h"

#include "FontManager.h"
#include "ObjAcc.h"

ui::ObjPluginPattern* ui::ObjPluginPattern::Create(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginPattern> Plugin;

	Plugin <<= mm::New<ui::ObjPluginPattern>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->FacePatternIndex = ObjAcc.GetTextFacePattern();

	Plugin->Initialize(InObjHandle);

	return Plugin;
}

ui::ObjPluginPattern::ObjPluginPattern()
{
}

ui::ObjPluginPattern::~ObjPluginPattern()
{
}

void ui::ObjPluginPattern::Update(ui::ObjAcc InObjAcc)
{
	InObjAcc.SetTextFacePattern(FacePatternIndex);

	ui::ObjPluginDisp::Update(InObjAcc);
}

void ui::ObjPluginPattern::SetFacePattern(const char* InName)
{
	uint32 NewFacePatternIndex;

	if (ui::FontManager::Get().GetFacePatternIndex(InName, NewFacePatternIndex))
	{
		SetFacePattern(NewFacePatternIndex);
	}
}

void ui::ObjPluginPattern::SetFacePattern(uint32 InIndex)
{
	if (FacePatternIndex != InIndex)
	{
		FacePatternIndex = InIndex;

		SetUpdate();
	}
}
