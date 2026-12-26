#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

struct PhantomEnterInfo
{
	gmk::Phantom* Phantom;
	const fw::ColiQueryResult* QueryResult;
	uint32 HitIndex;
};

struct PhantomLeaveInfo
{
	gmk::Phantom* Phantom;
};

class IPhantomEventListener
{
public:
	virtual ~IPhantomEventListener() = default;
	virtual void IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo) = 0;
	virtual void IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo) = 0;
};

MM_NAMESPACE_END()
