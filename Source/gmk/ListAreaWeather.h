#pragma once

#include "gmk.h"

#include "ObjAreaWeather.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListAreaWeather : public ObjList<gmk::ObjAreaWeather, 'RTWA', 2>
{
public:
	explicit ListAreaWeather(uint32 InFrameUpdateCount);
	virtual ~ListAreaWeather() override;
};

MM_NAMESPACE_END()
