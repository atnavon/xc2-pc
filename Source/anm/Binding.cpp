#include "Binding.h"

#include "Animation.h"
#include "ExtraTrackAnimation.h"

#include "mm/BinaryImporter.h"

anm::Binding* anm::Binding::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<anm::Binding>(InBinData, 'MINA', 4);
}

anm::Binding::Binding(mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Animation = nullptr;
	BoneIndexTable.Clear();
	ExtraTrackSlotBindings.Clear();
}

anm::Binding::Binding(mm::BinarySerialize)
{
	switch (Animation->GetType())
	{
		case anm::AnimationType_Raw:
		{
			new (Animation) anm::RawAnimation(mm::BinarySerialize());

			break;
		}
		case anm::AnimationType_Cubic:
		{
			new (Animation) anm::CubicAnimation(mm::BinarySerialize());

			break;
		}
		case anm::AnimationType_Empty:
		{
			new (Animation) anm::EmptyAnimation(mm::BinarySerialize());

			break;
		}
		default:
		{
			MM_UNREACHABLE();
		}
	}

	for (uint32 i = 0; i < ExtraTrackSlotBindings.GetSize(); ++i)
	{
		anm::ExtraTrackSlotBinding& ExtraTrackSlotBinding = ExtraTrackSlotBindings[i];

		if (not ExtraTrackSlotBinding.Animation)
		{
			continue;
		}

		switch (ExtraTrackSlotBinding.Animation->GetType())
		{
			case anm::AnimationType_Raw:
			{
				new (ExtraTrackSlotBinding.Animation) anm::RawExtraTrackAnimation(mm::BinarySerialize());

				break;
			}
			case anm::AnimationType_Cubic:
			{
				new (ExtraTrackSlotBinding.Animation) anm::CubicExtraTrackAnimation(mm::BinarySerialize());

				break;
			}
			default:
			{
				MM_UNREACHABLE();
			}
		}
	}
}

anm::Binding::~Binding()
{
	mm::Release(Animation);
}

void anm::Binding::SetAnimation(anm::Animation* InAnimation)
{
	MM_ASSERT(InAnimation);
	MM_ASSERT(not Animation);

	Animation = InAnimation;
	Animation->AddRef();
}

void anm::Binding::SetBoneIndexTable(const uint16* InIndexTable, uint32 InCount)
{
	MM_ASSERT(BoneIndexTable.IsEmpty());

	BoneIndexTable = mm::BinaryArray(const_cast<uint16*>(InIndexTable), InCount);
}

void anm::Binding::SetExtraTrackSlotBindings(const anm::ExtraTrackSlotBinding* InBindings, uint32 InCount)
{
	MM_ASSERT(ExtraTrackSlotBindings.IsEmpty());

	ExtraTrackSlotBindings = mm::BinaryArray(const_cast<anm::ExtraTrackSlotBinding*>(InBindings), InCount);
}

uint32 anm::Binding::GetBoneCount() const
{
	return BoneIndexTable.GetSize();
}

uint32 anm::Binding::GetExtraTrackSlotCount() const
{
	return ExtraTrackSlotBindings.GetSize();
}

const anm::ExtraTrackSlotBinding* anm::Binding::GetExtraTrackSlotBinding(uint32 InIndex) const
{
	return &ExtraTrackSlotBindings[InIndex];
}

const anm::Animation* anm::Binding::GetAnimation() const
{
	return Animation;
}

const mm::BinaryArray<uint16>& anm::Binding::GetBoneIndexTable() const
{
	return BoneIndexTable;
}

const mm::BinaryArray<anm::ExtraTrackSlotBinding>& anm::Binding::GetExtraTrackSlotBindings() const
{
	return ExtraTrackSlotBindings;
}
