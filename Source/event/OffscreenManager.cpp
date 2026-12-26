#include "OffscreenManager.h"

#include "Manager.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::OffscreenManager::OffscreenManager()
{
}

event::OffscreenManager::~OffscreenManager()
{
}

void event::OffscreenManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
	}
}

void event::OffscreenManager::Clear()
{
	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		if (bViewExist[i])
		{
			ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

			SystemAcc.RemoveRenderView(i);

			bViewExist[i] = false;
		}
	}
}

void event::OffscreenManager::CreateView(uint32 InIndex)
{
	if (InIndex == 0)
	{
		return;
	}

	if (bViewExist[InIndex])
	{
		return;
	}

	bViewExist[InIndex] = true;

	ml::DrRenderViewParams Params;

	Params.ViewIndex = InIndex;
	Params.Width = 256;
	Params.Height = 256;
	Params.bOffscreenAlpha = true;
	Params.bOverlay = false;
	Params.ClearColor = mm::Col4::Transparent;
	Params.bClear = true;

	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.AddRenderView(Params);
}

bool event::OffscreenManager::IsViewExist(uint32 InIndex)
{
	return bViewExist[InIndex];
}
