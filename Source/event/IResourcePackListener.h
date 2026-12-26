#pragma once

#include "event.h"

MM_NAMESPACE(event)

struct ResourcePackNotifyParams
{
	const char* Path;
	void* Data;
	uint32 Size;
};

class IResourcePackListener
{
public:
	virtual ~IResourcePackListener() = default;

	virtual void IResourcePackListener_OnNotify(const event::ResourcePackNotifyParams& InParams) = 0;
};

MM_NAMESPACE_END()
