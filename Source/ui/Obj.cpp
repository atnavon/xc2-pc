#include "Obj.h"

#include "ObjAcc.h"
#include "ObjParam.h"
#include "ObjPlugin.h"
#include "Util.h"

#include "layer/AccFontObj.h"
#include "layer/AccMemObj.h"
#include "layer/AccObj.h"
#include "layer/ObjFont.h"

ui::Obj::Obj(layer::Obj* InLayerObj, const ui::Name& InName, ui::ObjType InType)
	: mm::RefObj(ui::Mem_Proc)
{
	Type = InType;
	Name = InName.Text;

	LayerObj = InLayerObj;

	Handle = ui::Util::RegisterObj(this);
	NameHash = InName.NameHash;
}

ui::Obj::~Obj()
{
	mm::Release(LayerObj);

	for (ui::ObjParam* Param : Params)
	{
		Param->Clear();
	}

	Params.Clear();

	for (auto Iter = Plugins.Iter(); Iter; ++Iter)
	{
		ui::ObjPlugin* Plugin = *Iter;

		Iter.RemoveCurrent();

		Plugin->Release();
	}
}

void ui::Obj::Initialize()
{
	Flags.Clear(ui::ObjFlag_Terminate);
}

void ui::Obj::SetTerm()
{
	Flags.Clear(ui::ObjFlag_Suspend);
	Flags.Set(ui::ObjFlag_Terminate);
}

void ui::Obj::Update()
{
	if (IsDuplicate() and not IsTerm())
	{
		if (GetParentObj()->IsTerm())
		{
			SetTerm();
		}
	}
}

void ui::Obj::Apply()
{
	if (not LayerObj)
	{
		return;
	}

	layer::AccObj ObjAcc(LayerObj);

	bool bDisp = DisplayInfo.IsDisp();
	bool bSkipApplyDisplayInfo = false;

	if (Type == ui::ObjType_Layout or not IsStreaming())
	{
		ObjAcc.SetDisp(bDisp);
	}
	else if (IsStreamingHide())
	{
		ObjAcc.SetColorMul(mm::Col4::Transparent);

		bSkipApplyDisplayInfo = true;
	}
	else
	{
		ObjAcc.SetDisp(false);
	}

	if (IsSuspend())
	{
		ObjAcc.SetColorMul(mm::Col4::Transparent);

		return;
	}

	float Alpha = 1.0f;

	for (ui::ObjParam* Param : Params)
	{
		Param->Apply(Alpha);
	}

	if (bDisp)
	{
		ApplyTransform();
	}

	if (not bSkipApplyDisplayInfo)
	{
		ApplyDisplayInfo(Alpha);
	}
}

mm::Vec2i16 ui::Obj::GetDisplayOffset(bool bInCenter) const
{
	mm::Vec2i16 Offset = mm::Vec2i16::Zero;
	mm::Vec2i16 Size(DisplayInfo.GetPixelSize().X * Transform.GetScale().X, DisplayInfo.GetPixelSize().Y * Transform.GetScale().Y);

	if (DisplayInfo.IsCenter())
	{
		if (not bInCenter)
		{
			Offset = -Size / 2;
		}
	}
	else
	{
		if (bInCenter)
		{
			Offset = Size / 2;
		}
	}

	return Offset;
}

mm::Vec2 ui::Obj::GetTransformOffset() const
{
	return mm::Vec2i16::Zero;
}

ui::ObjHandle ui::Obj::Duplicate(ui::ObjHandle InLayoutHandle)
{
	ui::ObjHandle DuplicateHandle = CreateDuplicate(InLayoutHandle);

	if (not DuplicateHandle)
	{
		return ui::ObjHandle();
	}

	ui::Obj* DuplicateObj = ui::Util::GetObj(DuplicateHandle);

	DuplicateObj->Flags = Flags;
	DuplicateObj->Flags.Set(ui::ObjFlag_Duplicate);
	DuplicateObj->DuplicateIndex = DuplicateCount;
	DuplicateObj->Transform.Copy(Transform);
	DuplicateObj->DisplayInfo.Copy(DisplayInfo);
	DuplicateObj->SetScaleAnchor(ScaleAnchor);
	DuplicateObj->SetBlendAdd(DisplayInfo.IsBlendAdd());
	DuplicateObj->Apply();

	DuplicateCount = (DuplicateCount + 1) % 1000;

	return DuplicateHandle;
}

void ui::Obj::ClearSizeDirty()
{
	Transform.SetSizeDirty(false);
	DisplayInfo.SetSizeDirty(false);
}

void ui::Obj::ApplyTransform()
{
	layer::AccObj ObjAcc(LayerObj);

	mm::Vec2 Pos = Transform.GetPositionFrac();

	if (Type == ui::ObjType_Text and DisplayInfo.IsCenter())
	{
		Pos = Pos + mm::Vec2(ObjAcc.GetPixelSize() / 2) - (DisplayInfo.GetPixelSize() / 2);
	}

	Pos += GetTransformOffset();

	ObjAcc.SetPosition(Pos);
	ObjAcc.SetScale(Transform.GetScale());

	if (IsNoRotation())
	{
		ObjAcc.SetRotation(0.0f);
	}
	else
	{
		ObjAcc.SetRotation(Transform.GetRotation());
	}

	if (ScaleAnchor != ui::ObjScaleAnchor_None)
	{
		ObjAcc.SetScreenScale(GetScalePivot(), GetScreenScale());
	}
}

void ui::Obj::ApplyDisplayInfo(float InAlpha)
{
	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetCenterMode(DisplayInfo.IsCenter() ? layer::CenterMode_Center : layer::CenterMode_Up);
	ObjAcc.SetPriority(DisplayInfo.GetPriority());
	ObjAcc.SetColorAdd(DisplayInfo.GetColorAdd());
	ObjAcc.SetColorMul(DisplayInfo.GetColorMul() * mm::Col4(1.0f, 1.0f, 1.0f, InAlpha));
}

void ui::Obj::ImportTransform()
{
	layer::AccObj ObjAcc(LayerObj);

	mm::Vec2 Position = ObjAcc.GetPosition();
	mm::Vec2 Size = ObjAcc.GetScale();
	float Rotation = ObjAcc.GetRotation();

	Transform.SetPosition(mm::Vec2i16(Position.X, Position.Y));
	Transform.SetScale(Size);
	Transform.SetRotation(Rotation);
}

void ui::Obj::ImportDisplayInfo()
{
	ImportDisplaySize();

	layer::AccObj ObjAcc(LayerObj);

	if (ObjAcc.GetCenterMode() == layer::CenterMode_Center)
	{
		DisplayInfo.SetCenter(true);
	}
	else
	{
		DisplayInfo.SetCenter(false);
	}

	DisplayInfo.SetColorMul(ObjAcc.GetColorMul());
}

void ui::Obj::ImportDisplaySize()
{
	if (LayerObj->GetType() == layer::Type_Mem)
	{
		layer::AccMemObj MemAcc(LayerObj);

		DisplayInfo.SetPixelSize(mm::Vec2i16(MemAcc.GetMemWidth(), MemAcc.GetMemHeight()));
	}
	else if (LayerObj->GetType() == layer::Type_Font)
	{
		layer::AccFontObj FontAcc(LayerObj);

		DisplayInfo.SetPixelSize(FontAcc.GetTextPixelSize());
		DisplayInfo.SetSizeDirty(true);
	}
	else
	{
		layer::AccObj ObjAcc(LayerObj);

		DisplayInfo.SetPixelSize(ObjAcc.GetPixelSize());
	}
}

void ui::Obj::LoadDefaultColor()
{
	DisplayInfo.LoadDefaultColor();
}

void ui::Obj::SaveDefaultColor()
{
	DisplayInfo.SaveDefaultColor();
}

void ui::Obj::UpdatePlugins()
{
	ui::ObjAcc ObjAcc(this);

	for (ui::ObjPlugin* Plugin : Plugins)
	{
		if (Plugin->IsUpdate(ObjAcc))
		{
			Plugin->Update(ObjAcc);
		}
	}
}

void ui::Obj::AttachPlugin(ui::ObjPlugin* InPlugin)
{
	Plugins.AddFront(InPlugin);

	InPlugin->AddRef();
}

void ui::Obj::DetachPlugin(ui::ObjPlugin* InPlugin)
{
	Plugins.Remove(InPlugin);

	InPlugin->Release();
}

void ui::Obj::RegisterParam(ui::ObjParam* InParam)
{
	if (InParam)
	{
		Params.Add(InParam);
	}
}

void ui::Obj::UnregisterParam(ui::ObjParam* InParam)
{
	if (InParam)
	{
		Params.Remove(InParam);
	}
}

void ui::Obj::SetControl(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Control);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Control);
	}
}

void ui::Obj::SetEvent(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Event);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Event);
	}
}

void ui::Obj::SetInput(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Input);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Input);
	}
}

void ui::Obj::SetSuspend(bool bInEnable)
{
	if (bInEnable and not IsTerm())
	{
		Flags.Set(ui::ObjFlag_Suspend);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Suspend);
	}
}

void ui::Obj::SetDuplicate(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Duplicate);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Duplicate);
	}
}

void ui::Obj::SetLocalize(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Localize);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Localize);
	}
}

void ui::Obj::SetStreamImage(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_StreamImage);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_StreamImage);
	}
}

void ui::Obj::SetStreamImage2(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_StreamImage2);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_StreamImage2);
	}
}

void ui::Obj::SetStreamImage3(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_StreamImage3);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_StreamImage3);
	}
}

void ui::Obj::SetStreaming(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Streaming);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Streaming);
	}
}

void ui::Obj::SetStreamingHide(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_StreamingHide);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_StreamingHide);
	}
}

void ui::Obj::SetScreenAdjusting(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_ScreenAdjusting);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_ScreenAdjusting);
	}
}

void ui::Obj::SetPosition(const mm::Vec2i16& InPosition)
{
	Transform.SetPosition(InPosition - GetDisplayOffset(false));
}

void ui::Obj::SetPositionFrac(const mm::Vec2& InPosition)
{
	Transform.SetPositionFrac(InPosition - GetDisplayOffset(false));
}

void ui::Obj::SetPositionCenter(const mm::Vec2i16& InPosition)
{
	Transform.SetPosition(InPosition - GetDisplayOffset(true));
}

void ui::Obj::SetPositionCenterFrac(const mm::Vec2& InPosition)
{
	Transform.SetPositionFrac(InPosition - GetDisplayOffset(true));
}

void ui::Obj::SetScale(const mm::Vec2& InScale)
{
	Transform.SetScale(InScale);
}

void ui::Obj::SetRotation(float InRotation)
{
	Transform.SetRotation(InRotation);
}

void ui::Obj::SetScaleAnchor(ui::ObjScaleAnchor InAnchor)
{
	ScaleAnchor = InAnchor;
}

void ui::Obj::SetScalePivot(const mm::Vec2& InPivot)
{
	ScalePivot = InPivot;
}

void ui::Obj::SetWorldMatrix(const mm::Mat44& InMatrix)
{
	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetWorldMatrix(InMatrix);
}

void ui::Obj::SetRenderGroup(layer::RenderGroup InGroup)
{
	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetRenderGroup(InGroup);
}

void ui::Obj::SetIgnoreSize(bool bInEnable)
{
	if (bInEnable == IsIgnoreSize())
	{
		return;
	}

	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_IgnoreSize);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_IgnoreSize);
	}

	Transform.SetSizeDirty(true);
}

void ui::Obj::SetAlwaysInLayout(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_AlwaysInLayout);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_AlwaysInLayout);
	}
}

void ui::Obj::SetNoRotation(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_NoRotation);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_NoRotation);
	}
}

void ui::Obj::SetNoInputTarget(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_NoInputTarget);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_NoInputTarget);
	}
}

void ui::Obj::SetMask(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ui::ObjFlag_Mask);
	}
	else
	{
		Flags.Clear(ui::ObjFlag_Mask);
	}
}

void ui::Obj::SetDisp(bool bInEnable)
{
	DisplayInfo.SetDisp(bInEnable);
}

void ui::Obj::SetCenter(bool bInEnable)
{
	if (DisplayInfo.IsCenter() == bInEnable)
	{
		return;
	}

	if (mm::OneOf(Type, ui::ObjType_Text, ui::ObjType_Image, ui::ObjType_Screen, ui::ObjType_Polygon))
	{
		mm::Vec2i16 HalfSize(DisplayInfo.GetPixelSize().X * Transform.GetScale().X * 0.5f, DisplayInfo.GetPixelSize().Y * Transform.GetScale().Y * 0.5f);

		if (bInEnable)
		{
			Transform.SetPosition(Transform.GetPosition() + HalfSize);
		}
		else
		{
			Transform.SetPosition(Transform.GetPosition() - HalfSize);
		}
	}

	DisplayInfo.SetCenter(bInEnable);
}

void ui::Obj::SetPriority(uint16 InPriority)
{
	DisplayInfo.SetPriority(InPriority);
}

void ui::Obj::SetParent(ui::ObjHandle InHandle)
{
	ParentHandle = InHandle;
}

void ui::Obj::SetColorMul(const mm::Col4& InColor)
{
	DisplayInfo.SetColorMul(InColor);
}

void ui::Obj::SetColorAdd(const mm::Col3& InColor)
{
	DisplayInfo.SetColorAdd(InColor);
}

void ui::Obj::SetAlpha(float InAlpha)
{
	DisplayInfo.SetAlpha(InAlpha);
}

void ui::Obj::SetBlendAdd(bool bInEnable)
{
	DisplayInfo.SetBlendAdd(bInEnable);

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetBlendMode(bInEnable ? layer::BlendMode_Add : layer::BlendMode_Def);
}

void ui::Obj::SetColorLinkObj(ui::Obj* InObj)
{
	DisplayInfo.SetColorLink(&InObj->DisplayInfo);
}

ui::ObjType ui::Obj::GetType() const
{
	return Type;
}

ui::ObjHandle ui::Obj::GetHandle() const
{
	return Handle;
}

uint32 ui::Obj::GetNameHash() const
{
	return NameHash;
}

const char* ui::Obj::GetName() const
{
	return Name;
}

layer::Obj* ui::Obj::GetLayerObj() const
{
	return LayerObj;
}

ui::ObjHandle ui::Obj::GetParentHandle() const
{
	return ParentHandle;
}

ui::Obj* ui::Obj::GetParentObj() const
{
	if (not ParentHandle)
	{
		return nullptr;
	}

	return ui::Util::GetObj(ParentHandle);
}

mm::Vec2i16 ui::Obj::GetPosition() const
{
	return Transform.GetPosition() + GetDisplayOffset(false);
}

mm::Vec2i16 ui::Obj::GetPositionCenter() const
{
	return Transform.GetPosition() + GetDisplayOffset(true);
}

mm::Vec2 ui::Obj::GetScale() const
{
	return Transform.GetScale();
}

float ui::Obj::GetRotation() const
{
	return Transform.GetRotation();
}

mm::Vec2 ui::Obj::GetScalePivot() const
{
	mm::Vec2 ScreenSize(ui::Util::GetScreenSize());

	switch (ScaleAnchor)
	{
		case ui::ObjScaleAnchor_Left:
			return mm::Vec2(0.0f, ScreenSize.Y * 0.5f);
		case ui::ObjScaleAnchor_Right:
			return mm::Vec2(ScreenSize.X, ScreenSize.Y * 0.5f);
		case ui::ObjScaleAnchor_Top:
			return mm::Vec2(ScreenSize.X * 0.5f, 0.0f);
		case ui::ObjScaleAnchor_Bottom:
			return mm::Vec2(ScreenSize.X * 0.5f, ScreenSize.Y);
		case ui::ObjScaleAnchor_LeftTop:
			return mm::Vec2::Zero;
		case ui::ObjScaleAnchor_LeftBottom:
			return mm::Vec2(0.0f, ScreenSize.Y);
		case ui::ObjScaleAnchor_RightTop:
			return mm::Vec2(ScreenSize.X, 0.0f);
		case ui::ObjScaleAnchor_RightBottom:
			return ScreenSize;
		case ui::ObjScaleAnchor_Center:
			return ScreenSize * 0.5f;
	}

	return ScalePivot;
}

float ui::Obj::GetScreenScale() const
{
	return ScaleAnchor != ui::ObjScaleAnchor_None ? ui::Util::GetHUDScale() : 1.0f;
}

const mm::Mat44& ui::Obj::GetWorldMatrix() const
{
	layer::AccObj ObjAcc(LayerObj);

	return ObjAcc.GetWorldMatrix();
}

ui::Transform& ui::Obj::GetTransform()
{
	return Transform;
}

const ui::Transform& ui::Obj::GetTransform() const
{
	return Transform;
}

ui::DisplayInfo& ui::Obj::GetDisplayInfo()
{
	return DisplayInfo;
}

const ui::DisplayInfo& ui::Obj::GetDisplayInfo() const
{
	return DisplayInfo;
}

mm::Vec2i16 ui::Obj::GetPixelSize() const
{
	return DisplayInfo.GetPixelSize();
}

mm::Col4 ui::Obj::GetColorMul() const
{
	return DisplayInfo.GetColorMul();
}

mm::Col3 ui::Obj::GetColorAdd() const
{
	return DisplayInfo.GetColorAdd();
}

float ui::Obj::GetAlpha() const
{
	return DisplayInfo.GetAlpha();
}

uint16 ui::Obj::GetPriority() const
{
	return DisplayInfo.GetPriority();
}

uint32 ui::Obj::GetDuplicateIndex() const
{
	return DuplicateIndex;
}

bool ui::Obj::IsEvent() const
{
	return Flags.Test(ui::ObjFlag_Event);
}

bool ui::Obj::IsInput() const
{
	return Flags.Test(ui::ObjFlag_Input);
}

bool ui::Obj::IsControl() const
{
	return Flags.Test(ui::ObjFlag_Control);
}

bool ui::Obj::IsTerm() const
{
	return Flags.Test(ui::ObjFlag_Terminate);
}

bool ui::Obj::IsDuplicate() const
{
	return Flags.Test(ui::ObjFlag_Duplicate);
}

bool ui::Obj::IsSuspend() const
{
	return Flags.Test(ui::ObjFlag_Suspend);
}

bool ui::Obj::IsStreamImage() const
{
	return Flags.Test(ui::ObjFlag_StreamImage);
}

bool ui::Obj::IsStreamImage2() const
{
	return Flags.Test(ui::ObjFlag_StreamImage2);
}

bool ui::Obj::IsStreamImage3() const
{
	return Flags.Test(ui::ObjFlag_StreamImage3);
}

bool ui::Obj::IsStreaming() const
{
	return Flags.Test(ui::ObjFlag_Streaming);
}

bool ui::Obj::IsStreamingHide() const
{
	return Flags.Test(ui::ObjFlag_StreamingHide);
}

bool ui::Obj::IsDisp() const
{
	return DisplayInfo.IsDisp();
}

bool ui::Obj::IsSizeDirty() const
{
	return DisplayInfo.IsSizeDirty() or Transform.IsSizeDirty();
}

bool ui::Obj::IsCenter() const
{
	return DisplayInfo.IsCenter();
}

bool ui::Obj::IsMask() const
{
	return Flags.Test(ui::ObjFlag_Mask);
}

bool ui::Obj::IsLocalize() const
{
	return Flags.Test(ui::ObjFlag_Localize);
}

bool ui::Obj::IsIgnoreSize() const
{
	return Flags.Test(ui::ObjFlag_IgnoreSize);
}

bool ui::Obj::IsAlwaysInLayout() const
{
	return Flags.Test(ui::ObjFlag_AlwaysInLayout);
}

bool ui::Obj::IsNoRotation() const
{
	return Flags.Test(ui::ObjFlag_NoRotation);
}

bool ui::Obj::IsNoInputTarget() const
{
	return Flags.Test(ui::ObjFlag_NoInputTarget);
}
