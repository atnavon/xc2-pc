#pragma once

#include "gf.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfAppendMount
{
	GfObjMountType Type;
	mm::Str16 BoneName;
};

class GfAppend
{
public:
	GfAppend();
	explicit GfAppend(const char* InModelResourceName, const char* InMotionResourceName, uint16 InMountIndex, uint16 InResourceId, bool bInAlternate);
	~GfAppend();
	void AddMount(GfObjMountType InType, const char* InBoneName);
	void SetScale(float InScale);
	const char* GetBoneName(GfObjMountType InMountType) const;
	const char* GetModelResourceName() const;
	const char* GetMotionResourceName() const;
	uint32 GetMountIndex() const;
	uint32 GetResourceId() const;
	float GetScale() const;
	bool IsAlternate() const;

private:
	const char* ModelResourceName = nullptr;
	const char* MotionResourceName = nullptr;
	uint16 MountIndex = NO_INDEX;
	uint16 ResourceId = 0;
	float Scale = 1.0f;
	bool bAlternate = false;
	mm::InlineVector<GfAppendMount, 4> Mounts;
};

MM_NAMESPACE_END()
