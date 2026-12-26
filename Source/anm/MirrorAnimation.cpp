#include "MirrorAnimation.h"

#include "Binding.h"
#include "ExtraTrackSlot.h"
#include "MirrorMapper.h"
#include "Skeleton.h"

#include "mm/PackedBufferBuilder.h"

anm::MirrorAnimation::MirrorAnimation(const anm::Binding* InSourceBinding, const anm::MirrorMapper* InMapper, mm::MemHandle InMemHandle)
	: anm::Animation(InMemHandle)
{
	SourceBinding = InSourceBinding;
	SourceBinding->AddRef();

	Mapper = InMapper;
	Mapper->AddRef();

	SourceTransforms.Initialize(InMemHandle);
	SourceTransforms.Resize(InSourceBinding->GetBoneCount());

	MM_ASSERT(InSourceBinding->GetBoneCount() == InMapper->GetSkeleton()->GetBoneCount());

	const anm::Animation* SourceAnimation = InSourceBinding->GetAnimation();

	NameStorage = SourceAnimation->GetName();
	NameStorage.Append("_mirror");

	Name = NameStorage;
	Type = anm::AnimationType_Mirror;
	SpaceMode = SourceAnimation->GetSpaceMode();
	PlayMode = SourceAnimation->GetPlayMode();
	BlendMode = SourceAnimation->GetBlendMode();
	FPS = SourceAnimation->GetFPS();
	InvFPS = SourceAnimation->GetInvFPS();
	FrameCount = SourceAnimation->GetFrameCount();
	Notifies = SourceAnimation->GetNotifies();
	Locomotion = nullptr;
}

anm::MirrorAnimation::~MirrorAnimation()
{
	mm::Release(Mapper);
	mm::Release(SourceBinding);
	mm::Free(MemHandle, WorkBuffer);
}

void anm::MirrorAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const
{
	for (uint32 i = 0; i < SourceBinding->GetBoneCount(); ++i)
	{
		if (SourceBinding->GetBoneIndexTable()[i] == NO_INDEX)
		{
			SourceTransforms[i] = Mapper->GetSkeleton()->GetBoneTransforms()[i];
		}
	}

	SourceBinding->GetAnimation()->SampleTracks(InTime, SourceBinding, SourceTransforms.GetData());

	Mapper->MirrorPose(SourceBinding, InBinding, SourceTransforms.GetData(), OutTransforms);
}

bool anm::MirrorAnimation::GetExtractMotion(float InTime, anm::Transform& OutTransform) const
{
	anm::Transform Transform;

	if (not SourceBinding->GetAnimation()->GetExtractMotion(InTime, Transform))
	{
		return false;
	}

	Mapper->MirrorExtractMotion(Transform, OutTransform);

	return true;
}

bool anm::MirrorAnimation::GetDeltaExtractMotion(float InTime, float InDuration, bool bInLoop, anm::Transform& OutTransform) const
{
	anm::Transform Transform;

	if (not SourceBinding->GetAnimation()->GetDeltaExtractMotion(InTime, InDuration, bInLoop, Transform))
	{
		return false;
	}

	Mapper->MirrorExtractMotion(Transform, OutTransform);

	return true;
}

anm::Binding* anm::MirrorAnimation::CreateBinding()
{
	uint32 BoneCount = SourceBinding->GetBoneCount();

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<uint16>(BoneCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(MemHandle));

	anm::Binding* Binding = mm::New<anm::Binding>(MM_TAG_ALLOC(MemHandle), MemHandle);

	Binding->AddRef();
	Binding->SetAnimation(this);

	uint16* BoneIndexTable = Builder.AddMany<uint16>(BoneCount);

	for (uint32 i = 0; i < BoneCount; ++i)
	{
		BoneIndexTable[i] = Mapper->GetBoneIndexTable()[i];
	}

	Binding->SetBoneIndexTable(BoneIndexTable, BoneCount);
	Binding->SetExtraTrackSlotBindings(SourceBinding->GetExtraTrackSlotBindings().GetData(), SourceBinding->GetExtraTrackSlotCount());

	return Binding;
}

const anm::Binding* anm::MirrorAnimation::GetSourceBinding() const
{
	return SourceBinding;
}

const anm::MirrorMapper* anm::MirrorAnimation::GetMapper() const
{
	return Mapper;
}
