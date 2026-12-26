#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class SpaceUtil : public mm::NoInstance
{
public:
	static bool FillMissingReferencePoseLS(const anm::Binding* InBinding, const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms);
	static bool FillMissingReferencePoseMS(const anm::Binding* InBinding, const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms);
	static void ConvertLSToMS(const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms);
	static void ConvertMSToLS(const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms);
	static void ConvertLSToMSPartial(const anm::Skeleton* InSkeleton, const bool* bInPartialTable, anm::Transform* InOutTransforms);
	static void ConvertMSToLSPartial(const anm::Skeleton* InSkeleton, const bool* bInPartialTable, anm::Transform* InOutTransforms);
};

MM_NAMESPACE_END()
