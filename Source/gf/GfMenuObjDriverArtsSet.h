#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_DriverArtsSetOpenWeaponType, 33, bool, bClear);
UI_EVENT(GfMenuObjEvent_DriverArtsSetReturn, 257);

enum GfMenuDriverArtsLevelupResult : uint8
{
	GfMenuArtsLevelupResult_Yes,
	GfMenuArtsLevelupResult_No,
	GfMenuArtsLevelupResult_InsufficientPoint,
};

class GfMenuObjDriverArtsSet : public GfMenuObj
{
public:
	explicit GfMenuObjDriverArtsSet(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjDriverArtsSet() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupWeaponType(ui::ObjAcc InWeaponTypeLayAcc);
	void SetupWeaponTypeIcon(ui::ObjAcc InWeaponTypeLayAcc);
	void SetupArtsList(ui::ObjAcc InArtsListLayAcc);
	void RefreshLevelup(ui::ObjAcc InWeaponTypeLayAcc, uint32 InDriverId, uint32 InWeaponTypeId);
	void RefreshLevelupWeapon(ui::ObjAcc InWeaponTypeLayAcc, uint32 InDriverId);
	void RefreshBladeList(ui::ObjAcc InWeaponTypeLayAcc, uint32 InWeaponTypeId);
	void RefreshArtsList(uint32 InDriverId, uint32 InWeaponTypeId);
	void RefreshArtsSelect(ui::ObjAcc InArtsListLayAcc);
	void RefreshArtsLevelupWeaponPoint(ui::ObjAcc InArtsListLayAcc, uint32 InDriverId, uint32 InWeaponTypeId);
	void RefreshArtsLevelup(ui::ObjAcc InArtsListLayAcc, uint32 InDriverId, uint32 InWeaponTypeId, uint32 InArtsIndex);
	GfMenuDriverArtsLevelupResult CheckArtsLevelup(uint32 InDriverId, uint32 InWeaponTypeId, uint32 InArtsId, uint32 InArtsLevel);
	bool SeqSelectItem(uint32& InOutState);
	bool SeqConfirmItem(uint32& InOutState);
	bool SeqReturn();

private:
	static inline bool bEnableWeapon2 = false;

	mm::Ref<GfMenuBladeList> BladeList;
	mm::Ref<GfMenuItemList> WeaponManualItemList;
	mm::Ref<GfMenuDriverArtsList> ArtsList;
	mm::Ref<ui::SelectObjList> WeaponTypeObjList;
	mm::Ref<GfMenuReferenceNumber> WeaponTypeIdRef;
	mm::Ref<GfMenuReferenceNumber> ArtsIndexRef;
	mm::Ref<GfMenuCallContext> CallContext;
	GfWeaponTypeIdList WeaponTypeIds;
	uint32 SelectArtsIndex = NO_INDEX;
	uint32 SwapArtsIndex = NO_INDEX;
	GfMenuSequence<GfMenuObjDriverArtsSet, 4> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjDriverArtsSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class WeaponTypeListener : public GfMenuObjListener<GfMenuObjDriverArtsSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOperationInfo = false;
	};

	class ArtsListListener : public GfMenuObjListener<GfMenuObjDriverArtsSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bDriverStatus = false;
	};

	class LevelupListener : public GfMenuObjListener<GfMenuObjDriverArtsSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
