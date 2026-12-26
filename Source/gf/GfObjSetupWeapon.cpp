#include "GfObjSetupWeapon.h"

GfObjSetupWeapon::GfObjSetupWeapon(const GfObjParamsWeapon& InParams)
	: GfObjSetup(GfObjType_DriverWeapon, InParams)
{
	BladeSlot = InParams.BladeSlot;
	MountIndex = InParams.Append.GetMountIndex();
	bAlternate = InParams.Append.IsAlternate();
	Params = InParams;
}

GfObjSetupWeapon::~GfObjSetupWeapon()
{
}
