#pragma once

#include "anm.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(anm)

class AsmBlender : public mm::NoCopy
{
public:
	AsmBlender();
	~AsmBlender();
	void Setup(const anm::AsmData* InAsmData, mm::MemHandle InMemHandle);
	void Cleanup();
	bool AddClip(anm::AsmClip* InClip);
	void RemoveClip(anm::AsmClip* InClip);
	void SampleTracks(uint32 InCount, anm::Transform* OutTransforms);
	void SampleTracksMS(uint32 InCount, anm::Transform* OutTransforms);
	void SampleExtraTracks(uint16 InSlotIndex, uint32 InCount, float* OutValues);
	void GetDeltaExtractMotion(float InDeltaTime, anm::Transform& OutTransform);

private:
	anm::Blender* Blender = nullptr;
	mm::IntrusiveList<anm::AsmClip> Clips;
	bool bSampleExtraTracksOnly = false;
};

MM_NAMESPACE_END()
