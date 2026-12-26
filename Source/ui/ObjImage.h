#pragma once

#include "ui.h"

#include "Obj.h"

MM_NAMESPACE(ui)

enum ImageGaugeMode : uint32
{
	ImageGaugeMode_None,
	ImageGaugeMode_Right,
	ImageGaugeMode_Left,
	ImageGaugeMode_Down,
	ImageGaugeMode_Up,
};

class ObjImage : public ui::Obj
{
public:
	MM_RTTI_CHILD(ui::ObjImage, ui::Obj);

	static ui::ObjImage* Create(ui::ObjLayout* InLayoutObj, const void* InBinData, uint32 InStreamListHandle, bool bInMask, const ui::Name& InName);
	static ui::ObjImage* Create(ui::ObjLayout* InLayoutObj, const ui::CaptureInfo* InCaptureInfo, const ui::Name& InName);

	explicit ObjImage(layer::Obj* InLayerObj, const ui::Name& InName);
	virtual ~ObjImage() override;
	virtual ui::ObjHandle CreateDuplicate(ui::ObjHandle InLayoutHandle) const override;
	void StartAnimation(const char* InName, bool bInTimeControlMode);
	void StartAnimationIndex(uint32 InIndex, bool bInTimeControlMode);
	void StartAnimationID(uint32 InID, bool bInTimeControlMode);
	void StopAnimation();
	void SetAnimationTime(float InTime);
	void SetImageData(const void* InBinData);
	void SetImageIndex(uint32 InIndex);
	void SetMaskObj(ui::ObjImage* InImageObj);
	void SetFlipHor(bool bInEnable);
	void SetFlipVert(bool bInValue);
	void SetGaugeMode(ui::ImageGaugeMode InMode);
	void SetGaugeValue(float InValue);
	void ApplyCapture();
	uint32 GetImageIndex() const;
	uint32 GetImageCount() const;
	bool HasAnimation() const;
	float GetAnimationTime() const;
	float GetAnimationDuration() const;
	bool IsPlayingAnimation() const;
	bool IsAnimationTimeControlMode() const;
	bool IsGauge() const;

private:
	const void* BinData = nullptr;
	const ui::CaptureInfo* CaptureInfo = nullptr;
	uint32 StreamListHandle = 0;
	uint32 StreamImageIndex = 0;
	bool bAnimationTimeControl = false;
};

MM_NAMESPACE_END()
