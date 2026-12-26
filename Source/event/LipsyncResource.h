#pragma once

#include "event.h"

#include "IResourceListener.h"

#include "arc/Data.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum LipsyncResourceFlag : uint8
{
	LipsyncResourceFlag_Loading,
	LipsyncResourceFlag_Loaded,
	LipsyncResourceFlag_COUNT,
};

MM_ENUM_BITMAP(LipsyncResourceFlag, LipsyncResourceFlags);

class LipsyncResource : public IResourceListener
{
public:
	explicit LipsyncResource(const char* InName);
	virtual ~LipsyncResource() override;
	virtual void IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams) override;
	const void* SearchCsv(const char* InPath, uint32& OutSize);
	const char* GetName() const;
	bool IsLoading();

private:
	event::LipsyncResourceFlags Flags;
	arc::ArcData ArcData;
	mm::Str64 Name;
};

MM_NAMESPACE_END()
