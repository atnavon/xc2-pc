#include "Transform.h"

fw::Transform fw::Transform::Identity = fw::Transform();

fw::Transform fw::Transform::Mul(const fw::Transform& InTransform1, const fw::Transform& InTransform2)
{
	fw::Transform Result;

	Result.Rotation = mm::Quat::Mul(InTransform2.Rotation, InTransform1.Rotation);
	Result.Position = InTransform1.Position + mm::Quat::Rotate(InTransform1.Rotation, InTransform2.Position);

	return Result;
}

fw::Transform fw::Transform::Mul(const fw::Transform& InTransform1, const fw::Transform& InTransform2, float InScale)
{
	fw::Transform Result;

	Result.Rotation = mm::Quat::Mul(InTransform2.Rotation, InTransform1.Rotation);
	Result.Position = InTransform1.Position + mm::Quat::Rotate(InTransform1.Rotation, InTransform2.Position) * InScale;

	return Result;
}

fw::Transform fw::Transform::Invert(const fw::Transform& InTransform)
{
	fw::Transform Result;

	Result.Rotation = mm::Quat::Invert(InTransform.Rotation);
	Result.Position = mm::Quat::Rotate(Result.Rotation, -InTransform.Position);

	return Result;
}

mm::Vec3 fw::Transform::TransformPos(const fw::Transform& InTransform, const mm::Vec3& InPos)
{
	return InTransform.Position + mm::Quat::Rotate(InTransform.Rotation, InPos);
}

mm::Vec3 fw::Transform::InverseTransformPos(const fw::Transform& InTransform, const mm::Vec3& InPos)
{
	return mm::Quat::InverseRotate(InTransform.Rotation, InPos - InTransform.Position);
}

mm::Vec3 fw::Transform::TransformDir(const fw::Transform& InTransform, const mm::Vec3& InDir)
{
	return mm::Quat::Rotate(InTransform.Rotation, InDir);
}

mm::Vec3 fw::Transform::InverseTransformDir(const fw::Transform& InTransform, const mm::Vec3& InDir)
{
	return mm::Quat::InverseRotate(InTransform.Rotation, InDir);
}
