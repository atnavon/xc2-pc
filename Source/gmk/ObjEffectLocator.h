#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjEffectLocator : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_EffectLocator, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjEffectLocator, gmk::Obj);

	ObjEffectLocator();
	virtual ~ObjEffectLocator() override;

private:
};

MM_NAMESPACE_END()
