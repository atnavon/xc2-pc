#pragma once

#include "ml.h"

#include "DrLightObj.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrLightObjPoint : public ml::DrLightObj
{
public:
	explicit DrLightObjPoint(ml::DrPixelManager* InPixelManager);
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetPosition(const mm::Vec3& InPosition);
	void SetColor(const mm::Col3& InColor);
	void SetSize(float InSize);
	void SetSpecular(float InSpecular);
	void SetFalloff(float InFalloff);
	void SetFalloffStart(float InFalloffStart);
	const mm::Mat44& GetMatrix() const;
	const mm::Vec3& GetPosition() const;
	const mm::Col3& GetColor() const;
	float GetSize() const;
	float GetSpecular() const;
	float GetFalloff() const;
	float GetFalloffStart() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrLightObjPoint);
	mm::Mat44 Matrix = mm::Mat44::Identity;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Col3 Color = mm::Col3::White;
	float Size = 5.0f;
	float Specular = 0.0f;
	float Falloff = 1.0f;
	float FalloffStart = 0.0f;
};

MM_NAMESPACE_END()
