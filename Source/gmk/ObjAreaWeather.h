#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

class ObjAreaWeather : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_AreaWeather, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjAreaWeather, gmk::Obj);

	ObjAreaWeather();
	virtual ~ObjAreaWeather() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	void CreatePhantom();

private:
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
