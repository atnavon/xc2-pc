#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

class ShakerResource : public mm::NoCopy
{
public:
	ShakerResource();
	~ShakerResource();
	void Setup(const char* InPath);
	void Cleanup();
	void Update();
	const char* GetPath() const;
	event::RchaCamera* GetAnimation() const;

private:
	event::RchaCamera* Animation = nullptr;
	mm::Ref<fw::CommonResource> CommonResource;
	mm::Str64 Path;
};

MM_NAMESPACE_END()
