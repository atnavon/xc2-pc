#include "ObjPluginScrollbar.h"

#include "ListInfoBase.h"
#include "ObjAcc.h"
#include "Util.h"

ui::ObjPluginScrollbar* ui::ObjPluginScrollbar::Create(ui::ObjHandle InObjHandle, const ui::ListInfoBase* InList, const ui::Name& InBaseObjName)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginScrollbar> Plugin;

	Plugin <<= mm::New<ui::ObjPluginScrollbar>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->List = InList;
	Plugin->BaseObjHandle = ObjAcc.SearchSibling(InBaseObjName);
	Plugin->DefaultPosition = ObjAcc.GetPosition();
	Plugin->DefaultScale = ObjAcc.GetScale();

	return Plugin;
}

ui::ObjPluginScrollbar::ObjPluginScrollbar()
{
}

ui::ObjPluginScrollbar::~ObjPluginScrollbar()
{
}

void ui::ObjPluginScrollbar::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjAcc BaseObjAcc(BaseObjHandle);

	uint32 RowSize = List->GetRowSize();
	uint32 PageRowSize = List->GetPageRowSize();

	if (RowSize > PageRowSize)
	{
		InObjAcc.SetDisp(true);

		BaseObjAcc.SetDisp(true);

		if (bScale)
		{
			float NewScale = DefaultScale.Y * mm::Math::FDiv(PageRowSize, RowSize);

			InObjAcc.SetScale(mm::Vec2(1.0f, NewScale));

			mm::Vec2i16 ScaledSize = InObjAcc.GetSize(true);

			if (ScaledSize.Y <= 1)
			{
				mm::Vec2i16 UnscaledSize = InObjAcc.GetSize(false);

				NewScale = DefaultScale.Y * (2.0f / UnscaledSize.Y);

				InObjAcc.SetScale(mm::Vec2(1.0f, NewScale));
			}
		}

		mm::Vec2i16 ObjSize = InObjAcc.GetSize(true);
		mm::Vec2i16 BaseObjSize = BaseObjAcc.GetSize(true);
		int32 Offset = BaseObjSize.Y - ObjSize.Y;

		if (not bScale)
		{
			Offset += BaseObjAcc.GetPosition().Y - DefaultPosition.Y;
		}

		mm::Vec2i16 NewPosition = DefaultPosition;

		NewPosition.Y += mm::Math::Trunc(List->GetRowOffset() * mm::Math::FDiv<int32>(Offset, RowSize - PageRowSize));

		InObjAcc.SetPosition(NewPosition);
	}
	else
	{
		InObjAcc.SetDisp(false);

		BaseObjAcc.SetDisp(false);
	}

	ui::ObjPlugin::Update(InObjAcc);
}

bool ui::ObjPluginScrollbar::IsUpdate(ui::ObjAcc InObjAcc) const
{
	return true;
}

void ui::ObjPluginScrollbar::SetScaleEnable(bool bInEnable)
{
	bScale = bInEnable;
}
