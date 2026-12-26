#pragma once

#include "gf.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gf)

enum GfMenuAdapterPluginType : uint32
{
	GfMenuAdapterPluginType_Number,
	GfMenuAdapterPluginType_Image,
	GfMenuAdapterPluginType_Text,
	GfMenuAdapterPluginType_Disp,
	GfMenuAdapterPluginType_Position,
	GfMenuAdapterPluginType_WorldPosition,
	GfMenuAdapterPluginType_Offset,
	GfMenuAdapterPluginType_Time,
	GfMenuAdapterPluginType_Color,
	GfMenuAdapterPluginType_Pattern,
};

struct GfMenuAdapterPluginParams
{
	GfMenuAdapterPluginType Type;
	union
	{
		struct
		{
			int32 Min;
			int32 Max;
		} Number;
		struct
		{
			ui::ObjTimeFormat Mode;
		} Time;
	};
};

enum GfMenuAdapterFlag : uint8
{
	GfMenuAdapterFlag_Dirty,
	GfMenuAdapterFlag_AutoUpdate,
	GfMenuAdapterFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuAdapterFlag, GfMenuAdapterFlags);

enum GfMenuAdapterCompare : uint32
{
	GfMenuAdapterCompare_Equal,
	GfMenuAdapterCompare_Less,
	GfMenuAdapterCompare_Greater,
};

class GfMenuAdapter : public mm::NoCopy
{
public:
	static ui::ObjPlugin* CreatePlugin(ui::ObjHandle InObjHandle, const GfMenuAdapterPluginParams& InParams);

	explicit GfMenuAdapter(ui::ObjPlugin* InPlugin, bool bInAlwaysActive, bool bInAutoUpdate);
	virtual ~GfMenuAdapter();
	virtual void Update(const fw::UpdateInfo& InUpdateInfo);
	GfMenuAdapterCompare Compare(GfMenuAdapter* InAdapter);
	bool IsTerminate() const;
	bool IsUpdate() const;
	void SetUpdate();
	void SetDisp(bool bInEnable);
	void SetDispFadeMode(float InDuration);
	void SetDispSuspendMode(bool bInEnable);
	void SetDispReverseMode(bool bInEnable);
	void SetDispAlphaMode(bool bInEnable);
	void SetNumberMax(int32 InMax);
	void SetNumberMin(int32 InMin);
	void SetNumber(int32 InValue);
	void SetNumberInterpolateMode(float InDuration);
	void SetNumberReverseMode(bool bInReverse);
	void SetNumberRewrite(GfMenuRewriteNumber* InRewriteNumber);
	void SetText(const ui::Str& InText);
	void SetTextFacePattern(const char* InName);
	void SetTime(const mm::DateTime& InTime);
	void SetElapsedTime(const GfElapsedTime& InTime);
	void SetLinkDispObjHandle(ui::ObjHandle InHandle);
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetPositionFrac(const mm::Vec2& InPosition);
	void SetPositionOffsetMode(ui::ObjPositionOffsetMode InMode);
	void SetPositionScreenAdjust(bool bInEnable);
	void SetPositionScreenAdjustSize(const mm::Vec2i16& InSize);
	void SetPositionScreenAdjustSizeOffset(const mm::Vec2i16& InOffset);
	void SetPositionRenderWorld(bool bInEnable);
	bool IsPositionScreenAdjust() const;
	void SetWorldPosition(const mm::Vec3& InPosition);
	void SetOffsetTargetPosition(const mm::Vec2i16& InPosition);
	void SetOffsetTargetPositionFrac(const mm::Vec2& InPosition);
	void SetOffsetLimit(const mm::Vec2i16& InLimit);
	void SetColor(const char* InName);
	void SetColorMul(const char* InName);
	void SetColorAdd(const char* InName);
	void SetColorMode(ui::ObjColorMode InMode);
	int32 GetNumber() const;
	int32 GetNumberMin() const;
	int32 GetNumberMax() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(GfMenuAdapter);
	GfMenuAdapterFlags Flags;
	mm::Ref<ui::ObjPlugin> Plugin;
	mm::Ref<GfMenuRewriteNumber> RewriteNumber;
	ui::ObjHandle LinkDispObjHandle;
};

MM_NAMESPACE_END()
