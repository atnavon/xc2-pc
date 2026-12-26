#include "AABB.h"

void idcoli::AABB::Invalidate(idcoli::AABB& InAABB)
{
	InAABB.Max = mm::Vec3(-100000.0f);
	InAABB.Min = mm::Vec3(100000.0f);
}

void idcoli::AABB::Create(idcoli::AABB& InAABB, const mm::Vec3& InMin, const mm::Vec3& InMax)
{
	InAABB.Min = InMin;
	InAABB.Max = InMax;
}

void idcoli::AABB::CreateAABB(idcoli::AABB& InAABB, const idcoli::AABB& InAABB2)
{
	InAABB = InAABB2;
}

void idcoli::AABB::AddAABB(idcoli::AABB& InAABB, const idcoli::AABB& InAABB2)
{
	InAABB.Max = mm::Vec3::Max(InAABB.Max, InAABB2.Max);
	InAABB.Min = mm::Vec3::Min(InAABB.Min, InAABB2.Min);
}

void idcoli::AABB::CreatePoint(idcoli::AABB& InAABB, const mm::Vec3& InPosition)
{
	InAABB.Max = InPosition;
	InAABB.Min = InPosition;
}

void idcoli::AABB::AddPoint(idcoli::AABB& InAABB, const mm::Vec3& InPosition)
{
	InAABB.Max = mm::Vec3::Max(InAABB.Max, InPosition);
	InAABB.Min = mm::Vec3::Min(InAABB.Min, InPosition);
}

void idcoli::AABB::CreateSphere(idcoli::AABB& InAABB, const mm::Vec3& InCenter, float InRadius)
{
	InAABB.Max = InCenter + mm::Vec3(InRadius);
	InAABB.Min = InCenter - mm::Vec3(InRadius);
}

void idcoli::AABB::AddSphere(idcoli::AABB& InAABB, const mm::Vec3& InCenter, float InRadius)
{
	InAABB.Max = mm::Vec3::Max(InAABB.Max, InCenter + mm::Vec3(InRadius));
	InAABB.Min = mm::Vec3::Min(InAABB.Min, InCenter - mm::Vec3(InRadius));
}

void idcoli::AABB::Translate(idcoli::AABB& InAABB, const mm::Vec3& InTranslation)
{
	InAABB.Max += InTranslation;
	InAABB.Min += InTranslation;
}

void idcoli::AABB::Expand(idcoli::AABB& InAABB, const mm::Vec3& InAmount)
{
	InAABB.Max += InAmount;
	InAABB.Min -= InAmount;
}

bool idcoli::AABB::IntersectsAABB(const idcoli::AABB& InAABB1, const idcoli::AABB& InAABB2)
{
	if (mm::Vec3::AnyLessThan(InAABB1.Max, InAABB2.Min) or mm::Vec3::AnyGreaterThan(InAABB1.Min, InAABB2.Max))
	{
		return false;
	}

	return true;
}

bool idcoli::AABB::IntersectsOBB(const idcoli::AABB& InAABB, const idcoli::OBB& InOBB)
{
	mm::Vec3 Size = (InAABB.Max - InAABB.Min) * 0.5f;
	mm::Vec3 Center = InAABB.Min + Size;
	mm::Vec3 Vector = InOBB.Center - Center;

	if (mm::Math::Abs((Vector.Y * InOBB.Size.Z) - (Vector.Z * InOBB.Size.Y)) > ((Size.Y * InOBB.SizeAbs.Z) + (Size.Z * InOBB.SizeAbs.Y)))
	{
		return false;
	}

	if (mm::Math::Abs((Vector.Z * InOBB.Size.X) - (Vector.X * InOBB.Size.Z)) > ((Size.X * InOBB.SizeAbs.Z) + (Size.Z * InOBB.SizeAbs.X)))
	{
		return false;
	}

	if (mm::Math::Abs((Vector.X * InOBB.Size.Y) - (Vector.Y * InOBB.Size.X)) > ((Size.X * InOBB.SizeAbs.Y) + (Size.Y * InOBB.SizeAbs.X)))
	{
		return false;
	}

	return true;
}

bool idcoli::AABB::IntersectsSphere(const idcoli::AABB& InAABB, const mm::Vec3& InCenter, float InRadius)
{
	if (mm::Vec3::AnyLessThan(InAABB.Max, InCenter - mm::Vec3(InRadius)) or mm::Vec3::AnyGreaterThan(InAABB.Min, InCenter + mm::Vec3(InRadius)))
	{
		return false;
	}

	return true;
}
