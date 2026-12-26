#include "Factory.h"

#include "AsmControl.h"
#include "AsmData.h"
#include "Binding.h"
#include "Blender.h"
#include "Control.h"
#include "ExtraTrackBuffer.h"
#include "ExtraTrackSlot.h"
#include "MirrorAnimation.h"
#include "MirrorMapper.h"
#include "Pose.h"
#include "ReferencePoseAnimation.h"
#include "RetargetAnimation.h"
#include "RetargetMapper.h"
#include "Skeleton.h"

anm::AsmData* anm::Factory::CreateAsmData(const anm::ResAsmStateArray* InResStateArray, anm::IResResolver* InResResolver, mm::MemHandle InMemHandle)
{
	anm::AsmData* AsmData = mm::New<anm::AsmData>(MM_TAG_ALLOC(InMemHandle), InResStateArray, InResResolver, InMemHandle);

	AsmData->AddRef();

	return AsmData;
}

anm::AsmControl* anm::Factory::CreateAsmControl(const anm::AsmData* InAsmData, mm::MemHandle InMemHandle)
{
	anm::AsmControl* AsmControl = mm::New<anm::AsmControl>(MM_TAG_ALLOC(InMemHandle), InAsmData, InMemHandle);

	AsmControl->AddRef();

	return AsmControl;
}

anm::Pose* anm::Factory::CreatePose(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle)
{
	if (not InSkeleton)
	{
		return nullptr;
	}

	anm::Pose* Pose = mm::New<anm::Pose>(MM_TAG_ALLOC(InMemHandle), InSkeleton, InMemHandle);

	Pose->AddRef();

	return Pose;
}

anm::ExtraTrackBuffer* anm::Factory::CreateExtraTrackBuffer(const anm::Skeleton* InSkeleton, const char* InSlotName, mm::MemHandle InMemHandle)
{
	if (not InSkeleton)
	{
		return nullptr;
	}

	uint16 SlotIndex = InSkeleton->GetExtraTrackSlotIndex(InSlotName);

	if (SlotIndex == NO_INDEX)
	{
		return nullptr;
	}

	const anm::ExtraTrackSlot* Slot = InSkeleton->GetExtraTrackSlot(SlotIndex);

	if (Slot->GetTrackValues().IsEmpty())
	{
		return nullptr;
	}

	anm::ExtraTrackBuffer* ExtraTrackBuffer = mm::New<anm::ExtraTrackBuffer>(MM_TAG_ALLOC(InMemHandle), InSkeleton, Slot, InMemHandle);

	ExtraTrackBuffer->AddRef();

	return ExtraTrackBuffer;
}

anm::Blender* anm::Factory::CreateBlender(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle)
{
	if (not InSkeleton)
	{
		return nullptr;
	}

	anm::Blender* Blender = mm::New<anm::Blender>(MM_TAG_ALLOC(InMemHandle), InSkeleton, InMemHandle);

	Blender->AddRef();

	return Blender;
}

anm::Control* anm::Factory::CreateControl(const anm::Binding* InBinding, mm::MemHandle InMemHandle)
{
	if (not InBinding)
	{
		return nullptr;
	}

	if (not InBinding->GetAnimation())
	{
		return nullptr;
	}

	anm::Control* Control = mm::New<anm::Control>(MM_TAG_ALLOC(InMemHandle), InBinding, InMemHandle);

	Control->AddRef();

	return Control;
}

anm::RetargetMapper* anm::Factory::CreateRetargetMapper(const anm::Skeleton* InSourceSkeleton, const anm::Skeleton* InTargetSkeleton, mm::MemHandle InMemHandle)
{
	if (not InSourceSkeleton)
	{
		return nullptr;
	}

	if (not InTargetSkeleton)
	{
		return nullptr;
	}

	anm::RetargetMapper* Mapper = mm::New<anm::RetargetMapper>(MM_TAG_ALLOC(InMemHandle), InSourceSkeleton, InTargetSkeleton, InMemHandle);

	Mapper->AddRef();

	return Mapper;
}

anm::MirrorMapper* anm::Factory::CreateMirrorMapper(const anm::Skeleton* InSkeleton, const uint16* InBoneIndexTable, mm::MemHandle InMemHandle)
{
	if (not InSkeleton)
	{
		return nullptr;
	}

	anm::MirrorMapper* Mapper = mm::New<anm::MirrorMapper>(MM_TAG_ALLOC(InMemHandle), InSkeleton, InBoneIndexTable, mm::Quat(1.0f, 0.0f, 0.0f, 0.0f), InMemHandle);

	Mapper->AddRef();

	return Mapper;
}

anm::Binding* anm::Factory::CreateRetargetAnimation(const anm::Binding* InSourceBinding, const anm::RetargetMapper* InMapper, mm::MemHandle InMemHandle)
{
	if (not InSourceBinding)
	{
		return nullptr;
	}

	if (InSourceBinding->GetBoneCount() != InMapper->GetSourceSkeleton()->GetBoneCount())
	{
		return nullptr;
	}

	anm::RetargetAnimation* Animation = mm::New<anm::RetargetAnimation>(MM_TAG_ALLOC(InMemHandle), InSourceBinding, InMapper, InMemHandle);

	return Animation->CreateBinding();
}

anm::Binding* anm::Factory::CreateMirrorAnimation(const anm::Binding* InSourceBinding, const anm::MirrorMapper* InMapper, mm::MemHandle InMemHandle)
{
	if (not InSourceBinding)
	{
		return nullptr;
	}

	if (not InMapper)
	{
		return nullptr;
	}

	if (InSourceBinding->GetBoneCount() != InMapper->GetSkeleton()->GetBoneCount())
	{
		return nullptr;
	}

	if (InSourceBinding->GetAnimation()->GetSpaceMode() == anm::AnimationSpaceMode_Model)
	{
		return nullptr;
	}

	anm::MirrorAnimation* Animation = mm::New<anm::MirrorAnimation>(MM_TAG_ALLOC(InMemHandle), InSourceBinding, InMapper, InMemHandle);

	return Animation->CreateBinding();
}

anm::Binding* anm::Factory::CreateReferencePoseAnimation(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle)
{
	if (not InSkeleton)
	{
		return nullptr;
	}

	anm::ReferencePoseAnimation* Animation = mm::New<anm::ReferencePoseAnimation>(MM_TAG_ALLOC(InMemHandle), InSkeleton, InMemHandle);

	return Animation->CreateBinding();
}
