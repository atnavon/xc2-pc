#include "ObjAreaWeather.h"

gmk::ObjAreaWeather::ObjAreaWeather()
{
}

gmk::ObjAreaWeather::~ObjAreaWeather()
{
	gmk::ObjAreaWeather::Dispose();
}

void gmk::ObjAreaWeather::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	CreatePhantom();
}

void gmk::ObjAreaWeather::Dispose()
{
	Phantom.Dispose();

	gmk::Obj::Dispose();
}

void gmk::ObjAreaWeather::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this, nullptr, false);
}
