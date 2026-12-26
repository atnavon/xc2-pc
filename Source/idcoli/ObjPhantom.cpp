#include "ObjPhantom.h"

#include "Query.h"

idcoli::ObjPhantom::ObjPhantom(idcoli::Tree* InTree)
	: idcoli::ObjBase(InTree)
{
	Type = idcoli::ObjType_Phantom;
}

idcoli::ObjPhantom::~ObjPhantom()
{
}

void idcoli::ObjPhantom::Update()
{
	if (IsActive())
	{
		SizeUpdate();
	}
}

void idcoli::ObjPhantom::CreateSphere(float InRadius)
{
	Size = mm::Vec3(InRadius);
	BasePrimitiveType = idcoli::PrimitiveType_Sphere;
}

void idcoli::ObjPhantom::CreateCapsule(float InHeight, float InRadius)
{
	Size = mm::Vec3(InRadius, InHeight, InRadius);
	BasePrimitiveType = idcoli::PrimitiveType_Capsule;
}

void idcoli::ObjPhantom::CreateBox(const mm::Vec3& InSize)
{
	Size = InSize;
	BasePrimitiveType = idcoli::PrimitiveType_Box;
}

void idcoli::ObjPhantom::CreateCharacter(float InHeight, float InRadius)
{
	Size = mm::Vec3(InRadius, InHeight, InRadius);
	BasePrimitiveType = idcoli::PrimitiveType_CharCapsule;
}

bool idcoli::ObjPhantom::TestCheckSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	return idcoli::Primitive::TestCheckSphere(InResult, InInput, PrimitiveType, Primitive);
}

bool idcoli::ObjPhantom::TestCheckCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	return idcoli::Primitive::TestCheckCapsule(InResult, InInput, PrimitiveType, Primitive);
}

bool idcoli::ObjPhantom::TestCheckLine(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	return idcoli::Primitive::TestCheckLine(InResult, InInput, PrimitiveType, Primitive);
}

bool idcoli::ObjPhantom::TestResultSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	return idcoli::Primitive::TestResultSphere(InResult, InInput, PrimitiveType, Primitive);
}

bool idcoli::ObjPhantom::TestResultCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	return idcoli::Primitive::TestResultCapsule(InResult, InInput, PrimitiveType, Primitive);
}

bool idcoli::ObjPhantom::TestResultLine(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	return idcoli::Primitive::TestResultLine(InResult, InInput, PrimitiveType, Primitive);
}

bool idcoli::ObjPhantom::IsTestValid(const idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (Material.PropertyBitmap & InResult.OffMaterialPropertyBitmap)
	{
		return false;
	}

	if (IsReleaseAll())
	{
		return false;
	}

	if (InInput.MinSizeSqr != 0.0f and mm::Vec3::LengthSqr((AABB.Max - AABB.Min) * 0.5f) <= InInput.MinSizeSqr)
	{
		return false;
	}

	return true;
}
