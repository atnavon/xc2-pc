#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

enum Type : uint32
{
	Type_None = 0,
	Type_Def = 1,
	Type_Font = 2,
	Type_Layout = 3,
	Type_Tex = 4,
	Type_Mem = 5,
	Type_Poly = 6,
	Type_Mask = 7,
	Type_DEPRECATED_Filter = 8,
	Type_FontStyleSet = 9,
	Type_FontFamily = 10,
	Type_FontIconSet = 11,
	Type_FontColorMap = 12,
};

class Base
{
public:
	Base()
	{
	}

	virtual ~Base() = default;
	virtual void Release() = 0;

	MM_FORCEINLINE layer::Type GetType() const
	{
		return Type;
	}

protected:
	layer::Type Type = layer::Type_None;
};

MM_NAMESPACE_END()
