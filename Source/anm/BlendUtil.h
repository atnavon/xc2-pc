#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class BlendUtil : public mm::NoInstance
{
public:
	static void BlendPose(uint32 InCount, float InWeight, const anm::Transform* InSrcTransforms, const float* InSrcWeights, anm::Transform* InOutDstTransforms, float* InOutDstWeights);
	static void BlendExtraTracks(uint32 InCount, float InWeight, const uint16* InIndexTable, const float* InSrcValues, float* InOutDstValues, float* InOutDstWeights);
	static void BlendAddPose(uint32 InCount, float InWeight, const anm::Transform* InSrcTransforms, const float* InSrcWeights, anm::Transform* InOutDstTransforms);
	static void BlendAddExtraTracks(uint32 InCount, float InWeight, const uint16* InIndexTable, const float* InSrcValues, float* InOutDstValues);
	static void NormalizePose(const anm::Skeleton* InSkeleton, const float* InWeights, anm::Transform* OutTransforms);
	static void NormalizePoseMS(const anm::Skeleton* InSkeleton, const float* InWeights, anm::Transform* OutTransforms);
	static void NormalizeExtraTracks(uint32 InCount, const float* InRefValues, const float* InWeights, float* OutValues);
};

MM_NAMESPACE_END()
