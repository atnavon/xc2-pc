#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

struct Transform
{
	static anm::Transform Identity;

	mm::Vec3 Position;
	mm::Quat Rotation;
	mm::Vec3 Scale;

	static anm::Transform __vectorcall Mul(const anm::Transform& InTransform1, const anm::Transform& InTransform2)
	{
		anm::Transform Result;

		Result.Rotation = mm::Quat::Mul(InTransform2.Rotation, InTransform1.Rotation);
		Result.Position = InTransform1.Position + mm::Quat::Rotate(InTransform1.Rotation, InTransform2.Position);
		Result.Scale = InTransform1.Scale * InTransform2.Scale;

		return Result;
	}

	static anm::Transform __vectorcall Invert(const anm::Transform& InTransform)
	{
		anm::Transform Result;

		Result.Rotation = mm::Quat::Invert(InTransform.Rotation);
		Result.Position = mm::Quat::Rotate(Result.Rotation, -InTransform.Position);
		Result.Scale = mm::Vec3::One / InTransform.Scale;

		return Result;
	}

	static mm::Mat44 __vectorcall Matrix(const anm::Transform& InTransform)
	{
		return mm::Mat44::RotationTranslationScaling(InTransform.Rotation, InTransform.Position, InTransform.Scale);
	}

	static mm::Vec3 TransformPos(const anm::Transform& InTransform, const mm::Vec3& InPos)
	{
		return InTransform.Position + mm::Quat::Rotate(InTransform.Rotation, InPos);
	}

	static mm::Quat TransformRot(const anm::Transform& InTransform, const mm::Quat& InRot)
	{
		return mm::Quat::Mul(InRot, InTransform.Rotation);
	}

	static mm::Vec3 TransformDir(const anm::Transform& InTransform, const mm::Vec3 & InDir)
	{
		return mm::Quat::Rotate(InTransform.Rotation, InDir);
	}
};

MM_NAMESPACE_END()
