#pragma once

#include "anm.h"

#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class Control : public mm::BinaryRefObj
{
public:
	explicit Control(const anm::Binding* InBinding, mm::MemHandle InMemHandle);
	virtual ~Control() override;
	void Update(float InDeltaTime);
	void SetTime(float InTime);
	void SetSpeed(float InSpeed);
	void SetWeight(float InWeight);
	void SampleTracks(uint32 InCount, anm::Transform* OutTransforms) const;
	bool SampleExtraTracks(uint16 InSlotIndex, uint32 InCount, float* OutValues) const;
	float CalcLocalTime(float InTime) const;
	const anm::Binding* GetBinding() const;
	float GetTime() const;
	float GetSpeed() const;
	float GetWeight() const;
	const float* GetBoneWeights() const;

private:
	const anm::Binding* Binding = nullptr;
	float Time = 0.0f;
	float Duration = 0.0f;
	float Speed = 1.0f;
	float Weight = 1.0f;
	mm::Vector<float> BoneWeights;
};

MM_NAMESPACE_END()
