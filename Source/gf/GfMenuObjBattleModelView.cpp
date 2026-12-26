#include "GfMenuObjBattleModelView.h"

#include "ml/SceneAccSystem.h"

GfMenuObjBattleModelView::GfMenuObjBattleModelView(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

void GfMenuObjBattleModelView::Initialize()
{
	GfMenuObj::Initialize();

	ml::SceneAccSystem SystemAcc;

	SystemAcc.SetOutputView(1);
}

void GfMenuObjBattleModelView::Finalize()
{
	ml::SceneAccSystem SystemAcc;

	SystemAcc.SetOutputView(0);

	GfMenuObj::Finalize();
}
