#pragma once

#include "ui.h"

#include "Control.h"
#include "ControlMethodAlpha.h"
#include "ControlMethodBrightness.h"
#include "ControlMethodColorAdd.h"
#include "ControlMethodColorMul.h"
#include "ControlMethodMotion.h"
#include "ControlMethodPosition.h"
#include "ControlMethodRotation.h"
#include "ControlMethodScale.h"
#include "DisplayInfo.h"
#include "Transform.h"

#include "mm/Counter.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

enum ControlSlotFlags : uint32
{
	ControlSlotFlag_None = 0x0,
	ControlSlotFlag_EndRelease = 0x1,
	ControlSlotFlag_EndTerminate = 0x2,
	ControlSlotFlag_EndHide = 0x4,
	ControlSlotFlag_EndDefault = 0x8,
};

struct ControlSlot
{
	ui::Control Control;
	ui::ControlHandle Handle;
	ui::ObjHandle ObjHandle;
	ui::ObjHandle EventObjHandle;
	int32 EventParam = 0;
	float DelayTime = 0.0f;
	ui::ControlSlotFlags Flags = ui::ControlSlotFlag_None;
	mm::FixedCounter<uint32, 1, 0xFFFFFF> HandleCounter;
	bool bLooping = false;
	mm::Ref<ui::Obj> Obj;
	ui::Transform DefaultTransform;
	ui::DisplayInfo DefaultDisplayInfo;
	mm::InlineVector<ui::ControlMethodInfo, 5> MethodInfos;
	ui::ControlMethodAlpha AlphaMethod;
	ui::ControlMethodColorMul ColorMulMethod;
	ui::ControlMethodColorAdd ColorAddMethod;
	ui::ControlMethodBrightness BrightnessMethod;
	ui::ControlMethodPosition PositionMethod;
	ui::ControlMethodScale ScaleMethod;
	ui::ControlMethodRotation RotationMethod;
	ui::ControlMethodMotion MotionMethod;
};

class ControlManager : public mm::PtrSingleton<ui::ControlManager>
{
public:
	ControlManager();
	virtual ~ControlManager() override;
	void Update(float InDeltaTime);
	void AddObj(ui::ControlObj* InControlObj);
	void AddUpdater(ui::IControlUpdater* InUpdater);
	void RemoveUpdater(ui::IControlUpdater* InUpdater);
	ui::ControlHandle Find(ui::ObjHandle InObjHandle) const;
	ui::ControlHandle Reserve(ui::ObjHandle InObjHandle, bool bInLooping);
	void Release(ui::ControlHandle InHandle);
	void Start(ui::ControlHandle InHandle, float InDuration, ui::ControlSlotFlags InFlags, int32 InEventParam);
	void Stop(ui::ControlHandle InHandle, bool bInRelease, bool bInEvent);
	void SetDefault(ui::ControlHandle InHandle);
	void SetDelayTime(ui::ControlHandle InHandle, float InTime);
	void SetSpeed(ui::ControlHandle InHandle, float InSpeed);
	void SetEventObj(ui::ControlHandle InHandle, ui::ObjHandle InObjHandle);
	void AddAlphaMethod(ui::ControlHandle InHandle, float InAlpha, ui::CurveType InCurveType);
	void AddColorMulMethod(ui::ControlHandle InHandle, const mm::Col3& InColor, ui::CurveType InCurveType);
	void AddColorAddMethod(ui::ControlHandle InHandle, const mm::Col3& InColor, ui::CurveType InCurveType);
	void AddBrightnessMethod(ui::ControlHandle InHandle, float InBright, ui::CurveType InCurveType);
	void AddPositionMethod(ui::ControlHandle InHandle, int16 InX, int16 InY, ui::CurveType InCurveType);
	void AddScaleMethod(ui::ControlHandle InHandle, float InX, float InY, ui::CurveType InCurveType);
	void AddRotationMethod(ui::ControlHandle InHandle, float InRotation, ui::CurveType InCurveType);
	void AddMotionMethod(ui::ControlHandle InHandle, const char* InMotionFileName, const char* InMotionName);
	void AddUndoMethod(ui::ControlHandle InHandle, ui::CurveType InCurveType);
	void GetDefaultTransform(ui::ControlHandle InHandle, ui::Transform& OutTransform);
	void GetDefaultDisplayInfo(ui::ControlHandle InHandle, ui::DisplayInfo& OutDisplayInfo);
	bool IsControlBusy(ui::ControlHandle InHandle) const;
	ui::ControlSlot* GetSlot(ui::ControlHandle InHandle);
	const ui::ControlSlot* GetSlot(ui::ControlHandle InHandle) const;

private:
	static constexpr uint32 SLOT_MAX = 128;

	ui::ControlSlot Slots[SLOT_MAX];
	mm::IntrusiveList<ui::ControlObj> ControlObjList;
	mm::IntrusiveList<ui::IControlUpdater> Updaters;
};

MM_NAMESPACE_END()
