#pragma once

#include "gmk.h"

#include "Obj.h"
#include "PhantomSimple.h"

MM_NAMESPACE(gmk)

class ObjDmgPhantom : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_DmgPhantom, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjDmgPhantom, gmk::Obj);

	ObjDmgPhantom();
	virtual ~ObjDmgPhantom() override;
	virtual void Dispose() override;
	void CreatePhantom(fw::ColiUserData* InUserData);
	void DisposePhantom();

private:
	gmk::PhantomSimple Phantom;
};

MM_NAMESPACE_END()
