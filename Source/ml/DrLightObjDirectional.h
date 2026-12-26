#pragma once

#include "ml.h"

#include "DrLightObj.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrLightObjDirectional : public ml::DrLightObj
{
public:
	explicit DrLightObjDirectional(ml::DrPixelManager* InPixelManager);
	virtual ~DrLightObjDirectional() override;
	virtual void Update(ml::DrLightManager* InLightManager) override;
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetDirection(const mm::Vec3& InDirection);
	void SetColor(const mm::Col3& InColor);
	void SetShadowStrength(float InStrength);
	void SetShadow(bool bInEnable, uint32 InQuality);
	const mm::Mat44& GetMatrix() const;
	const mm::Vec3& GetDirection() const;
	const mm::Col3& GetColor() const;
	float GetShadowStrength() const;
	uint32 GetShadowQuality() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrLightObjDirectional);
	mm::Mat44 Matrix = mm::Mat44::Identity;
	mm::Vec3 Direction = mm::Vec3(0.0f, 0.0f, -1.0f);
	mm::Col3 Color = mm::Col3::White;
	float ShadowStrength = 1.0f;
	uint32 ShadowQuality = 0;
	ml::DrPixelShadowObjDirectional* ShadowObj = nullptr;
};

MM_NAMESPACE_END()
