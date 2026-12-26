#include "GfObjSetupEnemyWeapon.h"

GfObjSetupEnemyWeapon::GfObjSetupEnemyWeapon(const GfObjParamsEnemyWeapon& InParams)
	: GfObjSetup(GfObjType_EnemyWeapon, InParams)
{
	MountIndex = InParams.Append.GetMountIndex();
}

GfObjSetupEnemyWeapon::~GfObjSetupEnemyWeapon()
{
}
