#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class ObjAcc
{
public:
	ObjAcc();
	explicit ObjAcc(ui::Obj* InObj);
	explicit ObjAcc(ui::ObjHandle InHandle);
	explicit ObjAcc(ui::ObjHandle InHandle, const ui::Name& InName);
	void SetTerm();
	void SetDisp(bool bInEnable);
	void SetSuspend(bool bInEnable);
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetPositionFrac(const mm::Vec2& InPosition);
	void SetPositionCenter(const mm::Vec2i16& InPosition);
	void SetPositionCenterFrac(const mm::Vec2& InPosition);
	void SetPositionX(int16 InX);
	void SetPositionY(int16 InY);
	void SetScale(const mm::Vec2& InScale);
	void SetRotation(float InRotation);
	void SetScaleAnchor(ui::ObjScaleAnchor InAnchor);
	void SetScalePivot(const mm::Vec2& InPivot);
	void SetWorldMatrix(const mm::Mat44& InMatrix);
	void SetRenderGroup(layer::RenderGroup InGroup);
	void SetColorMul(const mm::Col3& InColor);
	void SetColorMul(const char* InName);
	void SetColorAdd(const mm::Col3& InColor);
	void SetColorAdd(const char* InName);
	void SetColor(const char* InName);
	void SetAlpha(float InAlpha);
	void SetPriority(uint16 InPriority);
	void SetImageIndex(uint32 InIndex);
	void SetMaskObj(ui::ObjHandle InHandle);
	void SetAnimationTime(float InTime);
	void StartAnimation(const char* InName, bool bInManualControl = false);
	void StartAnimationIndex(uint32 InIndex, bool bInManualControl = false);
	void StartAnimationID(uint32 InID, bool bInManualControl = false);
	void StopAnimation();
	void SetText(const ui::Str& InText);
	void ApplyText(const char* InText);
	void SetTextFacePattern(const char* InName);
	void SetTextFacePattern(uint32 InIndex);
	void SetTextAlignHor(ui::TextAlignHor InAlign);
	void SetTextAlignVert(ui::TextAlignVert InAlign);
	void SetTextDirection(ui::TextDirection InDirection);
	void SetBorderWeight(float InWeight);
	void SetSlopeRotation(float InRotation);
	void SetScreenAdjusting(bool bInEnable);
	void SetGaugeMode(ui::ImageGaugeMode InMode);
	void SetGaugeValue(float InValue);
	void SetTexFilterNearest();
	void SetTexFilterLinear();
	void LoadDefaultColor();
	void SaveDefaultColor();
	void SwapMemoryBuffer();
	void ApplyCapture();
	void UpdateLayoutSize();
	void SetLayout(ui::ObjHandle InAttachHandle, const char* InSlotName);
	void SetLayoutViewport(const mm::Recti16& InRect);
	void SetIgnoreSize(bool bInEnable);
	void SetStreamImage2();
	void SetStreamImage3();
	ui::ObjHandle SearchChild(const ui::Name& InName) const;
	ui::ObjHandle SearchDuplicatedChild(const ui::Name& InName, uint32 InDuplicateIndex) const;
	ui::ObjHandle SearchSibling(const ui::Name& InName) const;
	ui::ObjHandle Duplicate(ui::ObjHandle InLayoutHandle) const;
	ui::ObjHandle DuplicateChild(const ui::Name& InName) const;
	uint32 CountChildren(ui::NameList InNameList) const;
	ui::ObjHandle GetHandle() const;
	ui::ObjHandle GetParentHandle() const;
	ui::Obj* GetObj() const;
	const char* GetName() const;
	uint32 GetNameHash() const;
	mm::Vec2i16 GetPosition() const;
	mm::Vec2i16 GetPositionCenter() const;
	mm::Vec2 GetScale() const;
	mm::Vec2i16 GetSize(bool bInScale) const;
	mm::Vec2i16 GetDisplayOffset() const;
	mm::Vec2i16 GetDisplayOffsetCenter() const;
	float GetRotation() const;
	mm::Vec2 GetScalePivot() const;
	float GetScreenScale() const;
	const mm::Mat44& GetWorldMatrix() const;
	mm::Recti16 GetRect(bool bInAbsolute, bool bInScale) const;
	mm::Recti16 GetLayoutRect(const char* InSlotName) const;
	bool GetLayoutRect(const char* InSlotName, mm::Recti16& OutRect) const;
	mm::Col3 GetColorMul() const;
	mm::Col3 GetColorAdd() const;
	float GetAlpha() const;
	uint16 GetPriority() const;
	uint32 GetDuplicateIndex() const;
	uint32 GetImageIndex() const;
	uint32 GetImageCount() const;
	float GetAnimationTime() const;
	float GetAnimationDuration() const;
	const ui::Str& GetText() const;
	const char* GetTextStr() const;
	uint32 GetTextFacePattern() const;
	ui::TextAlignHor GetTextAlignHor() const;
	ui::TextAlignVert GetTextAlignVert() const;
	ui::Shape* GetShape() const;
	ui::PolygonShapeType GetShapeType() const;
	void* GetMemoryBuffer() const;
	uint32 GetRenderIndex() const;
	bool IsControl() const;
	bool IsTerm() const;
	bool IsDuplicate() const;
	bool IsDisp() const;
	bool IsIgnoreSize() const;
	bool IsAlwaysInLayout() const;
	bool IsNoInputTarget() const;
	bool IsImage() const;
	bool IsText() const;
	bool IsLayout() const;
	bool IsStreamImage() const;
	bool IsStreamImage2() const;
	bool IsStreamImage3() const;
	bool IsStreaming() const;
	bool HasAnimation() const;
	bool IsPlayingAnimation() const;
	bool IsAnimationTimeControlMode() const;
	bool IsGauge() const;

	MM_FORCEINLINE operator ui::ObjHandle() const
	{
		return Handle;
	}

	MM_NODISCARD MM_FORCEINLINE ui::ObjAcc operator[](const ui::Name& InName) const
	{
		return ui::ObjAcc(Handle, InName);
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return Obj;
	}

private:
	ui::ObjHandle Handle;
	ui::Obj* Obj = nullptr;
};

MM_NAMESPACE_END()
