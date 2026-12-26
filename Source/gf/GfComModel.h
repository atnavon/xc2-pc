#pragma once

#include "gf.h"

#include "GfComponent.h"

#include "fw/AnimPoseModifier.h"
#include "fw/AnimVolumeFadeModifier.h"

MM_NAMESPACE(gf)

struct GfComModelParams
{
	uint32 ModelFileIndex = NO_INDEX;
	anm::Skeleton* Skeleton = nullptr;
	uint32 BoneFrameCapacity = 1;
	GfAssetHandle AssetHandle;
	uint8 ViewIndex = 0;
	bool bNoVolumeFadeControl = false;
	bool bDefaultScale = false;
	float Scale = 1.0f;
};

struct GfComModelFrameInfo
{
	uint16 Index = NO_INDEX;
	uint16 RefCount = 0;
	mm::Ref<fw::ReferenceFrame> Frame;
};

class GfComModel : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComModel, GfComponent);

	GfComModel();
	virtual ~GfComModel() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup(const GfComModelParams& InParams);
	bool CheckVolumeFadeControl();
	void SetVolumeFadeRatio(uint32 InMeshIndex, float InRatio);
	void SetScale(float InScale);
	bool CalcBoneReferenceRotation(uint16 InBoneIndex, mm::Quat& OutRotation) const;
	fw::ReferenceFrame* CreateBoneFrame(uint16 InBoneIndex);
	fw::ReferenceFrame* CreateMountFrame(uint16 InMountIndex);
	void DestroyBoneFrame(fw::ReferenceFrame* InFrame);
	void DestroyMountFrame(fw::ReferenceFrame* InFrame);
	fw::ReferenceFrame* CreateBoneFrame(const char* InBoneName);
	void DestroyBoneFrame(const char* InBoneName);
	fw::ReferenceFrame* GetBoneFrame(const char* InBoneName);
	bool AddBoneFrame(const char* InBoneName, fw::ReferenceFrame* InFrame);
	bool RemoveBoneFrame(const char* InBoneName, fw::ReferenceFrame* InFrame);
	GfComModelFrameInfo* FindBoneFrameInfo(uint16 InBoneIndex);
	GfComModelFrameInfo* FindMountFrameInfo(uint16 InMountIndex);
	fw::ModelObj* GetModelObj() const;
	fw::ReferenceFrame* GetFrame() const;
	anm::Skeleton* GetSkeleton() const;
	anm::Pose* GetPose() const;
	anm::ExtraTrackBuffer* GetExtraTrackBuffer() const;
	float GetScale() const;
	bool IsRender() const;

private:
	fw::ModelObj* ModelObj = nullptr;
	mm::Ref<fw::ReferenceFrame> Frame;
	anm::Skeleton* Skeleton = nullptr;
	anm::Pose* Pose = nullptr;
	anm::ExtraTrackBuffer* ExtraTrackBuffer = nullptr;
	GfAssetHandle AssetHandle;
	float Scale = 1.0f;
	fw::AnimPoseModifier PoseModifier;
	fw::AnimVolumeFadeModifier VolumeFadeModifier;
	mm::Vector<GfComModelFrameInfo> BoneFrameInfos;
	mm::Vector<GfComModelFrameInfo> MountFrameInfos;
};

MM_NAMESPACE_END()
