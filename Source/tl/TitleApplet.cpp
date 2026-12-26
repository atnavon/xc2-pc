#include "TitleApplet.h"

#include "TitleMain.h"

#include "fw/Framework.h"

#include "gf/GfManager.h"

tl::TitleApplet::TitleApplet(ml::Scene* InScene)
{
	Scene = InScene;
}

void tl::TitleApplet::Initialize()
{
	GfCreateParams Params;

	Params.MemHandle = ml::Mem_System;
	Params.ExecState = GfExecState_Title;
	Params.Scene = Scene;

	GfManager::Create(Params);
	tl::TitleMain::Create();
}

void tl::TitleApplet::Finalize()
{
	tl::TitleMain::Destroy();
	GfManager::Destroy();
}

void tl::TitleApplet::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfManager::Update(InUpdateInfo);

	if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
	{
		TitleMain->Update(InUpdateInfo);
	}
}

void tl::TitleApplet::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	GfManager::PostUpdate(InUpdateInfo);
}
