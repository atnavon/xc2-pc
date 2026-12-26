#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"

MM_NAMESPACE(anm)

struct ExtraTrackSlotBinding
{
	anm::ExtraTrackAnimation* Animation;
	mm::BinaryArray<uint16> TrackIndexTable;
};

class Binding : public mm::BinaryRefObj
{
public:
	static anm::Binding* Import(const void* InBinData);

	explicit Binding(mm::MemHandle InMemHandle);
	explicit Binding(mm::BinarySerialize);
	virtual ~Binding() override;
	void SetAnimation(anm::Animation* InAnimation);
	void SetBoneIndexTable(const uint16* InIndexTable, uint32 InCount);
	void SetExtraTrackSlotBindings(const anm::ExtraTrackSlotBinding* InBindings, uint32 InCount);
	uint32 GetBoneCount() const;
	uint32 GetExtraTrackSlotCount() const;
	const anm::ExtraTrackSlotBinding* GetExtraTrackSlotBinding(uint32 InIndex) const;
	const anm::Animation* GetAnimation() const;
	const mm::BinaryArray<uint16>& GetBoneIndexTable() const;
	const mm::BinaryArray<anm::ExtraTrackSlotBinding>& GetExtraTrackSlotBindings() const;

private:
	anm::Animation* Animation;
	mm::BinaryArray<uint16> BoneIndexTable;
	mm::BinaryArray<anm::ExtraTrackSlotBinding> ExtraTrackSlotBindings;
};

MM_NAMESPACE_END()
