#pragma once

#include "idcoli.h"

MM_NAMESPACE(idcoli)

struct AABB
{
	mm::Vec3 Max;
	mm::Vec3 Min;

	static void Invalidate(idcoli::AABB& InAABB);
	static void Create(idcoli::AABB& InAABB, const mm::Vec3& InMin, const mm::Vec3& InMax);
	static void CreateAABB(idcoli::AABB& InAABB, const idcoli::AABB& InAABB2);
	static void AddAABB(idcoli::AABB& InAABB, const idcoli::AABB& InAABB2);
	static void CreatePoint(idcoli::AABB& InAABB, const mm::Vec3& InPosition);
	static void AddPoint(idcoli::AABB& InAABB, const mm::Vec3& InPosition);
	static void CreateSphere(idcoli::AABB& InAABB, const mm::Vec3& InCenter, float InRadius);
	static void AddSphere(idcoli::AABB& InAABB, const mm::Vec3& InCenter, float InRadius);
	static void Translate(idcoli::AABB& InAABB, const mm::Vec3& InTranslation);
	static void Expand(idcoli::AABB& InAABB, const mm::Vec3& InAmount);
	static bool IntersectsAABB(const idcoli::AABB& InAABB1, const idcoli::AABB& InAABB2);
	static bool IntersectsOBB(const idcoli::AABB& InAABB, const idcoli::OBB& InOBB);
	static bool IntersectsSphere(const idcoli::AABB& InAABB, const mm::Vec3& InCenter, float InRadius);
};

struct OBB
{
	mm::Vec3 Center;
	mm::Vec3 Size;
	mm::Vec3 SizeAbs;
};

MM_NAMESPACE_END()
