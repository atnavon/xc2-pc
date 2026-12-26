#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrLightObjType : uint32
{
	DrLightObjType_Ambient,
	DrLightObjType_Directional,
	DrLightObjType_Point,
	DrLightObjType_Spot,
};

enum DrLightObjFlag : uint8
{
	DrLightObjFlag_Shadow,
	DrLightObjFlag_SoftShadow,
	DrLightObjFlag_CacheShadow,
	DrLightObjFlag_PendingReleaseEven,
	DrLightObjFlag_PendingReleaseOdd,
	DrLightObjFlag_CharShadow,
	DrLightObjFlag_BaseMapShadow,
	DrLightObjFlag_InstMapShadow,
	DrLightObjFlag_Subtract,
	DrLightObjFlag_Culled,
	DrLightObjFlag_COUNT,
};

MM_ENUM_BITMAP(DrLightObjFlag, DrLightObjFlags);

class DrLightObj : public mm::NoCopy
{
public:
	explicit DrLightObj(ml::DrPixelManager* InPixelManager);
	virtual ~DrLightObj();
	virtual void Update(ml::DrLightManager* InLightManager);
	void Release();
	void ReleaseInstant();
	void SetSoftShadow(bool bInEnable);
	void SetCacheShadow(bool bInEnable);
	void SetCharShadow(bool bInEnable);
	void SetBaseMapShadow(bool bInEnable);
	void SetInstMapShadow(bool bInEnable);
	void SetSubtract(bool bInEnable);
	void SetCulled(bool bInCulled);
	ml::DrLightObjType GetType() const;
	bool IsShadow() const;
	bool IsCacheShadow() const;
	bool IsCharShadow() const;
	bool IsBaseMapShadow() const;
	bool IsInstMapShadow() const;
	bool IsPendingRelease() const;
	bool IsSubtract() const;
	bool IsCulled() const;

protected:
	ml::DrPixelManager* PixelManager = nullptr;
	ml::DrLightObjType Type = ml::DrLightObjType_Ambient;
	ml::DrLightObjFlags Flags;
};

MM_NAMESPACE_END()
