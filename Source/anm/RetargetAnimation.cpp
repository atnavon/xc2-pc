#include "RetargetAnimation.h"

#include "Binding.h"
#include "ExtraTrackSlot.h"
#include "RetargetMapper.h"
#include "Skeleton.h"

#include "mm/PackedBufferBuilder.h"

anm::RetargetAnimation::RetargetAnimation(const anm::Binding* InSourceBinding, const anm::RetargetMapper* InMapper, mm::MemHandle InMemHandle)
	: anm::Animation(InMemHandle)
{
	SourceBinding = InSourceBinding;
	SourceBinding->AddRef();

	Mapper = InMapper;
	Mapper->AddRef();

	MM_ASSERT(InSourceBinding->GetBoneCount() == InMapper->GetSourceSkeleton()->GetBoneCount());

	const anm::Animation* SourceAnimation = InSourceBinding->GetAnimation();

	NameStorage = SourceAnimation->GetName();
	NameStorage.Append("_simple_map");

	Name = NameStorage;
	Type = anm::AnimationType_Retarget;
	SpaceMode = SourceAnimation->GetSpaceMode();
	PlayMode = SourceAnimation->GetPlayMode();
	BlendMode = SourceAnimation->GetBlendMode();
	FPS = SourceAnimation->GetFPS();
	InvFPS = SourceAnimation->GetInvFPS();
	FrameCount = SourceAnimation->GetFrameCount();
	Notifies = SourceAnimation->GetNotifies();
	Locomotion = nullptr;
}

anm::RetargetAnimation::~RetargetAnimation()
{
	mm::Release(Mapper);
	mm::Release(SourceBinding);
	mm::Free(MemHandle, WorkBuffer);
}

void anm::RetargetAnimation::SampleTracks(float InTime, const anm::Binding* InBinding, anm::Transform* OutTransforms) const
{
	SourceBinding->GetAnimation()->SampleTracks(InTime, InBinding, OutTransforms);
}

bool anm::RetargetAnimation::GetExtractMotion(float InTime, anm::Transform& OutTransform) const
{
	return SourceBinding->GetAnimation()->GetExtractMotion(InTime, OutTransform);
}

bool anm::RetargetAnimation::GetDeltaExtractMotion(float InTime, float InDuration, bool bInLoop, anm::Transform& OutTransform) const
{
	return SourceBinding->GetAnimation()->GetDeltaExtractMotion(InTime, InDuration, bInLoop, OutTransform);
}

anm::Binding* anm::RetargetAnimation::CreateBinding()
{
	const anm::Skeleton* SourceSkeleton = Mapper->GetSourceSkeleton();
	const anm::Skeleton* TargetSkeleton = Mapper->GetTargetSkeleton();
	uint32 TargetBoneCount = TargetSkeleton->GetBoneCount();
	uint32 TargetExtraTrackSlotCount = TargetSkeleton->GetExtraTrackSlotCount();

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<uint16>(TargetBoneCount);
	Builder.Reserve<anm::ExtraTrackSlotBinding>(TargetExtraTrackSlotCount);

	for (uint32 i = 0; i < TargetExtraTrackSlotCount; ++i)
	{
		Builder.Reserve<uint16>(TargetSkeleton->GetExtraTrackSlot(i)->GetTrackCount());
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(MemHandle));

	anm::Binding* TargetBinding = mm::New<anm::Binding>(MM_TAG_ALLOC(MemHandle), MemHandle);

	TargetBinding->AddRef();
	TargetBinding->SetAnimation(this);

	uint16* TargetBoneIndexTable = Builder.AddMany<uint16>(TargetBoneCount);

	for (uint32 i = 0; i < TargetBoneCount; ++i)
	{
		uint16 SourceBoneIndex = Mapper->GetBoneIndexTable()[i];

		if (SourceBoneIndex != NO_INDEX)
		{
			TargetBoneIndexTable[i] = SourceBinding->GetBoneIndexTable()[SourceBoneIndex];
		}
		else
		{
			TargetBoneIndexTable[i] = NO_INDEX;
		}
	}

	TargetBinding->SetBoneIndexTable(TargetBoneIndexTable, TargetBoneCount);

	anm::ExtraTrackSlotBinding* TargetExtraTrackSlotBindings = Builder.AddMany<anm::ExtraTrackSlotBinding>(TargetExtraTrackSlotCount);

	for (uint32 i = 0; i < TargetExtraTrackSlotCount; ++i)
	{
		const anm::ExtraTrackSlot* TargetExtraTrackSlot = TargetSkeleton->GetExtraTrackSlot(i);
		uint32 TargetExtraTrackCount = TargetExtraTrackSlot->GetTrackCount();
		uint16 SourceExtraTrackSlotIndex = SourceSkeleton->GetExtraTrackSlotIndex(TargetExtraTrackSlot->GetName());
		uint16* TargetExtraTrackSlotIndexTable = Builder.AddMany<uint16>(TargetExtraTrackCount);

		if (SourceExtraTrackSlotIndex != NO_INDEX and SourceExtraTrackSlotIndex < SourceBinding->GetExtraTrackSlotCount())
		{
			const anm::ExtraTrackSlotBinding* SourceExtraTrackSlotBinding = SourceBinding->GetExtraTrackSlotBinding(SourceExtraTrackSlotIndex);

			TargetExtraTrackSlotBindings[i].Animation = SourceExtraTrackSlotBinding->Animation;

			for (uint32 j = 0; j < TargetExtraTrackCount; ++j)
			{
				uint16 SourceTrackIndex = Mapper->GetExtraTrackIndexTable()[i][j];

				if (SourceTrackIndex != NO_INDEX)
				{
					TargetExtraTrackSlotIndexTable[j] = SourceExtraTrackSlotBinding->TrackIndexTable[SourceTrackIndex];
				}
				else
				{
					TargetExtraTrackSlotIndexTable[j] = NO_INDEX;
				}
			}
		}
		else
		{
			TargetExtraTrackSlotBindings[i].Animation = nullptr;

			for (uint32 j = 0; j < TargetExtraTrackCount; ++j)
			{
				TargetExtraTrackSlotIndexTable[j] = NO_INDEX;
			}
		}

		TargetExtraTrackSlotBindings[i].TrackIndexTable = mm::BinaryArray(TargetExtraTrackSlotIndexTable, TargetExtraTrackCount);
	}

	TargetBinding->SetExtraTrackSlotBindings(TargetExtraTrackSlotBindings, TargetExtraTrackSlotCount);

	return TargetBinding;
}

const anm::Binding* anm::RetargetAnimation::GetSourceBinding() const
{
	return SourceBinding;
}
