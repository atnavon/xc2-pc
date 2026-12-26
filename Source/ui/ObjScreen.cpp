#include "ObjScreen.h"

#include "ObjLayout.h"
#include "Util.h"

#include "fw/ModelObj.h"

#include "layer/AccLayoutObj.h"
#include "layer/AccMemObj.h"
#include "layer/AccObj.h"
#include "layer/ObjTopMem.h"

#include "ml/SceneAccSystem.h"

ui::ObjScreen* ui::ObjScreen::Create(ui::ObjLayout* InLayoutObj, grlib::Texture* InTexture, const mm::Vec2i16& InPixelSize, fw::ModelObj* InModelObj, const ui::Name& InName)
{
	layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());
	layer::Obj* LayerObj = LayoutAcc.CreateTexObj(InTexture);

	if (not LayerObj)
	{
		return nullptr;
	}

	LayerObj->SetPixelSize(InPixelSize);

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	ui::ObjScreen* ScreenObj = mm::New<ui::ObjScreen>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	ScreenObj->bOnMemory = false;
	ScreenObj->ModelObj = InModelObj;

	InModelObj->AddRef();

	return ScreenObj;
}

ui::ObjScreen* ui::ObjScreen::Create(ui::ObjLayout* InLayoutObj, uint32 InMemWidth, uint32 InMemHeight, uint32 InRenderIndex, const ui::Name& InName)
{
	layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());
	layer::Obj* LayerObj = LayoutAcc.CreateMemObj(InMemWidth, InMemHeight);

	if (not LayerObj)
	{
		return nullptr;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	ui::ObjScreen* ScreenObj = mm::New<ui::ObjScreen>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	ScreenObj->bOnMemory = true;
	ScreenObj->RenderIndex = InRenderIndex;

	if (InRenderIndex != 0 and InRenderIndex <= 4)
	{
		layer::AccMemObj MemAcc(LayerObj);

		ml::DrMovieTextureParams MovieTextureParams;

		MovieTextureParams.Texture = MemAcc.GetTexture();
		MovieTextureParams.bLinear = true;

		ml::SceneAccSystem SystemAcc;

		SystemAcc.SetMovieTexture(InRenderIndex - 1, MovieTextureParams);

		MemAcc.SetRender(false);
	}

	return ScreenObj;
}

ui::ObjScreen::ObjScreen(layer::Obj* InLayerObj, const ui::Name& InName)
	: ui::Obj(InLayerObj, InName, ui::ObjType_Screen)
{
}

ui::ObjScreen::~ObjScreen()
{
	if (bOnMemory)
	{
		if (RenderIndex != 0 and RenderIndex <= 4)
		{
			ml::SceneAccSystem SystemAcc;

			SystemAcc.ClearMovieTexture(RenderIndex - 1);
		}
	}
	else
	{
		mm::Release(ModelObj);
	}
}

ui::ObjHandle ui::ObjScreen::CreateDuplicate(ui::ObjHandle InLayoutHandle) const
{
	return ui::ObjHandle();
}

void ui::ObjScreen::SwapMemoryBuffer()
{
	if (not bOnMemory)
	{
		return;
	}

	layer::AccMemObj MemAcc(LayerObj);

	return MemAcc.FlushMemBuffer();
}

void* ui::ObjScreen::GetMemoryBuffer()
{
	if (not bOnMemory)
	{
		return nullptr;
	}

	layer::AccMemObj MemAcc(LayerObj);

	return MemAcc.GetMemBuffer();
}

uint32 ui::ObjScreen::GetRenderIndex() const
{
	return RenderIndex;
}
