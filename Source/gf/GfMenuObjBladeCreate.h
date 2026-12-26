#pragma once

#include "gf.h"

#include "GfBladeCreate.h"
#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_BladeCreateBoosterSelectEnd, 257);
UI_EVENT(GfMenuObjEvent_BladeCreateBoosterSelectEffect, 258);
UI_EVENT1(GfMenuObjEvent_BladeCreateBoosterSelect, 259, bool, bConfirm);

enum GfMenuBladeCreatePage : uint8
{
	GfMenuBladeCreatePage_DriverSelect,
	GfMenuBladeCreatePage_CoreCrystalSelect,
	GfMenuBladeCreatePage_BoosterSelect,
	GfMenuBladeCreatePage_Confirm,
	GfMenuBladeCreatePage_Create,
	GfMenuBladeCreatePage_Result,
	GfMenuBladeCreatePage_COUNT,
	GfMenuBladeCreatePage_INVALID = UINT8_MAX,
};

class GfMenuObjBladeCreate : public GfMenuObj
{
public:
	static void SetBladeCreateId(uint32 InBladeCreateId);
	static uint32 GetDriverCameraIndex(uint32 InDriverId);

	explicit GfMenuObjBladeCreate(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeCreate() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	ui::ObjHandle GetPageObject(ui::ObjHandle InObjHandle, GfMenuBladeCreatePage InPage, bool bInSibling);
	void ChangePage(ui::ObjHandle InObjHandle, GfMenuBladeCreatePage InNextPage, bool bInSibling, bool bInPopCamera);
	void NextPage(ui::ObjHandle InObjHandle, bool bInSibling);
	void ReturnPage(ui::ObjHandle InObjHandle);
	void SetGuideDisp(bool bInEnable);
	void SetGuideText(uint16 InGuideId);
	void RefreshCoreCrystalList();
	void UpdateIdea(bool bInCommit);
	GfIdea GetIdea();
	void StopAllSounds();
	GfMenuCommonWindowId GetInvalidCoreCrystalCommonWindowId(uint32 InCoreCrystalItemId);
	bool SeqStart();
	bool SeqWaitLoading();
	bool SeqCreateDriverObj();
	bool SeqSetupDriverObj();
	bool SeqEnd();
	bool SeqSetupCoreCrystal();
	bool SeqSave();
	bool SeqSaveWait();
	bool SeqCreateSkip();
	bool SeqCreateSkipToResult();
	bool SeqCreateStart();
	bool SeqCreateSetup();
	bool SeqCreateStartDriver();
	bool SeqCreateStartSe();
	bool SeqCreateWaitDriver();
	bool SeqCreateWaitFade();
	bool SeqCreateBuildBlade();
	bool SeqCreateControlBlade1(uint32& InOutState);
	bool SeqCreateControlBlade2(uint32& InOutState);
	bool SeqCreateControlBlade3(uint32& InOutState);
	bool SeqCreatePlayJingle();
	bool SeqCreatePlayBgmAfter();
	bool SeqCreateStartEvent();
	bool SeqCreateWaitEvent();
	bool SeqResultStart();
	bool SeqResultConfirm();
	bool SeqResultEnd();

private:
	static constexpr uint32 DRIVER_CAMERA_COUNT = 5;

	GfMenuBladeCreatePage Page = GfMenuBladeCreatePage_INVALID;
	GfMenuBladeCreatePage PrevPage = GfMenuBladeCreatePage_INVALID;
	GfMenuModelView* ModelView = nullptr;
	mm::Ref<GfMenuCallContext> ConfirmCallContext;
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuItemList> CoreCrystalList;
	mm::Ref<GfMenuItemList> BoosterList;
	mm::Ref<ui::SelectObjList> CoreCrystalObjList;
	mm::Ref<ui::SelectObjList> BoosterObjList;
	mm::Ref<ui::ControlCursorSelect> CoreCrystalCursor;
	mm::Ref<ui::ControlCursorSelect> BoosterCursor;
	mm::Ref<GfMenuReferenceNumber> BoosterCountRef;
	mm::Ref<ui::ControlRadarGraph> RadarGraphControl;
	mm::Ref<GfMenuBladeCreateCamera> Camera;
	GfMenuSequence<GfMenuObjBladeCreate, 20> Sequence;
	uint32 CameraIndex = NO_INDEX;
	uint32 DriverCameraIndex = NO_INDEX;
	float DriverCameraAngleStep = 0.0f;
	fw::SoundHandle BgmHandle;
	bool bSkipBoosterSelect = false;
	bool bSkipAwakening = false;
	bool bSetBladePrompt = false;
	bool bForced = false;
	bool bForcedSetBlade = false;
	uint32 ForcedCoreCrystalItemId = 0;
	fw::SoundHandle DriverSeHandle;
	fw::SoundHandle CoreCrystalSeHandle;
	fw::SoundHandle CreateSeHandle;
	GfReqHandle SaveReqHandle;
	uint32 CreatedBladeId = 0;
	GfSequentialPlaySignal* CreateEventSignal = nullptr;
	mm::InlineVector<uint32, 4> BladeControlIds;
	uint32 BladeControlEffectIndex = 0;
	uint32 CreateBoosterIndex = NO_INDEX;
	uint32 CreateBoosterCount = 0;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DriverSelectListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CoreCrystalSelectListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class BoosterSelectListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class BoosterNumListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		bool bConfirm = false;
	};

	class IdeagramListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class ConfirmListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CreationListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ResultListener : public GfMenuObjListener<GfMenuObjBladeCreate>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
