#include "CharaCmdHideWeapon.h"

#include "Chara.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"

#include "gf/GfObjUtil.h"

void event::CharaCmdHideWeapon::ICmd_Finalize()
{
	if (not Flags.Test(event::CharaHideWeaponFlag_Active))
	{
		return;
	}

	Apply(false);

	Flags.Clear(event::CharaHideWeaponFlag_Active);
}

event::CmdResult event::CharaCmdHideWeapon::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not Flags.Test(event::CharaHideWeaponFlag_Enable))
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float RenderDeltaFrame = Chara->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		Apply(true);

		Life = InUpdateParams.Params.Args[1].GetFloat();
		Flags.Set(event::CharaHideWeaponFlag_Active);

		if (Life <= 0.0f)
		{
			Flags.Set(event::CharaHideWeaponFlag_Endless);
		}
	}

	if (Flags.Test(event::CharaHideWeaponFlag_Endless))
	{
		return event::CmdResult_Continue;
	}

	Life -= RenderDeltaFrame;

	if (Life >= 0.0f)
	{
		return event::CmdResult_Continue;
	}

	Apply(false);

	Flags.Clear(event::CharaHideWeaponFlag_Active);

	return event::CmdResult_Done;
}

void event::CharaCmdHideWeapon::Setup(uint32 InGameObjId, uint8 InHand, bool bInEnable)
{
	Flags.Clear();

	if (bInEnable)
	{
		DriverObjId = InGameObjId;
		Flags.Set(event::CharaHideWeaponFlag_Enable);
		Hand = InHand;
	}
}

void event::CharaCmdHideWeapon::Cleanup()
{
	Flags.Clear();
}

void event::CharaCmdHideWeapon::Apply(bool bInHide)
{
	if (event::ObjectCharacter* DriverCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, DriverObjId))
	{
		DriverCharacterObject->GetCharacter()->SetHideWeapon(event::CharaWeaponHideType_Command, bInHide, Hand);
	}
}
