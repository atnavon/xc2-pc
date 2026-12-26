#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT5(GfMenuObjEvent_BattleTelopOpenUniteCombo, 256, btl::FightComboType, FightComboType, uint8, ElementalComboId, uint8, DamageBonusLevel, uint8, TimeBonusLevel, uint8, PartyBonusLevel);
UI_EVENT(GfMenuObjEvent_BattleTelopCloseUniteCombo, 257);

class GfMenuObjBattleTelop : public GfMenuObj
{
public:
	static void Open();
	static void OpenUniteCombo(btl::FightComboType FightComboType, uint32 ElementalComboId, uint32 InDamageBonusLevel, uint32 InTimeBonusLevel, uint32 InPartyBonusLevel);
	static void Close();
	static void CloseUniteCombo();

	explicit GfMenuObjBattleTelop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBattleTelop() override;
	virtual void Initialize() override;

private:
	uint8 BonusLevels[3] = {};

	class MainListener : public GfMenuObjListener<GfMenuObjBattleTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		ui::ControlHandle ControlHandle;
	};

	class UniteComboListener : public GfMenuObjListener<GfMenuObjBattleTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint8 State = 0;
	};
};

MM_NAMESPACE_END()
