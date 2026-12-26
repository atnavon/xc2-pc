#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoPointerAlphaFlag : uint8
{
	DrMdoPointerAlphaFlag_Active,
	DrMdoPointerAlphaFlag_Update,
	DrMdoPointerAlphaFlag_FadeIn,
	DrMdoPointerAlphaFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoPointerAlphaFlag, DrMdoPointerAlphaFlags);

struct DrMdoPointerAlpha
{
	ml::DrMdoPointerAlphaFlags Flags;
	float Alpha = 1.0f;
	const void* Pointer = nullptr;
};

class DrMdoPointerAlphaManager : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InObjectCount);
	static ml::DrMdoPointerAlphaManager* Create(mm::PackedBufferBuilder& InBuilder, uint32 InObjectCount);
	void Update(float InDeltaTime);
	float ResetAlpha(const void* InPointer, bool bInFadeIn);
	float UpdateAlpha(const void* InPointer, bool bInFadeIn);

private:
	uint32 ObjectCount = 0;
	uint32 ActiveObjectCount = 0;
	ml::DrMdoPointerAlpha** ActiveObjects = nullptr;
	ml::DrMdoPointerAlpha* Objects = nullptr;
};

MM_NAMESPACE_END()
