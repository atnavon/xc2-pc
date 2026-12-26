#pragma once

#include "layer.h"

#include "Base.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class FontBase : public layer::Base
{
public:
	FontBase();
	virtual void Release() override;
	virtual void InitResources();
	bool IsRelease() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(layer::FontBase);
	bool bRelease_Dbl[2] = {};
};

MM_NAMESPACE_END()
