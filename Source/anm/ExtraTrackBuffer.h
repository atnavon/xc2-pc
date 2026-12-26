#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(anm)

class ExtraTrackBuffer : public mm::BinaryRefObj
{
public:
	explicit ExtraTrackBuffer(const anm::Skeleton* InSkeleton, const anm::ExtraTrackSlot* InSlot, mm::MemHandle InMemHandle);
	virtual ~ExtraTrackBuffer() override;
	mm::Vector<float>& AccessTrackValues();
	const anm::Skeleton* GetSkeleton() const;
	const anm::ExtraTrackSlot* GetSlot() const;
	const mm::Vector<float>& GetTrackValues() const;

private:
	const anm::Skeleton* Skeleton = nullptr;
	const anm::ExtraTrackSlot* Slot = nullptr;
	mm::Vector<float> TrackValues;
};

MM_NAMESPACE_END()
