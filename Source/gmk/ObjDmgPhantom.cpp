#include "ObjDmgPhantom.h"

gmk::ObjDmgPhantom::ObjDmgPhantom()
{
}

gmk::ObjDmgPhantom::~ObjDmgPhantom()
{
	gmk::ObjDmgPhantom::Dispose();
}

void gmk::ObjDmgPhantom::Dispose()
{
	Phantom.Dispose();

	gmk::Obj::Dispose();
}

void gmk::ObjDmgPhantom::CreatePhantom(fw::ColiUserData* InUserData)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this);
	Phantom.SetUserData(InUserData);
}

void gmk::ObjDmgPhantom::DisposePhantom()
{
	Phantom.Dispose();
}
