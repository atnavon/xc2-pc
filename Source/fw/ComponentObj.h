#pragma once

#include "fw.h"

#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class ComponentObj : public mm::NoCopy
{
public:
	MM_RTTI(fw::ComponentObj);

	ComponentObj();
	virtual ~ComponentObj();
	uint8 GetLayerIndex() const;

protected:
	fw::UpdatableObj* Obj = nullptr;

	friend class fw::UpdatableObj;
};

MM_NAMESPACE_END()
