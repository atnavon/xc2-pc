#pragma once

#include "idcoli.h"

#include "AABB.h"

MM_NAMESPACE(idcoli)

enum PrimitiveType : uint32
{
	PrimitiveType_Sphere,
	PrimitiveType_Box,
	PrimitiveType_Capsule,
	PrimitiveType_CharCapsule,
	PrimitiveType_CharSphere,
	PrimitiveType_Poli,
	PrimitiveType_InvertedBox,
	PrimitiveType_InvertedCapsule,
};

struct PrimitiveSphere
{
	mm::Vec3 Center;
	float Radius;
};

struct PrimitiveCapsule
{
	mm::Vec3 Bottom;
	mm::Vec3 Top;
	mm::Vec3 Vector;
	idcoli::AABB AABB;
	float Radius;
	float HeightSqr;
	float HeightSqrRcp;
};

struct PrimitiveBox
{
	mm::Mat44 RotationScaleMatrix;
	mm::Mat44 InvRotationScaleMatrix;
	mm::Vec3 Center;
	mm::Vec3 Size;
	idcoli::AABB AABB;
	float Scale;
	float ScaleRcp;
};

struct PrimitiveLine
{
	mm::Vec3 Start;
	mm::Vec3 End;
	mm::Vec3 Vector;
	mm::Vec3 Direction;
	idcoli::AABB AABB;
	float LengthSqr;
	float Length;
};

struct PrimitiveRay
{
	idcoli::PrimitiveLine LineFront;
	idcoli::PrimitiveLine LineBack;
};

struct PrimitivePoli
{
	idcoli::ObjGrandCharPart* Part;
};

struct PrimitiveSubBase
{
	union
	{
		idcoli::PrimitiveSphere Sphere;
		idcoli::PrimitiveCapsule Capsule;
	};
	mm::Vec3 Move;
};

union Primitive
{
	idcoli::PrimitiveSphere Sphere;
	idcoli::PrimitiveCapsule Capsule;
	idcoli::PrimitiveBox Box;
	idcoli::PrimitiveLine Line;
	idcoli::PrimitiveRay Ray;
	idcoli::PrimitivePoli Poli;
	idcoli::PrimitiveSubBase SubBase;

	Primitive()
	{
	}

	static void CreateBase(idcoli::PrimitiveType InType, idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseSphere(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseBox(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseCharacter(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseInvertedBox(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseInvertedCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateBaseBoneCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Mat44& InLinkMatrix, const mm::Vec3& InSize);
	static void CreateBasePoli(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize);
	static void CreateSubBaseCharacter(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize, bool bInMoveReset);
	static void CreateSphere(idcoli::PrimitiveSphere& OutSphere, const mm::Vec3& InCenter, float InRadius);
	static void CreateSphere(idcoli::PrimitiveSphere& OutSphere, const idcoli::Input& InInput);
	static void CreateCapsule(idcoli::PrimitiveCapsule& OutCapsule, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius);
	static void CreateCapsule(idcoli::PrimitiveCapsule& OutCapsule, const idcoli::Input& InInput);
	static void CreateLine(idcoli::PrimitiveLine& OutLine, const mm::Vec3& InStart, const mm::Vec3& InEnd);
	static void CreateLine(idcoli::PrimitiveLine& OutLine, const mm::Vec3& InStart, const mm::Vec3& InDirection, float InLength);
	static void CreateLine(idcoli::PrimitiveLine& OutLine, const idcoli::Input& InInput);
	static void CreateRay(idcoli::PrimitiveRay& OutRay, const mm::Vec3& InStart, const mm::Vec3& InDirection, float InFrontLength, float InBackLength);
	static void CreateInstance(idcoli::bin::InstanceData& OutInstance, const mm::Mat44& InMatrix, const mm::Vec3& InBoundsMax, const mm::Vec3& InBoundsMin);
	static void AddBounds(idcoli::AABB& InAABB, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static void AddBoundsSphere(idcoli::AABB& InAABB, const idcoli::Primitive& InPrimitive);
	static void AddBoundsBox(idcoli::AABB& InAABB, const idcoli::Primitive& InPrimitive);
	static void AddBoundsCapsule(idcoli::AABB& InAABB, const idcoli::Primitive& InPrimitive);
	static void GetShape(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static void GetShapeSphere(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive);
	static void GetShapeBox(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive);
	static void GetShapeCapsule(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive);
	static void GetShapePoli(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive);
	static bool TestCheckSphere(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestCheckSphereSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckSphereBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckSphereCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckSphereInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckSphereInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestCheckCapsuleSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckCapsuleBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckCapsuleCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckCapsuleInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckCapsuleInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckBox(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestCheckBoxSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckBoxCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckBoxInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckLine(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestCheckLineSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckLineBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckLineCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckLineInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckLineInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckRay(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestCheckRaySphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckRayBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckRayCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckRayInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestCheckRayInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultSphere(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestResultSphereSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultSphereBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultSphereCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultSphereInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultSphereInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestResultCapsuleSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultCapsuleBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultCapsuleCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultCapsuleInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultCapsuleInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultLine(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestResultLineSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultLineBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultLineCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultLineInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultLineInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultRay(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive);
	static bool TestResultRaySphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultRayBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultRayCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultRayInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
	static bool TestResultRayInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive);
};

MM_NAMESPACE_END()
