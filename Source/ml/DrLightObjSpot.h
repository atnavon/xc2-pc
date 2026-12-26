#pragma once

#include "ml.h"

#include "DrLightObj.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrLightObjSpot : public ml::DrLightObj
{
public:
	explicit DrLightObjSpot(ml::DrPixelManager* InPixelManager);
	virtual ~DrLightObjSpot() override;
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetPosition(const mm::Vec3& InPosition);
	void SetDirection(const mm::Vec3& InDirection);
	void SetColor(const mm::Col3& InColor);
	void SetSize(float InSize);
	void SetAngle(float InAngle);
	void SetInnerAngleRatio(float InRatio);
	void SetSpecular(float InSpecular);
	void SetFalloff(float InFalloff);
	void SetFalloffStart(float InFalloffStart);
	const mm::Mat44& GetMatrix() const;
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetDirection() const;
	const mm::Col3& GetColor() const;
	float GetSize() const;
	float GetAngle() const;
	float GetInnerAngleRatio() const;
	float GetSpecular() const;
	float GetFalloff() const;
	float GetFalloffStart() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrLightObjSpot);
	mm::Mat44 Matrix = mm::Mat44::Identity;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::UnitZ;
	mm::Col3 Color = mm::Col3::White;
	float Size = 5.0f;
	float Angle = 0.94248f;
	float InnerAngleRatio = 0.5f;
	float Specular = 0.0f;
	float Falloff = 0.4f;
	float FalloffStart = 0.0f;
};

MM_NAMESPACE_END()
