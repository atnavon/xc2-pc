#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoMaterial : public mm::NoCopy
{
public:
	DrMdoMaterial();
	void SetColor(const mm::Col3& InColor);
	void SetColor(const mm::Col4& InColor);
	void SetRed(float InR);
	void SetGreen(float InG);
	void SetBlue(float InB);
	void SetAlpha(float InA);
	void SetAlphaTestRef(float InAlphaTestRef);
	void SetName(const char* InName);
	const char* GetName() const;
	float GetAlphaTestRef() const;
	float GetAlpha() const;
	const mm::Col4& GetColor() const;

private:
	float AlphaTestRef = 1.0f;
	const char* Name = nullptr;
	mm::Col4 Color = mm::Col4::White;
};

MM_NAMESPACE_END()
