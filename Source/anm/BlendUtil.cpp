#include "BlendUtil.h"

#include "Skeleton.h"
#include "Transform.h"

void anm::BlendUtil::BlendPose(uint32 InCount, float InWeight, const anm::Transform* InSrcTransforms, const float* InSrcWeights, anm::Transform* InOutDstTransforms, float* InOutDstWeights)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		float Weight = InWeight * InSrcWeights[i];

		if (Weight > 0.0f)
		{
			InOutDstTransforms[i].Position += InSrcTransforms[i].Position * Weight;
			InOutDstTransforms[i].Scale += InSrcTransforms[i].Scale * Weight;
			InOutDstTransforms[i].Rotation += mm::Quat::Shortest(InSrcTransforms[i].Rotation, InOutDstTransforms[i].Rotation) * Weight;
		}

		InOutDstWeights[i] += Weight;
	}
}

void anm::BlendUtil::BlendExtraTracks(uint32 InCount, float InWeight, const uint16* InIndexTable, const float* InSrcValues, float* InOutDstValues, float* InOutDstWeights)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		if (InIndexTable[i] != NO_INDEX)
		{
			InOutDstValues[i] += InSrcValues[i] * InWeight;
			InOutDstWeights[i] += InWeight;
		}
	}
}

void anm::BlendUtil::BlendAddPose(uint32 InCount, float InWeight, const anm::Transform* InSrcTransforms, const float* InSrcWeights, anm::Transform* InOutDstTransforms)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		float Weight = InWeight * InSrcWeights[i];

		if (Weight > 0.0f)
		{
			anm::Transform AddTransform = anm::Transform::Mul(InOutDstTransforms[i], InSrcTransforms[i]);

			InOutDstTransforms[i].Position = mm::Vec3::Lerp(InOutDstTransforms[i].Position, AddTransform.Position, Weight);
			InOutDstTransforms[i].Rotation = mm::Quat::NlerpShortest(InOutDstTransforms[i].Rotation, AddTransform.Rotation, Weight);
			InOutDstTransforms[i].Scale = mm::Vec3::Lerp(InOutDstTransforms[i].Scale, AddTransform.Scale, Weight);
		}
	}
}

void anm::BlendUtil::BlendAddExtraTracks(uint32 InCount, float InWeight, const uint16* InIndexTable, const float* InSrcValues, float* InOutDstValues)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		if (InIndexTable[i] != NO_INDEX)
		{
			InOutDstValues[i] += InSrcValues[i] * InWeight;
		}
	}
}

void anm::BlendUtil::NormalizePose(const anm::Skeleton* InSkeleton, const float* InWeights, anm::Transform* OutTransforms)
{
	for (uint32 i = 0; i < InSkeleton->GetBoneCount(); ++i)
	{
		float Weight = InWeights[i];

		if (Weight == 0.0f)
		{
			OutTransforms[i] = InSkeleton->GetBoneTransforms()[i];
		}
		else
		{
			float WeightRcp = mm::Math::Rcp(Weight);

			OutTransforms[i].Position = OutTransforms[i].Position * WeightRcp;
			OutTransforms[i].Rotation = mm::Quat::Normalize(OutTransforms[i].Rotation * WeightRcp);
			OutTransforms[i].Scale = OutTransforms[i].Scale * WeightRcp;
		}
	}
}

void anm::BlendUtil::NormalizePoseMS(const anm::Skeleton* InSkeleton, const float* InWeights, anm::Transform* OutTransforms)
{
	for (uint32 i = 0; i < InSkeleton->GetBoneCount(); ++i)
	{
		float Weight = InWeights[i];

		if (Weight == 0.0f)
		{
			uint16 ParentBoneIndex = InSkeleton->GetParentBoneIndices()[i];

			if (ParentBoneIndex != NO_INDEX)
			{
				OutTransforms[i] = anm::Transform::Mul(OutTransforms[ParentBoneIndex], InSkeleton->GetBoneTransforms()[i]);
			}
			else
			{
				OutTransforms[i] = InSkeleton->GetBoneTransforms()[i];
			}
		}
		else
		{
			float WeightRcp = mm::Math::Rcp(Weight);

			OutTransforms[i].Position = OutTransforms[i].Position * WeightRcp;
			OutTransforms[i].Rotation = mm::Quat::Normalize(OutTransforms[i].Rotation * WeightRcp);
			OutTransforms[i].Scale = OutTransforms[i].Scale * WeightRcp;
		}
	}
}

void anm::BlendUtil::NormalizeExtraTracks(uint32 InCount, const float* InRefValues, const float* InWeights, float* OutValues)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		float Weight = InWeights[i];

		if (Weight <= 0.0f)
		{
			OutValues[i] = InRefValues[i];
		}
		else if (Weight > 1.0f)
		{
			OutValues[i] = OutValues[i] / Weight;
		}
	}
}
