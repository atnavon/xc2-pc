#include "ExtraTrackBuffer.h"

#include "ExtraTrackSlot.h"
#include "Skeleton.h"

anm::ExtraTrackBuffer::ExtraTrackBuffer(const anm::Skeleton* InSkeleton, const anm::ExtraTrackSlot* InSlot, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Skeleton = InSkeleton;
	Skeleton->AddRef();

	Slot = InSlot;

	const mm::BinaryArray<float>& SlotTrackValues = InSlot->GetTrackValues();

	TrackValues.Initialize(InMemHandle);
	TrackValues.Resize(SlotTrackValues.GetSize());

	mm::Mem::CopyN(TrackValues.GetData(), SlotTrackValues.GetData(), SlotTrackValues.GetSize());
}

anm::ExtraTrackBuffer::~ExtraTrackBuffer()
{
	mm::Release(Skeleton);
}

mm::Vector<float>& anm::ExtraTrackBuffer::AccessTrackValues()
{
	return TrackValues;
}

const anm::Skeleton* anm::ExtraTrackBuffer::GetSkeleton() const
{
	return Skeleton;
}

const anm::ExtraTrackSlot* anm::ExtraTrackBuffer::GetSlot() const
{
	return Slot;
}

const mm::Vector<float>& anm::ExtraTrackBuffer::GetTrackValues() const
{
	return TrackValues;
}
