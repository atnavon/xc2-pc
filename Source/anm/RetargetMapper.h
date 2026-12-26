#pragma once

#include "anm.h"

#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class RetargetMapper : public mm::BinaryRefObj
{
public:
	explicit RetargetMapper(const anm::Skeleton* InSourceSkeleton, const anm::Skeleton* InTargetSkeleton, mm::MemHandle InMemHandle);
	virtual ~RetargetMapper() override;
	const anm::Skeleton* GetSourceSkeleton() const;
	const anm::Skeleton* GetTargetSkeleton() const;
	const mm::Vector<uint16>& GetBoneIndexTable() const;
	const mm::Vector<mm::Vector<uint16>>& GetExtraTrackIndexTable() const;

private:
	const anm::Skeleton* SourceSkeleton = nullptr;
	const anm::Skeleton* TargetSkeleton = nullptr;
	mm::Vector<uint16> BoneIndexTable;
	mm::Vector<mm::Vector<uint16>> ExtraTrackIndexTable;
};

MM_NAMESPACE_END()
