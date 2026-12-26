#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaHideWeaponFlag : uint8
{
	CharaHideWeaponFlag_Enable,
	CharaHideWeaponFlag_Active,
	CharaHideWeaponFlag_Endless,
	CharaHideWeaponFlag_COUNT,
};

MM_ENUM_BITMAP(CharaHideWeaponFlag, CharaHideWeaponFlags);

class CharaCmdHideWeapon : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(uint32 InGameObjId, uint8 InHand, bool bInEnable);
	void Cleanup();
	void Apply(bool bInHide);

private:
	event::CharaHideWeaponFlags Flags;
	uint32 DriverObjId = 0;
	float Life = 0.0f;
	uint8 Hand = UINT8_MAX;
};

MM_NAMESPACE_END()
