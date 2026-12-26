#include "ObjAntiBladeArea.h"

#include "AntiBladeAreaManager.h"

#include "bdat/Sheet.h"

gmk::ObjAntiBladeArea::ObjAntiBladeArea()
{
}

gmk::ObjAntiBladeArea::~ObjAntiBladeArea()
{
	gmk::ObjAntiBladeArea::Dispose();
}

void gmk::ObjAntiBladeArea::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	MapRevId = Sheet->GetUInt16Check("BTL_MapRevId", InParams.Id);

	CreatePhantom();
}

void gmk::ObjAntiBladeArea::Dispose()
{
	if (gmk::AntiBladeAreaManager* Manager = gmk::AntiBladeAreaManager::GetPtr())
	{
		Manager->RemoveObj(this);
	}

	Phantom.Dispose();

	gmk::Obj::Dispose();
}

void gmk::ObjAntiBladeArea::IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo)
{
	gmk::AntiBladeAreaManager::Get().AddObj(this);
}

void gmk::ObjAntiBladeArea::IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo)
{
	gmk::AntiBladeAreaManager::Get().RemoveObj(this);
}

void gmk::ObjAntiBladeArea::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this, this, false);
}

uint32 gmk::ObjAntiBladeArea::GetMapRevId() const
{
	return MapRevId;
}
