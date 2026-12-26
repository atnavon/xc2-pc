#pragma once

#include "anm.h"

#include "mm/BinaryRefObj.h"
#include "mm/Bitmap.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

enum PoseFlag : uint8
{
	PoseFlag_SyncLS,
	PoseFlag_SyncMS,
	PoseFlag_COUNT,
};

MM_ENUM_BITMAP(PoseFlag, PoseFlags);

class Pose : public mm::BinaryRefObj
{
public:
	explicit Pose(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle);
	virtual ~Pose() override;
	void SetReferencePose();
	void SyncLS();
	void SyncMS();
	void CalcBoneLS(uint32 InBoneIndex);
	void CalcBoneMS(uint32 InBoneIndex);
	mm::Mat44 CalcMatrixMS(uint32 InBoneIndex) const;
	void MakeAllChildrenLS(uint32 InBoneIndex);
	void MakeAllChildrenMS(uint32 InBoneIndex);
	anm::Transform& AccessBoneLS(uint32 InBoneIndex);
	anm::Transform& AccessBoneMS(uint32 InBoneIndex, bool bInChildrenLocal);
	const anm::Transform& GetBoneLS(uint32 InBoneIndex);
	const anm::Transform& GetBoneMS(uint32 InBoneIndex);
	const mm::Vec3& GetPositionLS(uint32 InBoneIndex);
	const mm::Vec3& GetPositionMS(uint32 InBoneIndex);
	const mm::Quat& GetRotationLS(uint32 InBoneIndex);
	const mm::Quat& GetRotationMS(uint32 InBoneIndex);
	void SetBoneLS(uint32 InBoneIndex, const anm::Transform& InTransform);
	void SetBoneMS(uint32 InBoneIndex, const anm::Transform& InTransform, bool bInChildrenLocal);
	void SetPositionLS(uint32 InBoneIndex, const mm::Vec3& InPosition);
	void SetPositionMS(uint32 InBoneIndex, const mm::Vec3& InPosition, bool bInChildrenLocal);
	void SetRotationLS(uint32 InBoneIndex, const mm::Quat& InRotation);
	void SetRotationMS(uint32 InBoneIndex, const mm::Quat& InRotation, bool bInChildrenLocal);
	void SetDirtyLS(uint32 InBoneIndex);
	void SetDirtyMS(uint32 InBoneIndex);
	mm::Vector<anm::Transform>& AccessSyncedPoseLS();
	mm::Vector<anm::Transform>& AccessSyncedPoseMS();
	const anm::Skeleton* GetSkeleton() const;

private:
	const anm::Skeleton* Skeleton = nullptr;
	anm::PoseFlags Flags;
	mm::Bitmap32 DirtyBitmapLS;
	mm::Bitmap32 DirtyBitmapMS;
	mm::Bitmap32 ParentDirtyBitmap;
	mm::Vector<anm::Transform> TransformsLS;
	mm::Vector<anm::Transform> TransformsMS;
};

MM_NAMESPACE_END()
