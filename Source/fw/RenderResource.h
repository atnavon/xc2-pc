#pragma once

#include "fw.h"

#include "CommonResource.h"

MM_NAMESPACE(fw)

class RenderResource : public fw::CommonResource
{
public:
	static fw::RenderResource* Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static fw::RenderResource* Search(mm::MemHandle InMemHandle, const char* InPath);

	explicit RenderResource(mm::MemHandle InMemHandle, uint32 InPriority);
	virtual ~RenderResource() override;
};

MM_NAMESPACE_END()
