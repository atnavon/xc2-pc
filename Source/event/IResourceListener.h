#pragma once

#include "event.h"

MM_NAMESPACE(event)

struct ResourceNotifyParams
{
	bool bSuccess;
	const char* Path;
	void* Data;
	uint32 Size;
};

class IResourceListener
{
public:
	virtual ~IResourceListener() = default;

	virtual void IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams) = 0;
};

MM_NAMESPACE_END()
