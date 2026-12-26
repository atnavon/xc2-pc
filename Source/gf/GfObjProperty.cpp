#include "GfObjProperty.h"

#include "GfObjPropertyBlade.h"
#include "GfObjPropertyDriver.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjUtil.h"

GfObjProperty* GfObjProperty::Create(GfObjHandle InObjHandle)
{
	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
			return mm::New<GfObjPropertyDriver>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
		case GfObjType_Blade:
			return mm::New<GfObjPropertyBlade>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
		case GfObjType_Enemy:
			return mm::New<GfObjPropertyEnemy>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
		case GfObjType_Map:
		case GfObjType_Npc:
		case GfObjType_Mob:
		case GfObjType_Gimmick:
		case GfObjType_FieldObj:
		case GfObjType_DriverWeapon:
		case GfObjType_EventObj:
		case GfObjType_EnemyWeapon:
		case GfObjType_Belonging:
		case GfObjType_Extra:
		case GfObjType_UI:
			return mm::New<GfObjProperty>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
	}

	return nullptr;
}

GfObjProperty::GfObjProperty(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
}

GfObjProperty::~GfObjProperty()
{
}

GfObjPropertyDriver* GfObjProperty::AsDriver()
{
	if (GfObjUtil::GetType(ObjHandle) == GfObjType_Driver)
	{
		return mm::BaseCast<GfObjPropertyDriver>(this);
	}

	return nullptr;
}

GfObjPropertyBlade* GfObjProperty::AsBlade()
{
	if (GfObjUtil::GetType(ObjHandle) == GfObjType_Blade)
	{
		return mm::BaseCast<GfObjPropertyBlade>(this);
	}

	return nullptr;
}

GfObjPropertyEnemy* GfObjProperty::AsEnemy()
{
	if (GfObjUtil::GetType(ObjHandle) == GfObjType_Enemy)
	{
		return mm::BaseCast<GfObjPropertyEnemy>(this);
	}

	return nullptr;
}
