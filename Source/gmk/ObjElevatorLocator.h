#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjElevatorLocator : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_ElevatorLocator, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjElevatorLocator, gmk::Obj);

	ObjElevatorLocator();
	virtual ~ObjElevatorLocator() override;

private:
};

MM_NAMESPACE_END()
