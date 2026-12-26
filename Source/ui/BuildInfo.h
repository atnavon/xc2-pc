#pragma once

#include "ui.h"

#include "mm/FixedArray.h"

MM_NAMESPACE(ui)

struct BuildInfoObj
{
	int8 Type = 0;
	ui::Name Name;
	mm::Vec2i16 Offset = mm::Vec2i16::Zero;
	mm::Vec2 Scale = mm::Vec2::One;
	int16 Rotation = 0;
	float Alpha = 1.0f;
	int16 Priority = 0;
	bool bHide = false;
	bool bLocalize = false;
	bool bDLC = false;
	bool bSaveDefaultColor = false;
	bool bIgnoreSize = false;
	ui::Name ColorLink;
	ui::Name MaskLink;
	ui::Name Parent;
	const char* AttachLayout = nullptr;
	const char* ColorMul = nullptr;
	const char* ColorAdd = nullptr;
	int8 BlendType = 0;
	const char* Resource = nullptr;
	const char* ImageList = nullptr;
	int32 ImageIndex = NO_INDEX;
	bool bImageCapture = false;
	int32 ImageCaptureWidth = 0;
	int32 ImageCaptureHeight = 0;
	bool bImageFlipHor = false;
	bool bImageFlipVert = false;
	bool bImageMask = false;
	int32 ScreenWidth = 0;
	int32 ScreenHeight = 0;
	bool bScreenOnMemory = false;
	uint32 TextId = 0;
	uint8 TextAlignHor = 0;
	uint8 TextAlignVert = 0;
	float TextBorderWeight = 0.0f;
	int32 TextSlopeRotation = 0;
	const char* TextFacePattern = nullptr;
	uint8 TextPropertyId = 0;
	uint16 PolyShapeType = 0;
	uint16 PolyShapeFaceVertexCount = 0;
	uint16 PolyShapeRingDiv = 0;
	uint16 PolyShapeRingWidth = 0;
	const char* PolyParticleName = nullptr;
	uint8 InputType = 0;
	uint16 InputId = 0;
	bool bInputDisable = false;
};

class BuildInfo : public mm::NoCopy
{
public:
	BuildInfo();
	virtual ~BuildInfo();
	virtual void Update();
	virtual bool IsReady() const;
	virtual bool IsValid() const;
	virtual uint32 GetObjCount() const = 0;
	virtual ui::BuildInfoObj GetObjBuildInfo(uint32 InIndex) const = 0;
	virtual const char* GetName() const = 0;

private:
};

MM_NAMESPACE_END()
