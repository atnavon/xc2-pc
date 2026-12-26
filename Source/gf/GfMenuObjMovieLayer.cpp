#include "GfMenuObjMovieLayer.h"

#include "GfMovieManager.h"
#include "UIO_mnu066_movie_layer.h"

#include "ui/ObjAcc.h"
#include "ui/ObjLayout.h"
#include "ui/ObjScreen.h"
#include "ui/Util.h"

ui::ObjHandle GfMenuObjMovieLayer::CreateMovieLayer(uint32 InWidth, uint32 InHeight, uint32 InRenderIndex)
{
	ui::ObjHandle MainHandle = GetAttachedObj(GfMenuCallContextType_MovieLayer);

	if (not MainHandle)
	{
		return ui::ObjHandle();
	}

	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(MainHandle);

	if (not LayoutObj)
	{
		return ui::ObjHandle();
	}

	static uint32 CreateCount = 0;
	mm::Str32 Name = mm::Str32::Format("%s%02d", SCR_movie.Text, CreateCount++ % 100);

	ui::ObjScreen* ScreenObj = ui::ObjScreen::Create(LayoutObj, InWidth, InHeight, InRenderIndex, ui::Name(Name));

	if (not ScreenObj)
	{
		return ui::ObjHandle();
	}

	ScreenObj->ImportDisplayInfo();
	ScreenObj->SetScale(mm::Vec2(1280.0f / InWidth, 720.0f / InHeight));
	LayoutObj->AddChild(ScreenObj, ScreenObj->GetHandle());
	ScreenObj->SetDuplicate(true);
	ScreenObj->Release();

	return ScreenObj->GetHandle();
}

GfMenuObjMovieLayer::GfMenuObjMovieLayer(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjMovieLayer::~GfMenuObjMovieLayer()
{
}

void GfMenuObjMovieLayer::Initialize()
{
	AttachExternalCall(GfMenuCallContextType_MovieLayer, RootAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjMovieLayer::Finalize()
{
	GfMovieManager::Close();

	GfMenuObj::Finalize();
}
