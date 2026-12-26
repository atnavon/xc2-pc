#include "Control.h"

#include "Animation.h"
#include "Binding.h"
#include "ExtraTrackAnimation.h"
#include "Util.h"

anm::Control::Control(const anm::Binding* InBinding, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Binding = InBinding;
	Binding->AddRef();

	BoneWeights.Initialize(InMemHandle);
	BoneWeights.Resize(InBinding->GetBoneCount());

	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		if (InBinding->GetBoneIndexTable()[i] != NO_INDEX)
		{
			BoneWeights[i] = 1.0f;
		}
		else
		{
			BoneWeights[i] = 0.0f;
		}
	}

	Duration = anm::Util::GetDuration(InBinding);
}

anm::Control::~Control()
{
	mm::Release(Binding);
}

void anm::Control::Update(float InDeltaTime)
{
	Time += Speed * InDeltaTime;
	Time = CalcLocalTime(Time);
}

void anm::Control::SetTime(float InTime)
{
	Time = CalcLocalTime(InTime);
}

void anm::Control::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

void anm::Control::SetWeight(float InWeight)
{
	Weight = InWeight;
}

void anm::Control::SampleTracks(uint32 InCount, anm::Transform* OutTransforms) const
{
	MM_ASSERT(Binding);
	MM_ASSERT(InCount == Binding->GetBoneCount());

	Binding->GetAnimation()->SampleTracks(Time, Binding, OutTransforms);
}

bool anm::Control::SampleExtraTracks(uint16 InSlotIndex, uint32 InCount, float* OutValues) const
{
	MM_ASSERT(Binding);

	if (Binding->GetExtraTrackSlotCount() == 0)
	{
		return false;
	}

	const anm::ExtraTrackSlotBinding* ExtraTrackSlotBinding = Binding->GetExtraTrackSlotBinding(InSlotIndex);

	if (InCount != ExtraTrackSlotBinding->TrackIndexTable.GetSize())
	{
		return false;
	}

	if (not ExtraTrackSlotBinding->Animation)
	{
		return false;
	}

	ExtraTrackSlotBinding->Animation->SampleTracks(Time, Binding, ExtraTrackSlotBinding, InCount, OutValues);

	return true;
}

float anm::Control::CalcLocalTime(float InTime) const
{
	if (Binding->GetAnimation()->GetPlayMode() == anm::AnimationPlayMode_Loop)
	{
		InTime = mm::Math::Fmod(InTime, Duration);

		if (InTime < 0.0f)
		{
			InTime += Duration;
		}

		return InTime;
	}
	else
	{
		return mm::Math::Clamp(InTime, 0.0f, Duration);
	}
}

const anm::Binding* anm::Control::GetBinding() const
{
	return Binding;
}

float anm::Control::GetTime() const
{
	return Time;
}

float anm::Control::GetSpeed() const
{
	return Speed;
}

float anm::Control::GetWeight() const
{
	return Weight;
}

const float* anm::Control::GetBoneWeights() const
{
	return BoneWeights.GetData();
}
