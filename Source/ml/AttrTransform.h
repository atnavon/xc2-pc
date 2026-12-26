#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum AttrTransformFlag : uint8
{
	AttrTransformFlag_PendingSetMatrix,
	AttrTransformFlag_PendingAddQuat,
	AttrTransformFlag_PendingSetQuat,
	AttrTransformFlag_ZUp,
	AttrTransformFlag_COUNT,
};

MM_ENUM_BITMAP(AttrTransformFlag, AttrTransformFlags);

class AttrTransform
{
public:
	void Update();
	void Clear();
	void SetZUp(bool bInEnable);

	MM_FORCEINLINE void __vectorcall SetTranslation(mm::Vec3 InTranslation)
	{
		PendingPosition = InTranslation;
	}

	MM_FORCEINLINE void __vectorcall AddTranslation(mm::Vec3 InTranslation)
	{
		PendingPosition += InTranslation;
	}

	MM_FORCEINLINE void __vectorcall SetRotation(mm::Vec3 InRotation)
	{
		PendingRotation = InRotation;
	}

	MM_FORCEINLINE void __vectorcall AddRotation(mm::Vec3 InRotation)
	{
		PendingRotation += InRotation;
	}

	MM_FORCEINLINE void __vectorcall SetScale(mm::Vec3 InScale)
	{
		Scale = InScale;
	}

	MM_FORCEINLINE void __vectorcall AddScale(mm::Vec3 InScale)
	{
		Scale += InScale;
		Scale = mm::Vec3::Max(Scale, mm::Vec3(0.001f));
	}

	MM_FORCEINLINE void __vectorcall SetMatrix(mm::Mat44 InMatrix)
	{
		PendingMatrix = InMatrix;
		Flags.Set(ml::AttrTransformFlag_PendingSetMatrix);
	}

	MM_FORCEINLINE void __vectorcall AddQuat(mm::Quat InQuat)
	{
		PendingQuat = InQuat;
		Flags.Set(ml::AttrTransformFlag_PendingAddQuat);
	}

	MM_FORCEINLINE void __vectorcall SetQuat(mm::Quat InQuat)
	{
		PendingQuat = InQuat;
		Flags.Set(ml::AttrTransformFlag_PendingSetQuat);
	}

	MM_FORCEINLINE const mm::Vec3& GetPosition() const
	{
		return Position;
	}

	MM_FORCEINLINE const mm::Vec3& GetRotation() const
	{
		return Rotation;
	}

	MM_FORCEINLINE const mm::Vec3& GetScale() const
	{
		return Scale;
	}

	MM_FORCEINLINE const mm::Mat44& GetMatrix() const
	{
		return Matrix;
	}

	MM_FORCEINLINE const mm::Mat44& GetInvMatrix() const
	{
		return InvMatrix;
	}

	MM_FORCEINLINE const mm::Quat& GetQuat() const
	{
		return Quat;
	}

private:
	mm::Vec3 PendingPosition;
	mm::Vec3 Position;
	mm::Vec3 Scale;
	mm::Mat44 PendingMatrix;
	mm::Mat44 Matrix;
	mm::Mat44 InvMatrix;
	mm::Vec3 PendingRotation;
	mm::Vec3 Rotation;
	mm::Quat PendingQuat;
	mm::Quat Quat;
	ml::AttrTransformFlags Flags;
};

MM_NAMESPACE_END()
