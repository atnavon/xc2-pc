#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

struct GfMenuOperationInfoIcon
{
	ui::ObjHandle ObjHandle;
	uint32 IconId = 0;
	uint32 TextId = 0;
	uint16 Priority = 0;
	bool bEnable = false;
};

struct GfMenuOperationInfoAction
{
	ui::InputActionType Type;
	uint32 TextIndex = 0;
};

struct GfMenuOperationInfoInput
{
	ui::ObjHandle ObjHandle;
	mm::InlineVector<GfMenuOperationInfoAction, 8> ActionInfos;
};

enum GfMenuOperationInfoGuideType : uint8
{
	GfMenuOperationInfoGuideType_MainMenu,
	GfMenuOperationInfoGuideType_Bottom,
	GfMenuOperationInfoGuideType_Top,
};

UI_EVENT4(GfMenuObjEvent_OperationInfoOpen, 33, ui::ObjHandle, ObjHandle1, ui::ObjHandle, ObjHandle2, ui::ObjHandle, ObjHandle3, ui::ObjHandle, ObjHandle4);
UI_EVENT2(GfMenuObjEvent_OperationInfoGuideText, 257, uint16, GuideId, GfMenuOperationInfoGuideType, GuideType);
UI_EVENT4(GfMenuObjEvent_OperationInfoAdd, 258, ui::ObjHandle, ObjHandle1, ui::ObjHandle, ObjHandle2, ui::ObjHandle, ObjHandle3, ui::ObjHandle, ObjHandle4);
UI_EVENT4(GfMenuObjEvent_OperationInfoRemove, 259, ui::ObjHandle, ObjHandle1, ui::ObjHandle, ObjHandle2, ui::ObjHandle, ObjHandle3, ui::ObjHandle, ObjHandle4);
UI_EVENT3(GfMenuObjEvent_OperationInfoChangeText, 260, ui::ObjHandle, ObjHandle, ui::InputActionType, ActionType, uint32, TextIndex);
UI_EVENT3(GfMenuObjEvent_OperationInfoActionEnable, 261, ui::ObjHandle, ObjHandle, ui::InputActionType, ActionType, bool, bEnable);
UI_EVENT1(GfMenuObjEvent_OperationInfoGuideDisp, 262, bool, bEnable);

class GfMenuObjOperationInfo : public GfMenuObj
{
public:
	static void Open(ui::ObjHandle InObjHandle1 = ui::ObjHandle(), ui::ObjHandle InObjHandle2 = ui::ObjHandle(), ui::ObjHandle InObjHandle3 = ui::ObjHandle(), ui::ObjHandle InObjHandle4 = ui::ObjHandle());
	static void Close();
	static void Add(ui::ObjHandle InObjHandle1 = ui::ObjHandle(), ui::ObjHandle InObjHandle2 = ui::ObjHandle(), ui::ObjHandle InObjHandle3 = ui::ObjHandle(), ui::ObjHandle InObjHandle4 = ui::ObjHandle());
	static void Remove(ui::ObjHandle InObjHandle1 = ui::ObjHandle(), ui::ObjHandle InObjHandle2 = ui::ObjHandle(), ui::ObjHandle InObjHandle3 = ui::ObjHandle(), ui::ObjHandle InObjHandle4 = ui::ObjHandle());
	static void SetDisp(bool bInEnable);
	static void SetGuideDisp(bool bInEnable);
	static void SetGuideText(uint16 InGuideId, GfMenuOperationInfoGuideType InType);
	static void SetActionText(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, uint32 InTextIndex);
	static void SetActionEnable(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, bool bInEnable);

	explicit GfMenuObjOperationInfo(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjOperationInfo() override;
	virtual void Initialize() override;
	void CreateIconTable(ui::ObjHandle InMainObjHandle);
	void SetupList(ui::ObjAcc InMainLayAcc);
	void SetupList(ui::ObjAcc InMainLayAcc, uint32 InInputTableIndex, uint32& InOutIconTableIndex);
	bool SetupIconTable(uint32 InIconTableIndex, uint16 InIconId, uint32 InTextId, uint8 InKeySort);
	void AddList(ui::ObjAcc InMainLayAcc, ui::ObjHandle(&InInputObjHandles)[4]);
	void RemoveList(ui::ObjAcc InMainLayAcc, ui::ObjHandle(&InInputObjHandles)[4]);
	bool AddAction(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, uint32 InTextIndex);
	bool RemoveAction(ui::ObjHandle InObjHandle, ui::InputActionType InActionType);

private:
	static constexpr uint32 ICON_MAX = 16;
	static constexpr uint32 INPUT_MAX = 16;

	mm::InlineVector<GfMenuOperationInfoIcon, ICON_MAX> IconTable;
	mm::InlineVector<GfMenuOperationInfoInput, INPUT_MAX> InputTable;

	class MainListener : public GfMenuObjListener<GfMenuObjOperationInfo>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
