#include "GfMenuFieldPositionAdapter.h"

#include "GfUtil.h"

#include "ui/ObjAcc.h"
#include "ui/Util.h"

GfMenuFieldPositionAdapter* GfMenuFieldPositionAdapter::Create(ui::ObjHandle InObjHandle, const mm::Vec3& InPosition)
{
	GfMenuAdapterPluginParams PluginParams;

	PluginParams.Type = GfMenuAdapterPluginType_Position;

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuFieldPositionAdapter* Adapter = mm::New<GfMenuFieldPositionAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->Position = InPosition;
	Adapter->ObjHandle = InObjHandle;

	return Adapter;
}

GfMenuFieldPositionAdapter::GfMenuFieldPositionAdapter(ui::ObjPlugin* InPlugin)
	: GfMenuAdapter(InPlugin, false, true)
{
}

GfMenuFieldPositionAdapter::~GfMenuFieldPositionAdapter()
{
}

void GfMenuFieldPositionAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	mm::Vec2 ScreenPosition;

	if (not GfUtil::GetScreenPosition(ScreenPosition, Position, false))
	{
		return;
	}

	ScreenPosition /= ui::Util::GetRenderScale();

	if (not bScreenCheck)
	{
		if (ui::ObjAcc ObjAcc = ui::ObjAcc(ObjHandle))
		{
			if (bScreenCheckSkipFirst)
			{
				ScreenPosition = mm::Vec2(10000.0f);

				bScreenCheckSkipFirst = false;
			}
			else
			{
				mm::Recti16 ObjRect = ObjAcc.GetRect(false, true);

				ObjRect.Pos = mm::Vec2i16(ScreenPosition) - (ObjRect.Size / 2);

				if (ui::Util::AdjustScreen(ObjRect))
				{
					ScreenPosition = mm::Vec2(mm::Recti16::GetCenter(ObjRect));
				}
				else
				{
					bScreenCheck = true;
				}
			}
		}
	}

	SetPositionFrac(ScreenPosition);
}
