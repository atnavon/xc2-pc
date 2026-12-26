#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

enum ResourceType : uint32
{
	ResourceType_Common,
	ResourceType_Render,
	ResourceType_Sound,
	ResourceType_COUNT,
};

class Resource : public mm::RefObj
{
public:
	explicit Resource(fw::ResourceType InType, mm::MemHandle InMemHandle, uint32 InPriority);
	virtual ~Resource() override;
	virtual void Update() = 0;
	virtual bool IsLoaded() const = 0;
	fw::ResourceType GetType() const;
	uint32 GetPriority() const;
	mm::MemHandle GetMemHandle() const;
	uint32 GetPathHash() const;
	const char* GetPath() const;

protected:
	fw::ResourceType Type = fw::ResourceType_Common;
	mm::MemHandle MemHandle;
	uint32 Priority = 0;
	uint32 PathHash = 0;
	mm::Str128 Path;
};

MM_NAMESPACE_END()
