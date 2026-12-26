#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

class LightObj : public mm::NoCopy
{
public:
	virtual ~LightObj();
	void Clear();
	void Play(const void* InData, const char* InPath, uint32 InViewIndex);
	void SetPosition(const mm::Vec3& InPosition);
	bool IsPlaying() const;

private:
	ml::SceneObjLight* SceneObj = nullptr;
	mm::Str128 Path;
	uint32 ViewIndex = 0;
};

MM_NAMESPACE_END()
