#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccObj : public mm::NoCopy
{
public:
	explicit AccObj(layer::Obj* InObj);
	void SetPosition(const mm::Vec2& InPosition);
	void SetScale(const mm::Vec2& InScale);
	void SetRotation(float InRotation);
	void SetAnchor(const mm::Vec2& InAnchor);
	void SetScreenScale(const mm::Vec2& InPivot, float InScale);
	void SetWorldMatrix(const mm::Mat44& InMatrix);
	void SetColorMul(const mm::Col4& InColor);
	void SetColorAdd(const mm::Col3& InColor);
	void SetDisp(bool bInEnable);
	void SetPriority(uint16 InPriority);
	void SetCenterMode(layer::CenterMode InMode);
	void SetBlendMode(layer::BlendMode InMode);
	void SetSamplerType(layer::SamplerType InType);
	void SetMask(layer::Obj* InMaskObj);
	void SetSpace(layer::Space InSpace);
	void SetRenderGroup(layer::RenderGroup InGroup);
	void SetFlipHor(bool bInFlip);
	void SetFlipVert(bool bInFlip);
	void SetDebugName(const char* InName);
	mm::Vec2 GetPosition() const;
	mm::Vec2 GetScale() const;
	float GetRotation() const;
	mm::Vec2 GetAnchor() const;
	const mm::Mat44& GetWorldMatrix() const;
	mm::Col4 GetColorMul() const;
	mm::Col3 GetColorAdd() const;
	bool IsDisp() const;
	uint16 GetPriority() const;
	mm::Vec2i16 GetPixelSize() const;
	layer::CenterMode GetCenterMode() const;
	layer::BlendMode GetBlendMode() const;

private:
	layer::Obj* Obj = nullptr;
};

MM_NAMESPACE_END()
