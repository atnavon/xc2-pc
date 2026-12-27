#include "AccObj.h"

#include "Obj.h"
#include "ObjTopMask.h"

layer::AccObj::AccObj(layer::Obj* InObj)
{
	Obj = InObj;
}

void layer::AccObj::SetPosition(const mm::Vec2& InPosition)
{
	Obj->SetPosition(InPosition);
}

void layer::AccObj::SetScale(const mm::Vec2& InScale)
{
	Obj->SetScale(InScale);
}

void layer::AccObj::SetRotation(float InRotation)
{
	Obj->SetRotation(InRotation);
}

void layer::AccObj::SetAnchor(const mm::Vec2& InAnchor)
{
	Obj->SetAnchor(InAnchor);
}

void layer::AccObj::SetScreenScale(const mm::Vec2& InPivot, float InScale)
{
	Obj->SetScreenScale(InPivot, InScale);
}

void layer::AccObj::SetWorldMatrix(const mm::Mat44& InMatrix)
{
	Obj->SetWorldMatrix(InMatrix);
}

void layer::AccObj::SetColorMul(const mm::Col4& InColor)
{
	Obj->SetColorMul(InColor);
}

void layer::AccObj::SetColorAdd(const mm::Col3& InColor)
{
	Obj->SetColorAdd(InColor);
}

void layer::AccObj::SetDisp(bool bInEnable)
{
	Obj->SetDisp(bInEnable);
}

void layer::AccObj::SetPriority(uint16 InPriority)
{
	Obj->SetPriority(InPriority);
}

void layer::AccObj::SetCenterMode(layer::CenterMode InMode)
{
	Obj->SetCenterMode(InMode);
}

void layer::AccObj::SetBlendMode(layer::BlendMode InMode)
{
	Obj->SetBlendMode(InMode);
}

void layer::AccObj::SetSamplerType(layer::SamplerType InType)
{
	Obj->SetSamplerType(InType);
}

void layer::AccObj::SetMask(layer::Obj* InMaskObj)
{
	MM_ASSERT(InMaskObj->GetType() == layer::Type_Mask);

	Obj->SetMask(mm::BaseCast<layer::ObjTopMask>(InMaskObj));
}

void layer::AccObj::SetSpace(layer::Space InSpace)
{
	Obj->SetSpace(InSpace);
}

void layer::AccObj::SetRenderGroup(layer::RenderGroup InGroup)
{
	Obj->SetRenderGroup(InGroup);
}

void layer::AccObj::SetFlipHor(bool bInFlip)
{
	Obj->SetFlipHor(bInFlip);
}

void layer::AccObj::SetFlipVert(bool bInFlip)
{
	Obj->SetFlipVert(bInFlip);
}

void layer::AccObj::SetDebugName(const char* InName)
{
	Obj->SetDebugName(InName);
}

mm::Vec2 layer::AccObj::GetPosition() const
{
	return Obj->GetPosition();
}

mm::Vec2 layer::AccObj::GetScale() const
{
	return Obj->GetScale();
}

float layer::AccObj::GetRotation() const
{
	return Obj->GetRotation();
}

mm::Vec2 layer::AccObj::GetAnchor() const
{
	return Obj->GetAnchor();
}

const mm::Mat44& layer::AccObj::GetWorldMatrix() const
{
	return Obj->GetWorldMatrix();
}

mm::Col4 layer::AccObj::GetColorMul() const
{
	return Obj->GetColorMul();
}

mm::Col3 layer::AccObj::GetColorAdd() const
{
	return Obj->GetColorAdd();
}

bool layer::AccObj::IsDisp() const
{
	return Obj->IsDisp();
}

uint16 layer::AccObj::GetPriority() const
{
	return Obj->GetPriority();
}

mm::Vec2i16 layer::AccObj::GetPixelSize() const
{
	return Obj->GetPixelSize();
}

layer::CenterMode layer::AccObj::GetCenterMode() const
{
	return Obj->GetCenterMode();
}

layer::BlendMode layer::AccObj::GetBlendMode() const
{
	return Obj->GetBlendMode();
}
