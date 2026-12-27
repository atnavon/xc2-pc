#pragma once

#include "layer.h"

#include "Base.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

enum ObjFlag : uint8
{
	ObjFlag_InitResources,
	ObjFlag_Number,
	ObjFlag_Viewport,
	ObjFlag_Action,
	ObjFlag_ActionLoop,
	ObjFlag_ActionPause,
	ObjFlag_Space3D,
	ObjFlag_WorldSpace,
	ObjFlag_ReleaseWorldSpaceUniformBlock,
	ObjFlag_SkipRender,
	ObjFlag_Disp,
	ObjFlag_Transparent,
	ObjFlag_FlipHor,
	ObjFlag_FlipVert,
	ObjFlag_COUNT,
};

MM_ENUM_BITMAP(ObjFlag, ObjFlags);

enum ObjUpdateFlag : uint8
{
	ObjUpdateFlag_Release,
	ObjUpdateFlag_SecondTextureRelease,
	ObjUpdateFlag_Position,
	ObjUpdateFlag_Scale,
	ObjUpdateFlag_Rotation,
	ObjUpdateFlag_Anchor,
	ObjUpdateFlag_ScreenScale,
	ObjUpdateFlag_ColorMul,
	ObjUpdateFlag_ColorAdd,
	ObjUpdateFlag_DispEnable,
	ObjUpdateFlag_DispDisable,
	ObjUpdateFlag_UVParams,
	ObjUpdateFlag_NoPriorityTable,
	ObjUpdateFlag_ActionPauseEnable,
	ObjUpdateFlag_ActionPauseDisable,
	ObjUpdateFlag_ActionLoopEnable,
	ObjUpdateFlag_ActionLoopDisable,
	ObjUpdateFlag_ActionEnable,
	ObjUpdateFlag_ActionDisable,
	ObjUpdateFlag_WorldMatrix,
	ObjUpdateFlag_FlipHorEnable,
	ObjUpdateFlag_FlipVertEnable,
	ObjUpdateFlag_FlipHorDisable,
	ObjUpdateFlag_FlipVertDisable,
	ObjUpdateFlag_PixelSize,
	ObjUpdateFlag_CenterMode,
	ObjUpdateFlag_Priority,
	ObjUpdateFlag_COUNT,
};

MM_ENUM_BITMAP(ObjUpdateFlag, ObjUpdateFlags);

enum Space : uint8
{
	Space_Screen2D,
	Space_Screen3D,
	Space_World3D,
};

enum RenderGroup : uint8
{
	RenderGroup_UI,
	RenderGroup_World,
	RenderGroup_Fade,
	RenderGroup_COUNT,
};

MM_ENUM_BITMAP(RenderGroup, RenderGroups);

enum CenterMode : uint8
{
	CenterMode_Up,
	CenterMode_Down,
	CenterMode_Center,
};

enum BlendMode : uint8
{
	BlendMode_Def,
	BlendMode_Add,
	BlendMode_Sub,
	BlendMode_Mul,
	BlendMode_None,
	BlendMode_Swf,
};

struct Matrix
{
	mm::Vec2 O;
	mm::Vec2 S;
	mm::Vec2 U;
	float ScreenScale = 1.0f;
};

struct Transform
{
	mm::Vec2 Position = mm::Vec2::Zero;
	float Rotation = 0.0f;
	mm::Vec2 Scale = mm::Vec2::One;
	mm::Vec2 Anchor = mm::Vec2::Zero;
	mm::Vec2 ScreenPivot = mm::Vec2::Zero;
	float ScreenScale = 1.0f;
};

struct Color
{
	mm::Col4 Mul = mm::Col4(1.0f);
	mm::Col3 Add = mm::Col3(0.0f);
};

struct ClipRect
{
	float Right = 1.0f;
	float Top = 1.0f;
	float Left = 0.0f;
	float Bottom = 0.0f;
};

struct RenderParams
{
	mm::Vec2i16 PixelPos = mm::Vec2i16::Zero;
	mm::Vec2i16 PixelSize = mm::Vec2i16(1);
	layer::CenterMode CenterMode = layer::CenterMode_Up;
};

struct UvParams
{
	float OffsetU = 0.0f;
	float OffsetV = 0.0f;
	float ScaleU = 1.0f;
	float ScaleV = 1.0f;
	float Rotation = 0.0f;
};

enum ViewportFlag : uint8
{
	ViewportFlag_Clear,
	ViewportFlag_COUNT,
};

MM_ENUM_BITMAP(ViewportFlag, ViewportFlags);

struct View
{
	mm::Recti16 ViewportRect = mm::Recti16::Zero;
	layer::ViewportFlags Flags;
	grlib::ColorTarget* RenderTarget = nullptr;
	grlib::Buffer2* UniformBlock = nullptr;
	mm::Col4 ClearColor = mm::Col4::Transparent;
};

struct UpdateInfo
{
	bool bRender;
	const layer::Matrix* Matrix;
	const layer::Color* Color;
	mm::Mat44 WorldMatrix;
	layer::Space Space;
	layer::BlendMode BlendMode;
	layer::ClipRect ClipRect;
	layer::ObjTopMask* MaskObj;
};

class Obj : public layer::Base
{
public:
	Obj();
	virtual ~Obj() override;
	virtual void Release() override;
	virtual void InitResources();
	virtual void Update(layer::SortManager& InSortManager, layer::View* InView);
	virtual void UpdateBegin(layer::UpdateInfo& InUpdateInfo, layer::View* InView);
	virtual void UpdateEnd(layer::UpdateInfo& InUpdateInfo, layer::View* InView);
	virtual void Render();
	virtual void UpdateSetup();
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor);
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D);
	virtual layer::RenderGroups GetRenderGroups(layer::RenderGroup InParentGroup) const;
	void UpdateTransform();
	void UpdateParamsUniformBlock(grlib::Buffer2* InUniformBlock, const layer::Matrix& InMatrix, const layer::Color& InColor, grlib::ColorTarget* InOutputTarget);
	void UpdateSpace(layer::Space InSpace, const mm::Mat44& InWorldMatrix);
	void UpdateControlSpeed();
	void UpdateAnimation();
	void CreateSecondTexture(const void* InBinData);
	void ReleaseSecondTexture();
	layer::SecondTextureParams* GetSecondTexture() const;
	void SetPosition(const mm::Vec2& InPosition);
	void SetScale(const mm::Vec2& InScale);
	void SetRotation(float InRotation);
	void SetAnchor(const mm::Vec2& InAnchor);
	void SetScreenScale(const mm::Vec2& InPivot, float InScale);
	void SetWorldMatrix(const mm::Mat44& InMatrix);
	void SetInitialPositionScale(const mm::Vec2& InPosition, const mm::Vec2& InScale);
	void SetColorMul(const mm::Col4& InColor);
	void SetColorAdd(const mm::Col3& InColor);
	void SetDisp(bool bInEnable);
	void SetPriority(uint16 InPriority);
	void SetBlendMode(layer::BlendMode InMode);
	void SetSamplerType(layer::SamplerType InType);
	void SetCenterMode(layer::CenterMode InMode);
	void SetPixelSize(const mm::Vec2i16& InSize);
	void SetMask(layer::ObjTopMask* InMaskObj);
	void SetSpace(layer::Space InSpace);
	void SetRenderGroup(layer::RenderGroup InGroup);
	void SetFlipHor(bool bInFlip);
	void SetFlipVert(bool bInFlip);
	void SetDebugName(const char* InName);
	bool IsRelease() const;
	bool IsDisp() const;
	bool IsRender() const;
	bool IsClip() const;
	mm::Vec2 GetPosition() const;
	mm::Vec2 GetScale() const;
	float GetRotation() const;
	mm::Vec2 GetAnchor() const;
	const mm::Mat44& GetWorldMatrix() const;
	mm::Col4 GetColorMul() const;
	mm::Col3 GetColorAdd() const;
	uint16 GetPriority() const;
	layer::BlendMode GetBlendMode() const;
	layer::CenterMode GetCenterMode() const;
	mm::Vec2i16 GetPixelSize() const;
	layer::RenderGroup GetRenderGroup(layer::RenderGroup InParentGroup) const;

protected:
	MM_INTRUSIVE_LIST_OBJ(layer::Obj);
	layer::ObjFlags ObjFlags;
	layer::ObjUpdateFlags UpdateFlags_Dbl[2];
	mm::Mat44 WorldMatrices_Dbl[2] = { mm::Mat44::Identity, mm::Mat44::Identity };
	uint16 PendingPriority_Dbl[2] = {};
	uint16 Priority = 0;
	uint8 WorldMatrixDblNow = 0;
	bool bSwf = false;
	layer::Matrix Matrix;
	layer::Space Space = layer::Space_Screen2D;
	layer::RenderGroup RenderGroup = layer::RenderGroup_UI;
	layer::BlendMode PendingBlendMode = layer::BlendMode_Swf;
	layer::BlendMode BlendMode = layer::BlendMode_Swf;
	layer::SamplerType SamplerType;
	layer::Transform PendingTransform_Dbl[2];
	layer::Transform Transform;
	layer::Color PendingColor_Dbl[2];
	layer::Color Color;
	layer::ClipRect ClipRect;
	layer::RenderParams PendingRenderParams_Dbl[2];
	layer::RenderParams RenderParams;
	layer::UvParams PendingUvParams_Dbl[2];
	layer::UvParams UvParams;
	float PendingControlSpeed = 1.0f;
	float ControlSpeed = 1.0f;
	uint16 PendingActionIndex_Dbl[2] = {};
	float Depth = 0.0f;
	float ViewDistance = 0.0f;
	grlib::Buffer2* WorldSpaceUniformBlock = nullptr;
	layer::SecondTextureParams* PendingSecondTextureParams_Dbl[2] = {};
	layer::SecondTextureParams* SecondTextureParams = nullptr;
	layer::ObjTopMask* PendingMaskObj = nullptr;
	layer::ObjTopMask* MaskObj = nullptr;
#if MM_DEBUG
	mm::Str32 DebugName;
#endif
};

MM_NAMESPACE_END()
