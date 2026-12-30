#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_BladeReleaseListOpen, 33, bool, bEnd);

class GfMenuObjBladeRelease : public GfMenuObj
{
public:
	explicit GfMenuObjBladeRelease(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeRelease() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void RefreshFavoriteAction(ui::ObjAcc InListLayAcc, uint32 InBladeId);
	void SelectBlade(uint32 InBladeId);
	void SortBladeList(uint32 InSortId);
	bool SeqOpenImage();
	bool SeqReleaseConfirm(uint32& InOutState);
	bool SeqReleaseEffect1(uint32& InOutState);
	bool SeqReleaseEffect2(uint32& InOutState);
	bool SeqReleaseExec();
	bool SeqReleaseReward(uint32& InOutState);
	bool SeqReleaseResume();
	bool SeqSubMenuOpen(uint32& InOutState);
	bool SeqSubMenuOpenCustomize();
	bool SeqSubMenuWaitLoadCustomize();
	bool SeqSubMenuWaitEndCustomize();
	bool SeqSubMenuOutfit(uint32& InOutState);
	bool SeqSubMenuErrorOverrideLastEngaged(uint32& InOutState);
	bool SeqSubMenuErrorOverrideLast(uint32& InOutState);
	bool SeqSubMenuOverride(uint32& InOutState);
	bool SeqSubMenuOwnerChange(uint32& InOutState);
	bool SeqSubMenuEnd();

private:
	uint32 SortIndex = 0;
	uint32 SubMenuIndex = NO_INDEX;
	GfDriverIdList DriverIdList;
	GfVoiceHandle VoiceHandle;
	bool bEffectSkip = false;
	mm::Ref<ui::SelectObjList> BladeObjList;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	mm::Ref<GfMenuBladeList> BladeList;
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuIdList> SubMenuIdList;
	mm::Ref<GfMenuItemList> RewardItemList;
	mm::Ref<GfMenuCallContext> CallContext;
	mm::Ref<GfMenuCallContext> CustomizeCallContext;
	GfMenuSequence<GfMenuObjBladeRelease, 8> Sequence;
	GfMenuSequence<GfMenuObjBladeRelease, 4> ImageSequence;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeRelease>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ListListener : public GfMenuObjListener<GfMenuObjBladeRelease>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 SelectIndex = NO_INDEX;
	};
};

MM_NAMESPACE_END()
