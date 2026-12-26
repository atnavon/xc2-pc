#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

struct Transform
{
	static fw::Transform Identity;

	static fw::Transform Mul(const fw::Transform& InTransform1, const fw::Transform& InTransform2);
	static fw::Transform Mul(const fw::Transform& InTransform1, const fw::Transform& InTransform2, float InScale);
	static fw::Transform Invert(const fw::Transform& InTransform);
	static mm::Vec3 TransformPos(const fw::Transform& InTransform, const mm::Vec3& InPos);
	static mm::Vec3 InverseTransformPos(const fw::Transform& InTransform, const mm::Vec3& InPos);
	static mm::Vec3 TransformDir(const fw::Transform& InTransform, const mm::Vec3& InDir);
	static mm::Vec3 InverseTransformDir(const fw::Transform& InTransform, const mm::Vec3& InDir);

	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Quat Rotation = mm::Quat::Identity;
};

MM_NAMESPACE_END()
