#include "AttachActor.h"

#include "fw/Transform.h"

#include "gf/GfComTransform.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::AttachActor::AttachActor(const char* InName)
{
	Name = InName;
}

event::AttachActor::AttachActor(const char* InName, GfObjHandle InGameObjHandle)
{
	Name = InName;
	GameObjHandle = InGameObjHandle;
}

event::AttachActor::~AttachActor()
{
}

void event::AttachActor::SetGameObjHandle(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;
}

bool event::AttachActor::GetBoneMatrixGlobal(mm::Mat44& OutMatrix, const char* InBoneName) const
{
	mm::Mat44 BoneMatrix;

	if (not GetBoneMatrix(BoneMatrix, InBoneName))
	{
		OutMatrix = WorldMatrix;

		return false;
	}

	OutMatrix = mm::Mat44::Mul(BoneMatrix, WorldMatrix);

	return true;
}

bool event::AttachActor::GetBoneMatrix(mm::Mat44& OutMatrix, const char* InBoneName) const
{
	OutMatrix = mm::Mat44::Identity;

	if (mm::String::IsEmpty(InBoneName))
	{
		return false;
	}

	GfObjAcc GameObjAcc(GameObjHandle);
	fw::Transform BoneTransform;

	if (not GameObjAcc.GetBoneTransformByName(BoneTransform, InBoneName))
	{
		return false;
	}

	GfComTransform* TransformComponent = GfObjUtil::GetObj(GameObjHandle)->GetTransformComponent();

	mm::Mat44 BoneMatrix = mm::Mat44::RotationTranslation(BoneTransform.Rotation, BoneTransform.Position);
	mm::Mat44 InvWorldMatrix = mm::Mat44::Invert(mm::Mat44::YawPitchRollTranslation(mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation()), TransformComponent->GetPosition()));

	OutMatrix = mm::Mat44::Mul(BoneMatrix, InvWorldMatrix);

	return true;
}

void event::AttachActor::SetWorldMatrix(const mm::Mat44& InMatrix)
{
	WorldMatrix = InMatrix;
}

bool event::AttachActor::HasBone(const char* InBoneName) const
{
	mm::Mat44 BoneMatrix;

	return GetBoneMatrix(BoneMatrix, InBoneName);
}
