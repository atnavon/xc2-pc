#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class Factory : public mm::NoInstance
{
public:
	static anm::AsmData* CreateAsmData(const anm::ResAsmStateArray* InResStateArray, anm::IResResolver* InResResolver, mm::MemHandle InMemHandle);
	static anm::AsmControl* CreateAsmControl(const anm::AsmData* InAsmData, mm::MemHandle InMemHandle);
	static anm::Pose* CreatePose(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle);
	static anm::ExtraTrackBuffer* CreateExtraTrackBuffer(const anm::Skeleton* InSkeleton, const char* InSlotName, mm::MemHandle InMemHandle);
	static anm::Blender* CreateBlender(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle);
	static anm::Control* CreateControl(const anm::Binding* InBinding, mm::MemHandle InMemHandle);
	static anm::RetargetMapper* CreateRetargetMapper(const anm::Skeleton* InSourceSkeleton, const anm::Skeleton* InTargetSkeleton, mm::MemHandle InMemHandle);
	static anm::MirrorMapper* CreateMirrorMapper(const anm::Skeleton* InSkeleton, const uint16* InBoneIndexTable, mm::MemHandle InMemHandle);
	static anm::Binding* CreateRetargetAnimation(const anm::Binding* InSourceBinding, const anm::RetargetMapper* InMapper, mm::MemHandle InMemHandle);
	static anm::Binding* CreateMirrorAnimation(const anm::Binding* InSourceBinding, const anm::MirrorMapper* InMapper, mm::MemHandle InMemHandle);
	static anm::Binding* CreateReferencePoseAnimation(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle);
};

MM_NAMESPACE_END()
