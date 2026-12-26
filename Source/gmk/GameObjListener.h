#pragma once

#include "gmk.h"

#include "gf/IGfObjListener.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gmk)

class GameObjListener : public mm::RefObj, public IGfObjListener
{
public:
	static void CreateInstance();
	static void DisposeInstance();

	GameObjListener();
	virtual ~GameObjListener() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InGameObjHandle, GfObjType InObjType) override;
};

MM_NAMESPACE_END()
