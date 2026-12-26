#pragma once

#include "anm.h"

#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class Blender : public mm::BinaryRefObj
{
public:
	explicit Blender(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle);
	virtual ~Blender() override;
	void Update(float InDeltaTime);
	bool AddControl(anm::Control* InControl);
	bool RemoveControl(anm::Control* InControl);
	void SampleTracks(uint32 InCount, anm::Transform* OutTransforms);
	void SampleTracksMS(uint32 InCount, anm::Transform* OutTransforms);
	void SampleExtraTracks(uint16 InSlotIndex, uint32 InCount, float* OutValues);
	const anm::Skeleton* GetSkeleton() const;

private:
	const anm::Skeleton* Skeleton = nullptr;
	mm::Vector<anm::Control*> Controls;
	mm::Vector<float> BlendWeights;
	mm::Vector<anm::Transform> BlendTransforms;
	mm::Vector<float> BlendExtraValues;
	mm::Vector<bool> BlendAddBones;
};

MM_NAMESPACE_END()
