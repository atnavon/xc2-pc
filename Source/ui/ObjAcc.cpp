#include "ObjAcc.h"

#include "ColorLibrary.h"
#include "FontManager.h"
#include "LayoutData.h"
#include "Obj.h"
#include "ObjImage.h"
#include "ObjLayout.h"
#include "ObjList.h"
#include "ObjPolygon.h"
#include "ObjScreen.h"
#include "ObjText.h"
#include "Util.h"

#include "layer/AccObj.h"
#include "layer/RenderManager.h"

#if MM_DEBUG
static ui::ObjLayout* GetRootLayoutObj(ui::ObjHandle InObjHandle)
{
	ui::Obj* Obj = ui::Util::GetObj(InObjHandle);
	ui::Obj* RootObj = nullptr;

	while (Obj)
	{
		RootObj = Obj;

		Obj = Obj->GetParentObj();
	}

	return mm::RTTI::Cast<ui::ObjLayout>(RootObj);
}

static mm::Str256 GetObjPath(ui::ObjHandle InObjHandle, ui::ObjHandle StopObjHandle)
{
	mm::Str256 Path;

	ui::Obj* Obj = ui::Util::GetObj(InObjHandle);

	while (true)
	{
		Path.Insert(0, Obj->GetName());

		if (Obj->GetHandle() == StopObjHandle)
		{
			break;
		}

		Obj = Obj->GetParentObj();

		if (Obj)
		{
			Path.Insert(0, '/');
		}
		else
		{
			break;
		}
	}

	return Path;
}

static ui::ObjHandle SearchObj(ui::ObjLayout* InLayoutObj, const ui::Name& InName)
{
	for (ui::Obj* Obj : InLayoutObj->GetObjList().GetObjects())
	{
		if (Obj->GetNameHash() == InName.NameHash)
		{
			return Obj->GetHandle();
		}

		if (mm::String::Equals(Obj->GetName(), InName.Text))
		{
			return Obj->GetHandle();
		}

		if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
		{
			if (ui::ObjHandle ObjHandle = SearchObj(LayoutObj, InName))
			{
				return ObjHandle;
			}
		}
	}

	return ui::ObjHandle();
}

static void InvalidChildWarning(ui::ObjHandle InObjHandle, const ui::Name& InName)
{
	if (ui::ObjLayout* RootLayoutObj = GetRootLayoutObj(InObjHandle))
	{
		if (ui::ObjHandle ObjHandle = SearchObj(RootLayoutObj, InName))
		{
			mm::Log::Warning("ui::ObjAcc", "Cannot find %s/*/%s", ui::Util::GetObj(InObjHandle)->GetName(), InName.Text);
			mm::Log::Warning("ui::ObjAcc", "Did you mean %s?", GetObjPath(ObjHandle, InObjHandle));

			__debugbreak();
		}
		else
		{
			mm::Log::Debug("ui::ObjAcc", "Cannot find %s/*/%s", ui::Util::GetObj(InObjHandle)->GetName(), InName.Text);
		}
	}
}
#endif

ui::ObjAcc::ObjAcc()
{
}

ui::ObjAcc::ObjAcc(ui::Obj* InObj)
{
	Handle = InObj->GetHandle();
	Obj = InObj;
}

ui::ObjAcc::ObjAcc(ui::ObjHandle InHandle)
{
	Handle = InHandle;
	Obj = ui::Util::GetObj(InHandle);
}

ui::ObjAcc::ObjAcc(ui::ObjHandle InHandle, const ui::Name& InName)
{
	if (InName)
	{
		Obj = ui::Util::SearchChildObj(InHandle, InName);

		if (Obj)
		{
			Handle = Obj->GetHandle();
		}
#if MM_DEBUG
		else
		{
			InvalidChildWarning(InHandle, InName);
		}
#endif
	}
}

void ui::ObjAcc::SetTerm()
{
	if (Obj)
	{
		Obj->SetTerm();
	}
}

void ui::ObjAcc::SetDisp(bool bInEnable)
{
	if (Obj)
	{
		Obj->SetDisp(bInEnable);
	}
}

void ui::ObjAcc::SetSuspend(bool bInEnable)
{
	if (Obj)
	{
		Obj->SetSuspend(bInEnable);
	}
}

void ui::ObjAcc::SetPosition(const mm::Vec2i16& InPosition)
{
	if (Obj)
	{
		Obj->SetPosition(InPosition);
	}
}

void ui::ObjAcc::SetPositionFrac(const mm::Vec2& InPosition)
{
	if (Obj)
	{
		Obj->SetPositionFrac(InPosition);
	}
}

void ui::ObjAcc::SetPositionCenter(const mm::Vec2i16& InPosition)
{
	if (Obj)
	{
		Obj->SetPositionCenter(InPosition);
	}
}

void ui::ObjAcc::SetPositionCenterFrac(const mm::Vec2& InPosition)
{
	if (Obj)
	{
		Obj->SetPositionCenterFrac(InPosition);
	}
}

void ui::ObjAcc::SetPositionX(int16 InX)
{
	if (Obj)
	{
		Obj->SetPosition(mm::Vec2i16(InX, Obj->GetPosition().Y));
	}
}

void ui::ObjAcc::SetPositionY(int16 InY)
{
	if (Obj)
	{
		Obj->SetPosition(mm::Vec2i16(Obj->GetPosition().X, InY));
	}
}

void ui::ObjAcc::SetScale(const mm::Vec2& InScale)
{
	if (Obj)
	{
		Obj->SetScale(InScale);
	}
}

void ui::ObjAcc::SetRotation(float InRotation)
{
	if (Obj)
	{
		Obj->SetRotation(InRotation);
	}
}

void ui::ObjAcc::SetScaleAnchor(ui::ObjScaleAnchor InAnchor)
{
	if (Obj)
	{
		Obj->SetScaleAnchor(InAnchor);
	}
}

void ui::ObjAcc::SetScalePivot(const mm::Vec2& InPivot)
{
	if (Obj)
	{
		Obj->SetScalePivot(InPivot);
	}
}

void ui::ObjAcc::SetWorldMatrix(const mm::Mat44& InMatrix)
{
	if (Obj)
	{
		Obj->SetWorldMatrix(InMatrix);
	}
}

void ui::ObjAcc::SetRenderGroup(layer::RenderGroup InGroup)
{
	if (Obj)
	{
		Obj->SetRenderGroup(InGroup);
	}
}

void ui::ObjAcc::SetColorMul(const mm::Col3& InColor)
{
	if (Obj)
	{
		Obj->SetColorMul(mm::Col4(InColor, Obj->GetAlpha()));
	}
}

void ui::ObjAcc::SetColorMul(const char* InName)
{
	if (Obj)
	{
		if (InName)
		{
			mm::Col3 Color;

			if (ui::ColorLibrary::Get().Find(InName, Color))
			{
				float Alpha = Obj->GetColorMul().A;

				Obj->SetColorMul(mm::Col4(Color, Alpha));
			}
		}
	}
}

void ui::ObjAcc::SetColorAdd(const mm::Col3& InColor)
{
	if (Obj)
	{
		Obj->SetColorAdd(InColor);
	}
}

void ui::ObjAcc::SetColorAdd(const char* InName)
{
	if (Obj)
	{
		if (InName)
		{
			mm::Col3 Color;

			if (ui::ColorLibrary::Get().Find(InName, Color))
			{
				Obj->SetColorAdd(Color);
			}
		}
	}
}

void ui::ObjAcc::SetColor(const char* InName)
{
	SetColorMul(mm::Str64::Format("%s_mul", InName));
	SetColorAdd(mm::Str64::Format("%s_add", InName));
}

void ui::ObjAcc::SetAlpha(float InAlpha)
{
	if (Obj)
	{
		Obj->SetAlpha(InAlpha);
	}
}

void ui::ObjAcc::SetPriority(uint16 InPriority)
{
	if (Obj)
	{
		Obj->SetPriority(InPriority);
	}
}

void ui::ObjAcc::SetImageIndex(uint32 InIndex)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->SetImageIndex(InIndex);
	}
}

void ui::ObjAcc::SetMaskObj(ui::ObjHandle InHandle)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->SetMaskObj(ui::Util::GetImageObj(InHandle));
	}
}

void ui::ObjAcc::SetAnimationTime(float InTime)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->SetAnimationTime(InTime);
	}
}

void ui::ObjAcc::StartAnimation(const char* InName, bool bInManualControl)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->StartAnimation(InName, bInManualControl);
	}
}

void ui::ObjAcc::StartAnimationIndex(uint32 InIndex, bool bInManualControl)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->StartAnimationIndex(InIndex, bInManualControl);
	}
}

void ui::ObjAcc::StartAnimationID(uint32 InID, bool bInManualControl)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->StartAnimationID(InID, bInManualControl);
	}
}

void ui::ObjAcc::StopAnimation()
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->StopAnimation();
	}
}

void ui::ObjAcc::SetText(const ui::Str& InText)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetText(InText);
	}
}

void ui::ObjAcc::ApplyText(const char* InText)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->ApplyText(InText);
	}
}

void ui::ObjAcc::SetTextFacePattern(const char* InName)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		uint32 FacePatternIndex;

		if (ui::FontManager::Get().GetFacePatternIndex(InName, FacePatternIndex))
		{
			TextObj->SetFacePattern(FacePatternIndex);
		}
	}
}

void ui::ObjAcc::SetTextFacePattern(uint32 InIndex)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetFacePattern(InIndex);
	}
}

void ui::ObjAcc::SetTextAlignHor(ui::TextAlignHor InAlign)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetAlignHor(InAlign);
	}
}

void ui::ObjAcc::SetTextAlignVert(ui::TextAlignVert InAlign)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetAlignVert(InAlign);
	}
}

void ui::ObjAcc::SetTextDirection(ui::TextDirection InDirection)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetDirection(InDirection);
	}
}

void ui::ObjAcc::SetBorderWeight(float InWeight)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetBorderWeight(InWeight);
	}
}

void ui::ObjAcc::SetSlopeRotation(float InRotation)
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		TextObj->SetSlopeRotation(mm::Math::DegToRad(InRotation));
	}
}

void ui::ObjAcc::SetScreenAdjusting(bool bInEnable)
{
	if (Obj)
	{
		Obj->SetScreenAdjusting(bInEnable);
	}
}

void ui::ObjAcc::SetGaugeMode(ui::ImageGaugeMode InMode)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->SetGaugeMode(InMode);
	}
}

void ui::ObjAcc::SetGaugeValue(float InValue)
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->SetGaugeValue(InValue);
	}
}

void ui::ObjAcc::SetTexFilterNearest()
{
	if (Obj)
	{
		layer::AccObj LayerAcc(Obj->GetLayerObj());

		LayerAcc.SetSamplerType(layer::SamplerType_PointRepeat);
	}
}

void ui::ObjAcc::SetTexFilterLinear()
{
	if (Obj)
	{
		layer::AccObj LayerAcc(Obj->GetLayerObj());

		LayerAcc.SetSamplerType(layer::SamplerType_LinearRepeat);
	}
}

void ui::ObjAcc::LoadDefaultColor()
{
	if (Obj)
	{
		Obj->LoadDefaultColor();
	}
}

void ui::ObjAcc::SaveDefaultColor()
{
	if (Obj)
	{
		Obj->SaveDefaultColor();
	}
}

void ui::ObjAcc::SwapMemoryBuffer()
{
	if (ui::ObjScreen* ScreenObj = mm::RTTI::Cast<ui::ObjScreen>(Obj))
	{
		ScreenObj->SwapMemoryBuffer();
	}
}

void ui::ObjAcc::ApplyCapture()
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		ImageObj->ApplyCapture();
	}
}

void ui::ObjAcc::UpdateLayoutSize()
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		LayoutObj->UpdateSize();
	}
}

void ui::ObjAcc::SetLayout(ui::ObjHandle InAttachHandle, const char* InSlotName)
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		if (ui::Obj* AttachObj = ui::Util::GetObj(InAttachHandle))
		{
			if (ui::LayoutData* LayoutData = LayoutObj->GetLayoutData())
			{
				LayoutData->AttachObj(InSlotName, AttachObj);
			}
		}
	}
}

void ui::ObjAcc::SetLayoutViewport(const mm::Recti16& InRect)
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		LayoutObj->SetViewport(InRect);
	}
}

void ui::ObjAcc::SetIgnoreSize(bool bInEnable)
{
	if (Obj)
	{
		Obj->SetIgnoreSize(bInEnable);
	}
}

void ui::ObjAcc::SetStreamImage2()
{
	if (Obj)
	{
		Obj->SetStreamImage2(true);
	}
}

void ui::ObjAcc::SetStreamImage3()
{
	if (Obj)
	{
		Obj->SetStreamImage3(true);
	}
}

ui::ObjHandle ui::ObjAcc::SearchChild(const ui::Name& InName) const
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		if (ui::ObjHandle ChildObjHandle = LayoutObj->SearchChild(InName))
		{
			return ChildObjHandle;
		}
#if MM_DEBUG
		else
		{
			InvalidChildWarning(Obj->GetHandle(), InName);
		}
#endif
	}

	return ui::ObjHandle();
}

ui::ObjHandle ui::ObjAcc::SearchDuplicatedChild(const ui::Name& InName, uint32 InDuplicateIndex) const
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		return LayoutObj->SearchDuplicatedChild(InName, InDuplicateIndex);
	}

	return ui::ObjHandle();
}

ui::ObjHandle ui::ObjAcc::SearchSibling(const ui::Name& InName) const
{
	if (Obj)
	{
		if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj->GetParentObj()))
		{
			return LayoutObj->SearchChild(InName);
		}
	}

	return ui::ObjHandle();
}

ui::ObjHandle ui::ObjAcc::Duplicate(ui::ObjHandle InLayoutHandle) const
{
	if (Obj)
	{
		return Obj->Duplicate(InLayoutHandle);
	}

	return ui::ObjHandle();
}

ui::ObjHandle ui::ObjAcc::DuplicateChild(const ui::Name& InName) const
{
	if (ui::ObjHandle ChildObjHandle = SearchChild(InName))
	{
		return ui::Util::GetObj(ChildObjHandle)->Duplicate(Handle);
	}

	return ui::ObjHandle();
}

uint32 ui::ObjAcc::CountChildren(ui::NameList InNameList) const
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		return LayoutObj->CountChildren(InNameList);
	}

	return 0;
}

ui::ObjHandle ui::ObjAcc::GetHandle() const
{
	return Handle;
}

ui::ObjHandle ui::ObjAcc::GetParentHandle() const
{
	if (Obj)
	{
		return Obj->GetParentHandle();
	}

	return ui::ObjHandle();
}

ui::Obj* ui::ObjAcc::GetObj() const
{
	return Obj;
}

const char* ui::ObjAcc::GetName() const
{
	if (Obj)
	{
		return Obj->GetName();
	}

	return nullptr;
}

uint32 ui::ObjAcc::GetNameHash() const
{
	if (Obj)
	{
		return Obj->GetNameHash();
	}

	return 0;
}

mm::Vec2i16 ui::ObjAcc::GetPosition() const
{
	if (Obj)
	{
		return Obj->GetPosition();
	}

	return mm::Vec2i16::Zero;
}

mm::Vec2i16 ui::ObjAcc::GetPositionCenter() const
{
	if (Obj)
	{
		return Obj->GetPositionCenter();
	}

	return mm::Vec2i16::Zero;
}

mm::Vec2 ui::ObjAcc::GetScale() const
{
	if (Obj)
	{
		return Obj->GetScale();
	}

	return mm::Vec2::Zero;
}

mm::Vec2i16 ui::ObjAcc::GetSize(bool bInScale) const
{
	if (Obj)
	{
		mm::Vec2i16 Size = Obj->GetPixelSize();

		if (bInScale)
		{
			Size.X = mm::Math::Trunc(Size.X * Obj->GetTransform().GetScale().X);
			Size.Y = mm::Math::Trunc(Size.Y * Obj->GetTransform().GetScale().Y);
		}

		return Size;
	}

	return mm::Vec2i16::Zero;
}

mm::Vec2i16 ui::ObjAcc::GetDisplayOffset() const
{
	if (Obj)
	{
		return Obj->GetDisplayOffset(false);
	}

	return mm::Vec2i16::Zero;
}

mm::Vec2i16 ui::ObjAcc::GetDisplayOffsetCenter() const
{
	if (Obj)
	{
		return Obj->GetDisplayOffset(true);
	}

	return mm::Vec2i16::Zero;
}

float ui::ObjAcc::GetRotation() const
{
	if (Obj)
	{
		return Obj->GetRotation();
	}

	return 0.0f;
}

mm::Vec2 ui::ObjAcc::GetScalePivot() const
{
	if (Obj)
	{
		return Obj->GetScalePivot();
	}

	return mm::Vec2::Zero;
}

float ui::ObjAcc::GetScreenScale() const
{
	if (Obj)
	{
		return Obj->GetScreenScale();
	}

	return 1.0f;
}

const mm::Mat44& ui::ObjAcc::GetWorldMatrix() const
{
	if (Obj)
	{
		return Obj->GetWorldMatrix();
	}

	return mm::Mat44::Identity;
}

mm::Recti16 ui::ObjAcc::GetRect(bool bInAbsolute, bool bInScale) const
{
	mm::Recti16 Rect = mm::Recti16::Zero;

	if (Obj)
	{
		if (bInScale)
		{
			Rect.Pos = Obj->GetPosition();
		}
		else
		{
			Rect.Pos = Obj->GetTransform().GetPosition();
		}

		Rect.Size = GetSize(bInScale);

		if (bInAbsolute)
		{
			ui::Obj* ParentObj = Obj->GetParentObj();

			while (ParentObj)
			{
				const ui::Transform& ParentTransform = ParentObj->GetTransform();
				mm::Vec2i16 ParentPos = ParentTransform.GetPosition();
				mm::Vec2 ParentScale = ParentTransform.GetScale();
				mm::Vec2i16 ParentPixelSize = ParentObj->GetPixelSize();
				mm::Vec2i16 ParentDisplayOffset = ParentObj->GetDisplayOffset(false);
				int16 ParentHalfWidth = mm::Math::Trunc(ParentPixelSize.X * ParentScale.X * 0.5f);
				int16 ParentHalfHeight = mm::Math::Trunc(ParentPixelSize.Y * ParentScale.Y * 0.5f);

				Rect.Pos += ParentPos;

				Rect.Pos.X += mm::Math::Trunc((1.0f - ParentScale.X) * (ParentPos.X + ParentDisplayOffset.X + ParentHalfWidth - Rect.Pos.X - (mm::Math::Abs(Rect.Size.X) / 2)));
				Rect.Pos.Y += mm::Math::Trunc((1.0f - ParentScale.Y) * (ParentPos.Y + ParentDisplayOffset.Y + ParentHalfHeight - Rect.Pos.Y - (mm::Math::Abs(Rect.Size.Y) / 2)));

				mm::Vec2i16 PrevSize = Rect.Size;

				Rect.Size.X = mm::Math::Trunc(Rect.Size.X * ParentScale.X);
				Rect.Size.Y = mm::Math::Trunc(Rect.Size.Y * ParentScale.Y);

				Rect.Pos.X += mm::Math::Trunc((PrevSize.X - Rect.Size.X) * 0.5f);
				Rect.Pos.Y += mm::Math::Trunc((PrevSize.Y - Rect.Size.Y) * 0.5f);

				ParentObj = ParentObj->GetParentObj();
			}
		}
	}

	return Rect;
}

mm::Recti16 ui::ObjAcc::GetLayoutRect(const char* InSlotName) const
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		if (ui::LayoutData* LayoutData = LayoutObj->GetLayoutData())
		{
			mm::Recti16 Rect;

			if (LayoutData->GetSlotRect(InSlotName, Rect))
			{
				return Rect;
			}
		}
	}

	return mm::Recti16::Zero;
}

bool ui::ObjAcc::GetLayoutRect(const char* InSlotName, mm::Recti16& OutRect) const
{
	if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
	{
		if (ui::LayoutData* LayoutData = LayoutObj->GetLayoutData())
		{
			return LayoutData->GetSlotRect(InSlotName, OutRect);
		}
	}

	return false;
}

mm::Col3 ui::ObjAcc::GetColorMul() const
{
	if (Obj)
	{
		return Obj->GetColorMul().RGB;
	}

	return mm::Col3::Black;
}

mm::Col3 ui::ObjAcc::GetColorAdd() const
{
	if (Obj)
	{
		return Obj->GetColorAdd();
	}

	return mm::Col3::Black;
}

float ui::ObjAcc::GetAlpha() const
{
	if (Obj)
	{
		return Obj->GetAlpha();
	}

	return 0.0f;
}

uint16 ui::ObjAcc::GetPriority() const
{
	if (Obj)
	{
		return Obj->GetPriority();
	}

	return 0;
}

uint32 ui::ObjAcc::GetDuplicateIndex() const
{
	if (Obj)
	{
		return Obj->GetDuplicateIndex();
	}

	return 0;
}

uint32 ui::ObjAcc::GetImageIndex() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->GetImageIndex();
	}

	return 0;
}

uint32 ui::ObjAcc::GetImageCount() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->GetImageCount();
	}

	return 0;
}

float ui::ObjAcc::GetAnimationTime() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->GetAnimationTime();
	}

	return 0.0f;
}

float ui::ObjAcc::GetAnimationDuration() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->GetAnimationDuration();
	}

	return 0.0f;
}

const ui::Str& ui::ObjAcc::GetText() const
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		return TextObj->GetText();
	}

	return ui::Str::Null();
}

const char* ui::ObjAcc::GetTextStr() const
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		return TextObj->GetTextStr();
	}

	return nullptr;
}

uint32 ui::ObjAcc::GetTextFacePattern() const
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		return TextObj->GetFacePattern();
	}

	return 0;
}

ui::TextAlignHor ui::ObjAcc::GetTextAlignHor() const
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		return TextObj->GetAlignHor();
	}

	return ui::TextAlignHor_Left;
}

ui::TextAlignVert ui::ObjAcc::GetTextAlignVert() const
{
	if (ui::ObjText* TextObj = mm::RTTI::Cast<ui::ObjText>(Obj))
	{
		return TextObj->GetAlignVert();
	}

	return ui::TextAlignVert_Bottom;
}

ui::Shape* ui::ObjAcc::GetShape() const
{
	if (ui::ObjPolygon* PolygonObj = mm::RTTI::Cast<ui::ObjPolygon>(Obj))
	{
		return PolygonObj->GetShape();
	}

	return nullptr;
}

ui::PolygonShapeType ui::ObjAcc::GetShapeType() const
{
	if (ui::ObjPolygon* PolygonObj = mm::RTTI::Cast<ui::ObjPolygon>(Obj))
	{
		return PolygonObj->GetShapeType();
	}

	return ui::PolygonShapeType_None;
}

void* ui::ObjAcc::GetMemoryBuffer() const
{
	if (ui::ObjScreen* ScreenObj = mm::RTTI::Cast<ui::ObjScreen>(Obj))
	{
		return ScreenObj->GetMemoryBuffer();
	}

	return nullptr;
}

uint32 ui::ObjAcc::GetRenderIndex() const
{
	if (ui::ObjScreen* ScreenObj = mm::RTTI::Cast<ui::ObjScreen>(Obj))
	{
		return ScreenObj->GetRenderIndex();
	}

	return 0;
}

bool ui::ObjAcc::IsControl() const
{
	if (Obj)
	{
		return Obj->IsControl();
	}

	return false;
}

bool ui::ObjAcc::IsTerm() const
{
	if (Obj)
	{
		return Obj->IsTerm();
	}

	return true;
}

bool ui::ObjAcc::IsDuplicate() const
{
	if (Obj)
	{
		return Obj->IsDuplicate();
	}

	return false;
}

bool ui::ObjAcc::IsDisp() const
{
	if (Obj)
	{
		return Obj->IsDisp();
	}

	return false;
}

bool ui::ObjAcc::IsIgnoreSize() const
{
	if (Obj)
	{
		return Obj->IsIgnoreSize();
	}

	return false;
}

bool ui::ObjAcc::IsAlwaysInLayout() const
{
	if (Obj)
	{
		return Obj->IsAlwaysInLayout();
	}

	return false;
}

bool ui::ObjAcc::IsNoInputTarget() const
{
	if (Obj)
	{
		return Obj->IsNoInputTarget();
	}

	return false;
}

bool ui::ObjAcc::IsImage() const
{
	if (Obj)
	{
		switch (Obj->GetType())
		{
			case ui::ObjType_Image:
			case ui::ObjType_Screen:
			case ui::ObjType_Polygon:
				return true;
		}
	}

	return false;
}

bool ui::ObjAcc::IsText() const
{
	if (Obj)
	{
		return Obj->GetType() == ui::ObjType_Text;
	}

	return false;
}

bool ui::ObjAcc::IsLayout() const
{
	if (Obj)
	{
		return Obj->GetType() == ui::ObjType_Layout;
	}

	return false;
}

bool ui::ObjAcc::IsStreamImage() const
{
	if (Obj)
	{
		return Obj->IsStreamImage();
	}

	return false;
}

bool ui::ObjAcc::IsStreamImage2() const
{
	if (Obj)
	{
		return Obj->IsStreamImage2();
	}

	return false;
}

bool ui::ObjAcc::IsStreamImage3() const
{
	if (Obj)
	{
		return Obj->IsStreamImage3();
	}

	return false;
}

bool ui::ObjAcc::IsStreaming() const
{
	if (Obj)
	{
		return Obj->IsStreaming();
	}

	return false;
}

bool ui::ObjAcc::HasAnimation() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->HasAnimation();
	}

	return false;
}

bool ui::ObjAcc::IsPlayingAnimation() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->IsPlayingAnimation();
	}

	return false;
}

bool ui::ObjAcc::IsAnimationTimeControlMode() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->IsAnimationTimeControlMode();
	}

	return false;
}

bool ui::ObjAcc::IsGauge() const
{
	if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
	{
		return ImageObj->IsGauge();
	}

	return false;
}
