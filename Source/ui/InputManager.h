#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

class InputManager : public mm::PtrSingleton<ui::InputManager>
{
public:
	InputManager();
	virtual ~InputManager() override;
	void Update();
	void SetEnabled(bool bInEnable);
	uint32 SetPriorityMin(uint32 InMin);
	void SetInputEnabled(ui::InputHandle InInputHandle, bool bInEnable);
	void SetInputSuspend(ui::InputHandle InInputHandle, bool bInEnable);
	void EnableInput(ui::InputHandle InInputHandle);
	void DisableInput(ui::InputHandle InInputHandle);
	bool MigrateInput(ui::InputHandle InInputHandle, ui::ObjHandle InObjHandle);
	void SetupInputSelect(ui::InputHandle InInputHandle, int32 InIndex, uint32 InCount);
	void ResetInputSelect(ui::InputHandle InInputHandle);
	void SetSelectChecker(ui::InputHandle InInputHandle, ui::IInputSelectChecker* InSelectChecker);
	void SetInputActionEnable(ui::InputHandle InInputHandle, ui::InputActionType InActionType, bool bInEnable);
	void SetPadPageSize(ui::InputHandle InInputHandle, uint32 InSize);
	void SetPadHideSelect(ui::InputHandle InInputHandle, bool bInHide);
	void SetPadLineSize(ui::InputHandle InInputHandle, uint32 InSize);
	void SetPadLineLoop(ui::InputHandle InInputHandle, bool bInEnable);
	void SetupPointerSelect(ui::InputHandle InInputHandle, const ui::InputPointerSelectParams& InParams);
	void SetPointerPosition(ui::InputHandle InInputHandle, const mm::Vec2i16& InPosition);
	void SetPointerRegionRect(ui::InputHandle InInputHandle, const mm::Recti16& InRect);
	void SetPointerRegionScale(ui::InputHandle InInputHandle, float InScale);
	void SetPointerSpeedRate(ui::InputHandle InInputHandle, float InRate);
	ui::InputHandle SearchInputHandle(ui::ObjHandle InObjHandle);
	ui::InputHandle RegisterInputLayer(ui::InputLayer* InInputLayer, const char* InName);
	void ReleaseInputLayer(ui::InputHandle InInputHandle);
	void SendEvents(ui::InputLayerInfo* InInputLayerInfo);
	ui::InputLayer* GetInputLayer(ui::InputHandle InInputHandle);
	bool IsEnableInput(ui::InputHandle InInputHandle);

private:
	bool bEnable = true;
	uint32 PriorityMin = 0;
	mm::IntrusiveList<ui::InputLayerInfo> InputLayerInfos;
};

struct InputLayerInfo
{
	MM_INTRUSIVE_LIST_OBJ(ui::InputLayerInfo);
	mm::Ref<ui::InputLayer> InputLayer;
	ui::InputHandle InputHandle;
	ui::ObjHandle EventObjHandle;
	bool bEnable = false;
	bool bSuspend = false;
};

MM_NAMESPACE_END()
