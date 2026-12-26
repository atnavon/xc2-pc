#include "GfMenuObjMiniGame.h"

#include "UIO_mnu200_minigame.h"

#include "fw/UpdatableObjManager.h"

#include "tt/MinigameObj.h"

#include "ui/ObjAcc.h"

GfMenuObjMiniGame::GfMenuObjMiniGame(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjMiniGame::~GfMenuObjMiniGame()
{
}

void GfMenuObjMiniGame::Initialize()
{
	MinigameHandle = tt::MinigameObj::Create(RootAcc[SCR_minigame]);

	GfMenuObj::Initialize();
}

void GfMenuObjMiniGame::Finalize()
{
	if (fw::UpdatableObj* MinigameObj = fw::UpdatableObjManager::Get().GetObj(MinigameHandle))
	{
		MinigameObj->SetTerminate();

		MinigameObj = nullptr;
	}

	GfMenuObj::Finalize();
}

void GfMenuObjMiniGame::Update()
{
	fw::UpdatableObj* MinigameObj = fw::UpdatableObjManager::Get().GetObj(MinigameHandle);

	if (not MinigameObj or MinigameObj->IsTerminate())
	{
		CloseFSLayer(RootAcc, true, true);

		MinigameObj = nullptr;
	}
}
