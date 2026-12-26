#pragma once

#include "gf.h"

#include "GfMenuCallContext.h"

#include "mm/IntrusiveList.h"

#include "ui/Control.h"
#include "ui/EventManager.h"
#include "ui/InputPad.h"
#include "ui/ObjAcc.h"

MM_NAMESPACE(gf)

enum GfMenuObjFlag : uint8
{
	GfMenuObjFlag_Initialize,
	GfMenuObjFlag_Finalize,
	GfMenuObjFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuObjFlag, GfMenuObjFlags);

enum GfMenuControlMethodFlag : uint8
{
	GfMenuControlMethodFlag_AlphaIn,
	GfMenuControlMethodFlag_AlphaOut,
	GfMenuControlMethodFlag_Alpha,
	GfMenuControlMethodFlag_PosAddRight,
	GfMenuControlMethodFlag_PosAddLeft,
	GfMenuControlMethodFlag_PosAddTop,
	GfMenuControlMethodFlag_PosAddBottom,
	GfMenuControlMethodFlag_Pos,
	GfMenuControlMethodFlag_PosInRight,
	GfMenuControlMethodFlag_PosInLeft,
	GfMenuControlMethodFlag_PosInTop,
	GfMenuControlMethodFlag_PosInBottom,
	GfMenuControlMethodFlag_PosOutRight,
	GfMenuControlMethodFlag_PosOutLeft,
	GfMenuControlMethodFlag_PosOutTop,
	GfMenuControlMethodFlag_PosOutBottom,
	GfMenuControlMethodFlag_ScaleAdd,
	GfMenuControlMethodFlag_Scale,
	GfMenuControlMethodFlag_Scale2D,
	GfMenuControlMethodFlag_ScaleIn,
	GfMenuControlMethodFlag_ScaleOut,
	GfMenuControlMethodFlag_RotationAdd,
	GfMenuControlMethodFlag_Rotation,
	GfMenuControlMethodFlag_ColorMul,
	GfMenuControlMethodFlag_ColorAdd,
	GfMenuControlMethodFlag_Motion,
	GfMenuControlMethodFlag_Brightness,
	GfMenuControlMethodFlag_Undo,
	GfMenuControlMethodFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuControlMethodFlag, GfMenuControlMethodFlags);

enum GfMenuControlEndFlag : uint8
{
	GfMenuControlEndFlag_Term,
	GfMenuControlEndFlag_Hide,
	GfMenuControlEndFlag_KeepSlot,
	GfMenuControlEndFlag_Default,
	GfMenuControlEndFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuControlEndFlag, GfMenuControlEndFlags);

struct GfMenuControlParams
{
	ui::ControlHandle ControlHandle;
	ui::ObjHandle EventObjHandle;
	int32 EventParam = 0;
	float Duration = 0.0f;
	GfMenuControlMethodFlags MethodFlags;
	ui::CurveType CurveType = ui::CurveType_Linear;
	bool bLoop = false;
	bool bStartDefault = false;
	bool bAddDefault = false;
	GfMenuControlEndFlags EndFlags;
	float DelayTime = 0.0f;
	int32 Offset = 8;
	mm::Vec2i16 Pos = mm::Vec2i16::Zero;
	mm::Vec2 Scale = mm::Vec2::Zero;
	float Rotation = 0.0f;
	float Brightness = 0.0f;
	float Alpha = 0.0f;
	mm::Col3 Color = mm::Col3::Black;
	const char* MotionDataName = nullptr;
	const char* MotionName = nullptr;
};

enum GfMenuPresetControlMethod : uint32
{
	GfMenuPresetControlMethod_Right,
	GfMenuPresetControlMethod_Left,
	GfMenuPresetControlMethod_Top,
	GfMenuPresetControlMethod_Bottom,
	GfMenuPresetControlMethod_AlphaHUD,
	GfMenuPresetControlMethod_Scale,
	GfMenuPresetControlMethod_Alpha,
};

struct GfMenuPresetControlParams
{
	GfMenuPresetControlMethod Method = GfMenuPresetControlMethod_Alpha;
	bool bOut = false;
	bool bTerm = false;
	bool bKeepSlot = false;
	float DelayTime = 0.0f;
	ui::ControlHandle ControlHandle;
	ui::ObjHandle EventObjHandle;
	int32 EventParam = 0;
};

enum GfMenuCommonFadeType : uint8
{
	GfMenuCommonFadeType_Alpha,
	GfMenuCommonFadeType_Left,
	GfMenuCommonFadeType_Right,
};

UI_EVENT(GfMenuObjEvent_Open, 33);
UI_EVENT(GfMenuObjEvent_Close, 34);
UI_EVENT(GfMenuObjEvent_FadeIn, 35);
UI_EVENT(GfMenuObjEvent_FadeOut, 36);
UI_EVENT3(GfMenuObjEvent_CallContextResult, 65, uint32, Id, GfMenuCallContextType, Type, GfMenuCallContextResult, Result);
UI_EVENT2(GfMenuObjEvent_CallContextTerm, 66, uint32, Id, GfMenuCallContextType, Type);
UI_EVENT1(GfMenuObjEvent_FullscreenSubLayerClosed, 67, uint32, LayerIndex);
UI_EVENT2(GfMenuObjEvent_CharChange, 320, uint32, Id, uint32, Index);
UI_EVENT2(GfMenuObjEvent_Sort, 328, uint32, SortIndex, bool, bConfirm);

class GfMenuObj : public mm::NoCopy
{
public:
	static uint16 GetFSMenuLayerId(uint32 InFSMenuId);
	static uint32 GetFSMenuIconId(uint32 InFSMenuId);
	static ui::Str GetFSMenuText(uint32 InFSMenuId);
	static ui::Str GetFSMenuDesc(uint32 InFSMenuId);
	static void EnableInput(ui::ObjHandle InObjHandle);
	static void DisableInput(ui::ObjHandle InObjHandle);
	static void MigrateInput(ui::ObjHandle InObjHandle, ui::ObjHandle InInputObjHandle);
	static void SetupInputSelect(ui::ObjHandle InObjHandle, int32 InIndex, uint32 InCount);
	static void SetupInputSelect(ui::ObjHandle InObjHandle, ui::ListInfoBase* InList);
	static void ResetInputSelect(ui::ObjHandle InObjHandle);
	static void SetInputSelectChecker(ui::ObjHandle InObjHandle, ui::IInputSelectChecker* InSelectChecker);
	static void SetInputActionEnable(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, bool bInEnable);
	static void SetInputPadHideSelect(ui::ObjHandle InObjHandle, bool bInHide);
	static void SetInputPadLineSize(ui::ObjHandle InObjHandle, uint32 InSize);
	static void SetInputPadLineLoop(ui::ObjHandle InObjHandle, bool bInEnable);
	static void SetupInputPointerSelect(ui::ObjHandle InObjHandle, const ui::InputPointerSelectParams& InParams);
	static void SetInputPointerPosition(ui::ObjHandle InObjHandle, const mm::Vec2i16& InPosition);
	static void SetInputPointerRegionRect(ui::ObjHandle InObjHandle, const mm::Recti16& InRect);
	static void SetInputPointerRegionScale(ui::ObjHandle InObjHandle, float InScale);
	static void SetInputPointerSpeedRate(ui::ObjHandle InObjHandle, float InRate);
	static void RegisterTimer(ui::ObjHandle InObjHandle, uint16 InTag, float InDuration, bool bInRepeat);
	static void ReleaseTimer(ui::ObjHandle InObjHandle);
	static void SetTimerSpeed(ui::ObjHandle InObjHandle, float InSpeed);
	static void SendEvent(ui::ObjHandle InObjHandle, const ui::ObjEvent& InEvent, float InDelay = 0.0f);
	static void AddDispEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex);
	static void AddNumberEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex);
	static void AddNumberEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex, float InThreshold);
	static void AddPositionEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex);
	static void ChangeFSLayer(ui::ObjHandle InObjHandle, uint16 InLayerId, bool bInStackEnable);
	static void ChangeFSLayer(ui::ObjHandle InObjHandle, uint32 InIndex, uint16 InLayerId, bool bInStackEnable);
	static void ReturnFSLayer(ui::ObjHandle InObjHandle);
	static void ReturnFSLayer(ui::ObjHandle InObjHandle, uint32 InIndex);
	static void CloseFSLayer(ui::ObjHandle InObjHandle, bool bInFadeIn, bool bInFadeOut);
	static void EnableFSInput(uint32 InIndex);
	static void DisableFSInput();
	static void SetFSInputObj(uint32 InIndex, ui::ObjHandle InObjHandle);
	static ui::ObjHandle GetFSInputObj(uint32 InIndex);
	static void SetFSShadowLayer(uint16 InLayerId, bool bInEnable);
	static ui::ControlHandle StartControl(ui::ObjHandle InObjHandle, const GfMenuControlParams& InParams);
	static void SuspendControl(ui::ControlHandle InControlHandle);
	static void StopControl(ui::ControlHandle InControlHandle);
	static void StopControl(ui::ObjHandle InObjHandle);
	static ui::ControlHandle GetControlHandle(ui::ObjHandle InObjHandle);
	static void SetControlDefault(ui::ControlHandle InControlHandle);
	static void SetControlDefault(ui::ObjHandle InObjHandle);
	static void SetControlSpeed(ui::ControlHandle InControlHandle, float InSpeed);
	static void SetControlSpeed(ui::ObjHandle InObjHandle, float InSpeed);
	static bool IsControlBusy(ui::ControlHandle InControlHandle);
	static bool IsControlBusy(ui::ObjHandle InObjHandle);
	static float GetControlMotionDuration(const char* InDataName, const char* InMotionName);
	static float GetPresetControlTime(GfMenuPresetControlMethod InMethod);
	static ui::ControlHandle StartPresetControl(ui::ObjHandle InObjHandle, const GfMenuPresetControlParams& InParams);
	static ui::ControlHandle SetCommonFadeIn(ui::ObjHandle InObjHandle, GfMenuCommonFadeType InType, int32 InEventParam = 0, ui::ObjHandle InEventObjHandle = ui::ObjHandle());
	static ui::ControlHandle SetCommonFadeOut(ui::ObjHandle InObjHandle, GfMenuCommonFadeType InType, int32 InEventParam = 0, ui::ObjHandle InEventObjHandle = ui::ObjHandle());
	static void HookControlEvent(ui::ObjHandle InEventObjHandle, ui::ControlHandle InControlHandle);
	static void HookAnimationEvent(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, int32 InEventParam);
	static bool CheckCallContextStart(GfMenuCallContext* InCallContext);
	static bool CheckCallContextNext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType);
	static void StartCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType, ui::ObjHandle InObjHandle);
	static void NextCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType);
	static void TermCallContext(ui::ObjHandle InObjHandle);
	static void SetCallContextEventHandler(GfMenuCallContext* InCallContext, ui::ObjHandle InObjHandle);
	static void AddResultCallContext(ui::ObjHandle InObjHandle, uint32 InValue1, uint32 InValue2 = 0);
	static void AttachExternalCall(GfMenuCallContextType InType, ui::ObjHandle InObjHandle);
	static void DetachExternalCall(GfMenuCallContextType InType);
	static ui::ObjHandle GetAttachedObj(GfMenuCallContextType InType);
	static GfMenuStrHandle RegisterString(const ui::Str& InStr);
	static void ReleaseString(GfMenuStrHandle InHandle);
	static const ui::Str& GetString(GfMenuStrHandle InHandle);
	static void SetText(ui::ObjAcc InObjAcc, GfMenuStrHandle InTextStrHandle);
	static void RegisterFSLayerObj(uint16 InLayerId, ui::ObjHandle InObjHandle);
	static void RegisterFSLayerParam(uint16 InLayerId, const void* InData, uint32 InSize);
	static void RemoveFSLayerParam(uint16 InLayerId);
	static bool GetFSLayerParam(uint16 InLayerId, void* InData, uint32 InSize);

	template <typename TParamType>
	static void RegisterFSLayerParam(uint16 InLayerId, const TParamType& InParam)
	{
		RegisterFSLayerParam(InLayerId, &InParam, sizeof(TParamType));
	}

	template <typename TParamType>
	static bool GetFSLayerParam(uint16 InLayerId, TParamType& InParam)
	{
		return GetFSLayerParam(InLayerId, &InParam, sizeof(TParamType));
	}

	template <typename TParamType>
	static bool PopFSLayerParam(uint16 InLayerId, TParamType& InParam)
	{
		bool bResult = GetFSLayerParam(InLayerId, &InParam, sizeof(TParamType));

		if (bResult)
		{
			RemoveFSLayerParam(InLayerId);
		}

		return bResult;
	}

	template <typename TListenerType>
	static TListenerType* CreateListener(ui::ObjHandle InObjHandle)
	{
		TListenerType* Listener = mm::New<TListenerType>(MM_TAG_ALLOC(GfMem_Program));

		ui::EventManager::Get().AddObjListener(InObjHandle, Listener);

		Listener->Release();

		return Listener;
	}

	template <typename TListenerType, typename TOwnerType>
	static TListenerType* CreateListener(TOwnerType* InOwner, ui::ObjHandle InObjHandle)
	{
		TListenerType* Listener = mm::New<TListenerType>(MM_TAG_ALLOC(GfMem_Program));

		Listener->This = InOwner;

		ui::EventManager::Get().AddObjListener(InObjHandle, Listener);

		Listener->Release();

		return Listener;
	}

	explicit GfMenuObj(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObj();
	virtual void Initialize();
	virtual void Finalize();
	virtual void Update();
	void SetLayerId(uint16 InLayerId);
	ui::ObjHandle GetRootHandle() const;
	uint16 GetLayerId() const;
	bool IsInitialize() const;
	bool IsFinalize() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(GfMenuObj);
	ui::ObjAcc RootAcc;
	uint16 LayerId = 0;
	GfMenuObjFlags Flags;
};

class GfMenuListener : public ui::ObjEventListener
{
public:
	GfMenuListener()
		: ui::ObjEventListener(GfMem_Program)
	{
	}

	virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override
	{
		ui::ObjEventListener::ReceiveEvent(InEvent, InObjHandle);
	}

protected:
	friend GfMenuObj;
};

template <typename TOwnerType>
class GfMenuObjListener : public ui::ObjEventListener
{
public:
	GfMenuObjListener()
		: ui::ObjEventListener(GfMem_Program)
	{
	}

	virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override
	{
		ui::ObjEventListener::ReceiveEvent(InEvent, InObjHandle);
	}

protected:
	TOwnerType* This = nullptr;

	friend TOwnerType;
	friend GfMenuObj;
};

struct GfMenuControlBuilder
{
	GfMenuControlBuilder& FadeIn()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_AlphaIn);

		return *this;
	}

	GfMenuControlBuilder& FadeOut()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_AlphaOut);

		return *this;
	}

	GfMenuControlBuilder& Alpha(float InAlpha)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Alpha);
		Params.Alpha = InAlpha;

		return *this;
	}

	GfMenuControlBuilder& PosAddRight(int16 InOffset)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosAddRight);
		Params.Offset = InOffset;

		return *this;
	}

	GfMenuControlBuilder& PosAddLeft(int16 InOffset)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosAddLeft);
		Params.Offset = InOffset;

		return *this;
	}

	GfMenuControlBuilder& PosAddTop(int16 InOffset)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosAddTop);
		Params.Offset = InOffset;

		return *this;
	}

	GfMenuControlBuilder& PosAddBottom(int16 InOffset)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosAddBottom);
		Params.Offset = InOffset;

		return *this;
	}

	GfMenuControlBuilder& Pos(int16 InX, int16 InY)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Pos);
		Params.Pos.X = InX;
		Params.Pos.Y = InY;

		return *this;
	}

	GfMenuControlBuilder& PosInRight()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosInRight);

		return *this;
	}

	GfMenuControlBuilder& PosInLeft()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosInLeft);

		return *this;
	}

	GfMenuControlBuilder& PosInTop()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosInTop);

		return *this;
	}

	GfMenuControlBuilder& PosInBottom()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosInBottom);

		return *this;
	}

	GfMenuControlBuilder& PosOutRight()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosOutRight);

		return *this;
	}

	GfMenuControlBuilder& PosOutLeft()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosOutLeft);

		return *this;
	}

	GfMenuControlBuilder& PosOutTop()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosOutTop);

		return *this;
	}

	GfMenuControlBuilder& PosOutBottom()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_PosOutBottom);

		return *this;
	}

	GfMenuControlBuilder& ScaleAdd(float InScale)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_ScaleAdd);
		Params.Scale.X = InScale;

		return *this;
	}

	GfMenuControlBuilder& Scale(float InScale)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Scale);
		Params.Scale.X = InScale;

		return *this;
	}

	GfMenuControlBuilder& Scale2D(float InScaleX, float InScaleY)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Scale2D);
		Params.Scale.X = InScaleX;
		Params.Scale.Y = InScaleY;

		return *this;
	}

	GfMenuControlBuilder& RotationAdd(float InRotation)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_RotationAdd);
		Params.Rotation = InRotation;

		return *this;
	}

	GfMenuControlBuilder& Rotation(float InRotation)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Rotation);
		Params.Rotation = InRotation;

		return *this;
	}

	GfMenuControlBuilder& ColorAdd(const mm::Col3& InColor)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_ColorAdd);
		Params.Color = InColor;

		return *this;
	}

	GfMenuControlBuilder& ColorMul(const mm::Col3& InColor)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_ColorMul);
		Params.Color = InColor;

		return *this;
	}

	GfMenuControlBuilder& Motion(const char* InDataName, const char* InName)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Motion);
		Params.MotionDataName = InDataName;
		Params.MotionName = InName;

		return *this;
	}

	GfMenuControlBuilder& Brightness(float InBrightness)
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Brightness);
		Params.Brightness = InBrightness;

		return *this;
	}

	GfMenuControlBuilder& Undo()
	{
		Params.MethodFlags.Set(GfMenuControlMethodFlag_Undo);

		return *this;
	}

	GfMenuControlBuilder& Loop(bool bInEnable = true)
	{
		Params.bLoop = bInEnable;

		return *this;
	}

	GfMenuControlBuilder& AddDefault(bool bInEnable = true)
	{
		Params.bAddDefault = bInEnable;

		return *this;
	}

	GfMenuControlBuilder& StartDefault(bool bInEnable = true)
	{
		Params.bStartDefault = bInEnable;

		return *this;
	}

	GfMenuControlBuilder& EndTerm(bool bInEnable = true)
	{
		Params.EndFlags.Set(GfMenuControlEndFlag_Term, bInEnable);

		return *this;
	}

	GfMenuControlBuilder& EndHide(bool bInEnable = true)
	{
		Params.EndFlags.Set(GfMenuControlEndFlag_Hide, bInEnable);

		return *this;
	}

	GfMenuControlBuilder& EndDefault(bool bInEnable = true)
	{
		Params.EndFlags.Set(GfMenuControlEndFlag_Default, bInEnable);

		return *this;
	}

	GfMenuControlBuilder& EndKeepSlot(bool bInEnable = true)
	{
		Params.EndFlags.Set(GfMenuControlEndFlag_KeepSlot, bInEnable);

		return *this;
	}

	GfMenuControlBuilder& Duration(float InDuration)
	{
		Params.Duration = InDuration;

		return *this;
	}

	GfMenuControlBuilder& Delay(float InDuration)
	{
		Params.DelayTime = InDuration;

		return *this;
	}

	GfMenuControlBuilder& Curve(ui::CurveType InType)
	{
		Params.CurveType = InType;

		return *this;
	}

	GfMenuControlBuilder& EventObj(ui::ObjHandle InObjHandle)
	{
		Params.EventObjHandle = InObjHandle;

		return *this;
	}

	GfMenuControlBuilder& EventParam(int32 InValue)
	{
		Params.EventParam = InValue;

		return *this;
	}

	GfMenuControlBuilder& Slot(ui::ControlHandle InControlHandle)
	{
		Params.ControlHandle = InControlHandle;

		return *this;
	}

	operator GfMenuControlParams() const
	{
		return Params;
	}

private:
	GfMenuControlParams Params;
};

struct GfMenuPresetControlBuilder
{
	GfMenuPresetControlBuilder& Right()
	{
		Params.Method = GfMenuPresetControlMethod_Right;

		return *this;
	}

	GfMenuPresetControlBuilder& Left()
	{
		Params.Method = GfMenuPresetControlMethod_Left;

		return *this;
	}

	GfMenuPresetControlBuilder& Top()
	{
		Params.Method = GfMenuPresetControlMethod_Top;

		return *this;
	}

	GfMenuPresetControlBuilder& Bottom()
	{
		Params.Method = GfMenuPresetControlMethod_Bottom;

		return *this;
	}

	GfMenuPresetControlBuilder& AlphaHUD()
	{
		Params.Method = GfMenuPresetControlMethod_AlphaHUD;

		return *this;
	}

	GfMenuPresetControlBuilder& Scale()
	{
		Params.Method = GfMenuPresetControlMethod_Scale;

		return *this;
	}

	GfMenuPresetControlBuilder& Alpha()
	{
		Params.Method = GfMenuPresetControlMethod_Alpha;

		return *this;
	}

	GfMenuPresetControlBuilder& In(bool bInEnable = true)
	{
		Params.bOut = not bInEnable;

		return *this;
	}

	GfMenuPresetControlBuilder& Out(bool bInEnable = true)
	{
		Params.bOut = bInEnable;

		return *this;
	}

	GfMenuPresetControlBuilder& EndTerm(bool bInEnable = true)
	{
		Params.bTerm = bInEnable;

		return *this;
	}

	GfMenuPresetControlBuilder& EndKeepSlot(bool bInEnable = true)
	{
		Params.bKeepSlot = bInEnable;

		return *this;
	}

	GfMenuPresetControlBuilder& Delay(float InDuration)
	{
		Params.DelayTime = InDuration;

		return *this;
	}

	GfMenuPresetControlBuilder& EventObj(ui::ObjHandle InObjHandle)
	{
		Params.EventObjHandle = InObjHandle;

		return *this;
	}

	GfMenuPresetControlBuilder& EventParam(int32 InValue)
	{
		Params.EventParam = InValue;

		return *this;
	}

	GfMenuPresetControlBuilder& Slot(ui::ControlHandle InControlHandle)
	{
		Params.ControlHandle = InControlHandle;

		return *this;
	}

	operator GfMenuPresetControlParams() const
	{
		return Params;
	}

private:
	GfMenuPresetControlParams Params;
};

MM_NAMESPACE_END()
