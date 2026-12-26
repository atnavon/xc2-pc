#include "GfFieldGrave.h"

#include "GfMenuCommon.h"
#include "GfMenuManager.h"

#include "gmk/Obj.h"
#include "gmk/ObjGrave.h"
#include "gmk/Util.h"

GfFieldGrave::GfFieldGrave()
{
}

GfFieldGrave::~GfFieldGrave()
{
}

void GfFieldGrave::Start(GfObjHandle InObjHandle)
{
	End();

	ObjHandle = InObjHandle;

	uint32 EnemyId = 0;

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
	{
		EnemyId = GmkObj->As<gmk::ObjGrave>()->GetEnemyId();
	}

	GfMenuManager::OpenCommonWindowWithNamed(GfMenuCommonWindowId_BattleNamedEnemy, EnemyId);

	UpdateFunc = &GfFieldGrave::SeqWaitSelect;
}

void GfFieldGrave::End()
{
	if (GfMenuManager::IsOpenCommonWindow())
	{
		GfMenuManager::CloseCommonWindow();
	}

	GfFieldSkillChallenge::End();

	UpdateFunc = nullptr;
}

void GfFieldGrave::Update(float InDeltaTime)
{
	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void GfFieldGrave::SeqWaitSelect(float InDeltaTime)
{
	if (GfMenuManager::IsOpenCommonWindow())
	{
		return;
	}

	if (GfMenuManager::GetCommonWindowResult() == 0)
	{
		if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle))
		{
			GmkObj->As<gmk::ObjGrave>()->RequestPopEnemy();
		}
		else
		{
			End();
		}
	}

	UpdateFunc = nullptr;
	bEnd = true;
}
