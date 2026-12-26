#pragma once

#include "fw.h"

#include "IAnimPoseModifier.h"

#include "mm/InlineVector.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

struct AnimPoseBoneFrame
{
	uint16 BoneIndex;
	mm::Ref<fw::ReferenceFrame> Frame;
};

class AnimPoseModifier : public fw::IAnimPoseModifier
{
public:
	AnimPoseModifier();
	virtual ~AnimPoseModifier() override;
	virtual void IAnimPoseModifier_Apply() override;
	void Bind(anm::Pose* InPose, fw::ModelObj* InModelObj, anm::ExtraTrackBuffer* InExtraTrackBuffer, mm::MemHandle InMemHandle);
	void Unbind();
	bool IsBound() const;
	void BindBoneFrame(uint16 InBoneIndex, fw::ReferenceFrame* InFrame);
	void UnbindBoneFrame(fw::ReferenceFrame* InFrame);

private:
	fw::ModelObj* ModelObj = nullptr;
	anm::Pose* Pose = nullptr;
	anm::ExtraTrackBuffer* ExtraTrackBuffer = nullptr;
	mm::Vector<uint16> BoneIndices;
	mm::Vector<uint16> ExtraTrackIndices;
	mm::InlineVector<fw::AnimPoseBoneFrame, 256> BoneFrames;
};

MM_NAMESPACE_END()
