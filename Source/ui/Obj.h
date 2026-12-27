#pragma once

#include "ui.h"

#include "DisplayInfo.h"
#include "Transform.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(ui)

enum ObjType : uint8
{
	ObjType_None = 0,
	ObjType_Text = 1,
	ObjType_Image = 2,
	ObjType_Layout = 3,
	ObjType_Screen = 4,
	ObjType_Polygon = 5,
	ObjType_ImageDataOnly = 6,
	ObjType_LayoutDataOnly = 7,
	ObjType_FontFamily = 8,
	ObjType_FontStyleSet = 9,
	ObjType_MSProj = 10,
};

enum ObjFlag : uint8
{
	ObjFlag_Control,
	ObjFlag_Event,
	ObjFlag_Input,
	ObjFlag_Terminate,
	ObjFlag_Duplicate,
	ObjFlag_StreamImage,
	ObjFlag_Streaming,
	ObjFlag_NoInputTarget,
	ObjFlag_NoRotation,
	ObjFlag_ScreenAdjusting,
	ObjFlag_AlwaysInLayout,
	ObjFlag_IgnoreSize,
	ObjFlag_Mask,
	ObjFlag_Suspend,
	ObjFlag_Localize,
	ObjFlag_StreamImage2,
	ObjFlag_StreamImage3,
	ObjFlag_StreamingHide,
	ObjFlag_COUNT,
};

MM_ENUM_BITMAP(ObjFlag, ObjFlags);

class Obj : public mm::RefObj
{
public:
	MM_RTTI(ui::Obj);

	explicit Obj(layer::Obj* InLayerObj, const ui::Name& InName, ui::ObjType InType);
	virtual ~Obj() override;
	virtual void Initialize();
	virtual void SetTerm();
	virtual void Update();
	virtual void Apply();
	virtual mm::Vec2i16 GetDisplayOffset(bool bInCenter) const;
	virtual mm::Vec2 GetTransformOffset() const;
	virtual ui::ObjHandle CreateDuplicate(ui::ObjHandle InLayoutHandle) const = 0;
	ui::ObjHandle Duplicate(ui::ObjHandle InLayoutHandle);
	void ClearSizeDirty();
	void ApplyTransform();
	void ApplyDisplayInfo(float InAlpha);
	void ImportTransform();
	void ImportDisplayInfo();
	void ImportDisplaySize();
	void LoadDefaultColor();
	void SaveDefaultColor();
	void UpdatePlugins();
	void AttachPlugin(ui::ObjPlugin* InPlugin);
	void DetachPlugin(ui::ObjPlugin* InPlugin);
	void RegisterParam(ui::ObjParam* InParam);
	void UnregisterParam(ui::ObjParam* InParam);
	void SetControl(bool bInEnable);
	void SetEvent(bool bInEnable);
	void SetInput(bool bInEnable);
	void SetSuspend(bool bInEnable);
	void SetDuplicate(bool bInEnable);
	void SetLocalize(bool bInEnable);
	void SetStreamImage(bool bInEnable);
	void SetStreamImage2(bool bInEnable);
	void SetStreamImage3(bool bInEnable);
	void SetStreaming(bool bInEnable);
	void SetStreamingHide(bool bInEnable);
	void SetScreenAdjusting(bool bInEnable);
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetPositionFrac(const mm::Vec2& InPosition);
	void SetPositionCenter(const mm::Vec2i16& InPosition);
	void SetPositionCenterFrac(const mm::Vec2& InPosition);
	void SetScale(const mm::Vec2& InScale);
	void SetRotation(float InRotation);
	void SetScaleAnchor(ui::ObjScaleAnchor InAnchor);
	void SetScalePivot(const mm::Vec2& InPivot);
	void SetWorldMatrix(const mm::Mat44& InMatrix);
	void SetRenderGroup(layer::RenderGroup InGroup);
	void SetIgnoreSize(bool bInEnable);
	void SetAlwaysInLayout(bool bInEnable);
	void SetNoRotation(bool bInEnable);
	void SetNoInputTarget(bool bInEnable);
	void SetMask(bool bInEnable);
	void SetDisp(bool bInEnable);
	void SetCenter(bool bInEnable);
	void SetPriority(uint16 InPriority);
	void SetParent(ui::ObjHandle InHandle);
	void SetColorMul(const mm::Col4& InColor);
	void SetColorAdd(const mm::Col3& InColor);
	void SetAlpha(float InAlpha);
	void SetBlendAdd(bool bInEnable);
	void SetColorLinkObj(ui::Obj* InObj);
	ui::ObjType GetType() const;
	ui::ObjHandle GetHandle() const;
	uint32 GetNameHash() const;
	const char* GetName() const;
	layer::Obj* GetLayerObj() const;
	ui::ObjHandle GetParentHandle() const;
	ui::Obj* GetParentObj() const;
	mm::Vec2i16 GetPosition() const;
	mm::Vec2i16 GetPositionCenter() const;
	mm::Vec2 GetScale() const;
	float GetRotation() const;
	mm::Vec2 GetScalePivot() const;
	float GetScreenScale() const;
	const mm::Mat44& GetWorldMatrix() const;
	ui::Transform& GetTransform();
	const ui::Transform& GetTransform() const;
	ui::DisplayInfo& GetDisplayInfo();
	const ui::DisplayInfo& GetDisplayInfo() const;
	mm::Vec2i16 GetPixelSize() const;
	mm::Col4 GetColorMul() const;
	mm::Col3 GetColorAdd() const;
	float GetAlpha() const;
	uint16 GetPriority() const;
	uint32 GetDuplicateIndex() const;
	bool IsEvent() const;
	bool IsInput() const;
	bool IsControl() const;
	bool IsTerm() const;
	bool IsDuplicate() const;
	bool IsSuspend() const;
	bool IsStreamImage() const;
	bool IsStreamImage2() const;
	bool IsStreamImage3() const;
	bool IsStreaming() const;
	bool IsStreamingHide() const;
	bool IsDisp() const;
	bool IsSizeDirty() const;
	bool IsCenter() const;
	bool IsMask() const;
	bool IsLocalize() const;
	bool IsIgnoreSize() const;
	bool IsAlwaysInLayout() const;
	bool IsNoRotation() const;
	bool IsNoInputTarget() const;

	template <typename TType>
	TType* GetPlugin() const
	{
		for (ui::ObjPlugin* Plugin : Plugins)
		{
			if (TType* TypedPlugin = mm::RTTI::Cast<TType>(Plugin))
			{
				return TypedPlugin;
			}
		}

		return nullptr;
	}

protected:
	MM_INTRUSIVE_LIST_OBJ(ui::Obj);
	ui::ObjFlags Flags;
	ui::Transform Transform;
	ui::DisplayInfo DisplayInfo;
	layer::Obj* LayerObj = nullptr;
	ui::ObjType Type = ui::ObjType_None;
	ui::ObjScaleAnchor ScaleAnchor = ui::ObjScaleAnchor_None;
	mm::Vec2 ScalePivot = mm::Vec2::Zero;
	ui::ObjHandle Handle;
	ui::ObjHandle ParentHandle;
	uint32 NameHash = 0;
	uint32 DuplicateIndex = 0;
	uint32 DuplicateCount = 0;
	mm::IntrusiveList<ui::ObjPlugin> Plugins;
	mm::IntrusiveList<ui::ObjParam> Params;
	mm::Str32 Name;
};

MM_NAMESPACE_END()
