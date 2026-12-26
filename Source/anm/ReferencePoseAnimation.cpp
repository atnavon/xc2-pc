#include "ReferencePoseAnimation.h"

#include "Binding.h"
#include "Skeleton.h"

#include "mm/PackedBufferBuilder.h"

anm::ReferencePoseAnimation::ReferencePoseAnimation(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle)
	: anm::Animation(InMemHandle)
{
	Skeleton = InSkeleton;
	Skeleton->AddRef();

	Name = "reference_pose";
	Type = anm::AnimationType_ReferencePose;
	SpaceMode = anm::AnimationSpaceMode_Local;
	PlayMode = anm::AnimationPlayMode_Single;
	BlendMode = anm::AnimationBlendMode_Blend;
	FPS = anm::FRAME_RATE;
	InvFPS = 1.0f / anm::FRAME_RATE;
	FrameCount = 1;
	Notifies.Clear();
	Locomotion = nullptr;
}

anm::ReferencePoseAnimation::~ReferencePoseAnimation()
{
	mm::Release(Skeleton);
}

void anm::ReferencePoseAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const
{
	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		uint16 BoneIndex = InBinding->GetBoneIndexTable()[i];

		if (BoneIndex != NO_INDEX)
		{
			OutTransforms[i] = Skeleton->GetBoneTransforms()[BoneIndex];
		}
	}
}

anm::Binding* anm::ReferencePoseAnimation::CreateBinding()
{
	uint32 BoneCount = Skeleton->GetBoneCount();

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<anm::Binding>();
	Builder.Reserve<uint16>(BoneCount);

	Builder.Allocate(MM_TAG_ALLOC(MemHandle));

	anm::Binding* Binding = Builder.Add<anm::Binding>(MemHandle);

	Binding->AddRef();
	Binding->SetAnimation(this);

	uint16* BoneIndexTable = Builder.AddMany<uint16>(BoneCount);

	for (uint32 i = 0; i < BoneCount; ++i)
	{
		BoneIndexTable[i] = i;
	}

	Binding->SetBoneIndexTable(BoneIndexTable, BoneCount);

	return Binding;
}
