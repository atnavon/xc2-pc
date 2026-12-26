#include "ObjPluginText.h"

#include "ObjAcc.h"
#include "Util.h"

ui::ObjPluginText* ui::ObjPluginText::Create(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	if (not ObjAcc.IsText())
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginText> Plugin;

	Plugin <<= mm::New<ui::ObjPluginText>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->Initialize(InObjHandle);

	return Plugin;
}

ui::ObjPluginText::ObjPluginText()
{
}

ui::ObjPluginText::~ObjPluginText()
{
}

void ui::ObjPluginText::Update(ui::ObjAcc InObjAcc)
{
	if (Text)
	{
		InObjAcc.SetText(Text);
	}

	ui::ObjPluginDisp::Update(InObjAcc);
}

void ui::ObjPluginText::SetText(const ui::Str& InText)
{
	if (not InText)
	{
		return;
	}

	if (Text.Equals(InText))
	{
		return;
	}

	Text = InText;

	SetUpdate();
}

const ui::Str& ui::ObjPluginText::GetText() const
{
	return Text;
}
