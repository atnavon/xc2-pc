#include "InputUtil.h"

#include "GrandBinary.h"
#include "Query.h"

idcoli::Input idcoli::InputUtil::MakeLine(const mm::Vec3& InStart, const mm::Vec3& InEnd)
{
	idcoli::Input Input;

	idcoli::AABB::CreatePoint(Input.AABB, InStart);
	idcoli::AABB::AddPoint(Input.AABB, InEnd);

	Input.Pos1 = InStart;
	Input.Pos2 = InEnd;
	Input.Position = InStart;
	Input.Vector = InEnd - InStart;
	Input.Length = mm::Vec3::Length(Input.Vector);
	Input.MinSizeSqr = 0.0f;
	Input.OBB.Size = Input.Vector * 0.5f;
	Input.OBB.Center = InStart + Input.OBB.Size;
	Input.OBB.SizeAbs = mm::Vec3::Abs(Input.OBB.Size) + mm::Vec3(MM_SMALL_FLOAT);

	idcoli::Primitive::CreateLine(Input.Primitive.Line, Input);

	return Input;
}

idcoli::Input idcoli::InputUtil::MakeLine(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData)
{
	mm::Vec3 InstancePos = mm::Mat44::GetTranslation(InInstanceData->WorldMatrix);
	mm::Vec3 Start = mm::Mat44::TransformDir(InInstanceData->InvRotationScaleMatrix, InInput.Pos1 - InstancePos);
	mm::Vec3 End = mm::Mat44::TransformDir(InInstanceData->InvRotationScaleMatrix, InInput.Pos2 - InstancePos);

	idcoli::Input Input = MakeLine(Start, End);

	Input.MinSizeSqr = InInput.MinSizeSqr;

	return Input;
}

idcoli::Input idcoli::InputUtil::MakeSphere(const mm::Vec3& InCenter, float InRadius)
{
	idcoli::Input Input;

	idcoli::AABB::CreateSphere(Input.AABB, InCenter, InRadius);

	Input.Position = InCenter;
	Input.Param1 = InRadius;
	Input.Param2 = mm::Math::Sqr(InRadius);
	Input.MinSizeSqr = 0.0f;

	idcoli::Primitive::CreateSphere(Input.Primitive.Sphere, Input);

	return Input;
}

idcoli::Input idcoli::InputUtil::MakeSphere(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData)
{
	mm::Vec3 InstancePos = mm::Mat44::GetTranslation(InInstanceData->WorldMatrix);
	mm::Vec3 Center = mm::Mat44::TransformDir(InInstanceData->InvRotationScaleMatrix, InInput.Position - InstancePos);
	float Radius = InInput.Param1 * mm::Mat44::Length(InInstanceData->InvRotationScaleMatrix);

	idcoli::Input Input = MakeSphere(Center, Radius);

	Input.MinSizeSqr = InInput.MinSizeSqr;

	return Input;
}

idcoli::Input idcoli::InputUtil::MakeCapsule(const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius)
{
	idcoli::Input Input;

	idcoli::AABB::CreateSphere(Input.AABB, InBottom, InRadius);
	idcoli::AABB::AddSphere(Input.AABB, InTop, InRadius);

	Input.Pos1 = InBottom;
	Input.Pos2 = InTop;
	Input.Position = InBottom;
	Input.Vector = InTop - InBottom;
	Input.Length = mm::Vec3::Length(Input.Vector);
	Input.Param1 = InRadius;
	Input.Param2 = mm::Math::Sqr(InRadius);
	Input.MinSizeSqr = 0.0f;

	idcoli::Primitive::CreateCapsule(Input.Primitive.Capsule, Input);

	return Input;
}

idcoli::Input idcoli::InputUtil::MakeCapsule(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData)
{
	mm::Vec3 InstancePos = mm::Mat44::GetTranslation(InInstanceData->WorldMatrix);
	mm::Vec3 Bottom = mm::Mat44::TransformDir(InInstanceData->InvRotationScaleMatrix, InInput.Pos1 - InstancePos);
	mm::Vec3 Top = mm::Mat44::TransformDir(InInstanceData->InvRotationScaleMatrix, InInput.Pos2 - InstancePos);
	float Radius = InInput.Param1 * mm::Mat44::Length(InInstanceData->InvRotationScaleMatrix);

	idcoli::Input Input = MakeCapsule(Bottom, Top, Radius);

	Input.MinSizeSqr = InInput.MinSizeSqr;

	return Input;
}

idcoli::Input idcoli::InputUtil::MakeBox(const idcoli::PrimitiveBox& InBox)
{
	idcoli::Input Input;

	Input.Primitive.Box = InBox;
	Input.AABB = InBox.AABB;
	Input.MinSizeSqr = 0.0f;

	return Input;
}
