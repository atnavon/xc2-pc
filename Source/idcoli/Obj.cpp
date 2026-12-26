#include "Obj.h"

idcoli::Obj::Obj()
{
	SetState(idcoli::ObjState_CollisionGround, true);
	SetState(idcoli::ObjState_CollisionChar, true);
	SetAttr(idcoli::ObjAttr_Landing, true);
	SetAttr(idcoli::ObjAttr_ContactGround, true);
}

idcoli::Obj::~Obj()
{
}

void idcoli::Obj::Release()
{
	Material.UserData = nullptr;
	Flags.Set(idcoli::ObjFlag_PendingReleaseEven + idcoli::DblNext);
}

void idcoli::Obj::Update()
{
}

bool idcoli::Obj::IsRelease() const
{
	return Flags.Test(idcoli::ObjFlag_PendingReleaseEven + idcoli::DblNow);
}

bool idcoli::Obj::IsReleaseAll() const
{
	return Flags.TestAny(idcoli::ObjFlag_PendingReleaseEven, idcoli::ObjFlag_PendingReleaseOdd);
}

void idcoli::Obj::SetActive(bool bInActive)
{
	if (bInActive)
	{
		Flags.Clear(idcoli::ObjFlag_Inactive);
	}
	else
	{
		Flags.Set(idcoli::ObjFlag_Inactive);
	}
}

void idcoli::Obj::SetState(idcoli::ObjState InState, bool bInEnable)
{
	mm::Bit::Set(StateBitmap, InState, bInEnable);
}

void idcoli::Obj::SetAttr(idcoli::ObjAttr InAttr, bool bInEnable)
{
	mm::Bit::Set(AttrBitmap, InAttr, bInEnable);
}

void idcoli::Obj::SetMaterialPropertyBitmap(uint32 InBitmap)
{
	Material.PropertyBitmap = InBitmap;
}

void idcoli::Obj::SetUserData(void* InUserData)
{
	Material.UserData = InUserData;
}

bool idcoli::Obj::IsActive() const
{
	return not Flags.Test(idcoli::ObjFlag_Inactive);
}

bool idcoli::Obj::IsInvert() const
{
	return Flags.Test(idcoli::ObjFlag_Invert);
}

bool idcoli::Obj::IsState(idcoli::ObjState InState) const
{
	return mm::Bit::Test(StateBitmap, InState);
}

bool idcoli::Obj::IsAttr(idcoli::ObjAttr InAttr) const
{
	return mm::Bit::Test(AttrBitmap, InAttr);
}

idcoli::ObjType idcoli::Obj::GetType() const
{
	return Type;
}

const idcoli::Material* idcoli::Obj::GetMaterial() const
{
	return &Material;
}

void* idcoli::Obj::GetUserData() const
{
	return Material.UserData;
}
