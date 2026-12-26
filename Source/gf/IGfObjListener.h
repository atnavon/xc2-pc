#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfObjEventType : uint8
{
	GfObjEventType_All,
	GfObjEventType_CreateBegin,
	GfObjEventType_CreateEnd,
	GfObjEventType_DestroyBegin,
	GfObjEventType_DestroyEnd,
};

class IGfObjListener
{
public:
	virtual ~IGfObjListener() = default;

	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) = 0;
};

MM_NAMESPACE_END()
