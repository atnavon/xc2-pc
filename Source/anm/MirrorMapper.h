#pragma once

#include "anm.h"

#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class MirrorMapper : public mm::BinaryRefObj
{
public:
	explicit MirrorMapper(const anm::Skeleton* InSkeleton, const uint16* InBoneIndexTable, const mm::Quat& InAxis, mm::MemHandle InMemHandle);
	virtual ~MirrorMapper() override;
	void CalcBoneInvariants(const mm::Quat& InAxis);
	void MirrorPose(const anm::Binding* InSourceBinding, const anm::Binding* InBinding, const anm::Transform* InSourceTransforms, anm::Transform* OutTransforms) const;
	void MirrorExtractMotion(const anm::Transform& InTransform, anm::Transform& OutTransform) const;
	const anm::Skeleton* GetSkeleton() const;
	const mm::Vector<uint16>& GetBoneIndexTable() const;

private:
	const anm::Skeleton* Skeleton = nullptr;
	mm::Vector<uint16> BoneIndexTable;
	mm::Vector<mm::Quat> BoneInvariants;
};

MM_NAMESPACE_END()
