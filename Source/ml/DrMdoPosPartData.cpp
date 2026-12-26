#include "DrMdoPosPartData.h"

#include "DrMdoPosBinary.h"
#include "DrMdoPosInstance.h"
#include "DrMdoPosInstanceAnim.h"
#include "DrMdoPosPart.h"
#include "DrMdoPosPartAnim.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoPosPartData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoPosPartData* InBinData)
{
	InBuilder.Reserve<ml::DrMdoPosPart*>(InBinData->PartCount);
	InBuilder.Reserve<ml::DrMdoPosPartAnim>(InBinData->AnimatedPartCount);
	InBuilder.Reserve<ml::DrMdoPosPart>(InBinData->StaticPartCount + InBinData->MapPartCount);

	if (InBinData->InstanceAnimCount)
	{
		InBuilder.Reserve<ml::DrMdoPosInstance>(InBinData->InstanceAnimCount);
		InBuilder.Reserve<ml::DrMdoPosInstanceAnim>(InBinData->InstanceAnimCount);
	}
}

void ml::DrMdoPosPartData::Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoPosPartData* InBinData)
{
	BinData = InBinData;

	MM_ASSERT(InBinData->Flags & ml::bin::DrMdoPosPartDataFlag_WithSwitchData);

	uint32 PartIndex = 0;

	Parts = InBuilder.AddMany<ml::DrMdoPosPart*>(InBinData->PartCount);
	AnimatedParts = InBuilder.AddManyUninitializedFunc<ml::DrMdoPosPartAnim>(InBinData->AnimatedPartCount, [this, InBinData, &PartIndex](void* InBuffer, uint16 InIndex)
	{
		const ml::bin::DrMdoPosPart* BinPart = mm::Mem::Offset<ml::bin::DrMdoPosPart>(InBinData, InBinData->PartsOffset, PartIndex);

		Parts[PartIndex] = new (InBuffer) ml::DrMdoPosPartAnim(InBinData, BinPart);
		PartIndex++;
	});
	StaticParts = InBuilder.AddManyUninitializedFunc<ml::DrMdoPosPart>(InBinData->StaticPartCount + InBinData->MapPartCount, [this, InBinData, &PartIndex](void* InBuffer, uint16 InIndex)
	{
		const ml::bin::DrMdoPosPart* BinPart = mm::Mem::Offset<ml::bin::DrMdoPosPart>(InBinData, InBinData->PartsOffset, PartIndex);

		Parts[PartIndex] = new (InBuffer) ml::DrMdoPosPart(InBinData, BinPart);
		PartIndex++;
	});

	if (InBinData->InstanceAnimCount)
	{
		AnimatedInstances = InBuilder.AddMany<ml::DrMdoPosInstance>(InBinData->InstanceAnimCount);
		InstanceAnims = InBuilder.AddManyUninitializedFunc<ml::DrMdoPosInstanceAnim>(InBinData->InstanceAnimCount, [InBinData](void* InBuffer, uint16 InIndex)
		{
			const ml::bin::DrMdoPosInstance* BinInstance = mm::Mem::Offset<ml::bin::DrMdoPosInstance>(InBinData, InBinData->AnimatedInstancesOffset, InIndex);
			const ml::bin::DrMdoPosInstanceAnim* BinAnimation = mm::Mem::Offset<ml::bin::DrMdoPosInstanceAnim>(InBinData, InBinData->InstanceAnimsOffset, InIndex);

			new (InBuffer) ml::DrMdoPosInstanceAnim(InBinData, BinAnimation, BinInstance);
		});

		for (uint32 i = 0; i < InBinData->InstanceAnimCount; ++i)
		{
			AnimatedInstances[i].SetBinInstance(InstanceAnims[i].GetAnimatedInstance());
			AnimatedInstances[i].SetPartIndex(i);
			AnimatedInstances[i].SetIsAnimated(true);
		}
	}

	const ml::bin::DrMdoPosSwitchGroup* BinSwitchGroups = nullptr;
	const ml::bin::DrMdoPosSwitch* BinSwitches = nullptr;

	if (InBinData->SwitchDataOffset)
	{
		const ml::bin::DrMdoPosSwitchData* BinSwitchData = mm::Mem::Offset<ml::bin::DrMdoPosSwitchData>(InBinData, InBinData->SwitchDataOffset);

		BinSwitchGroups = mm::Mem::Offset<ml::bin::DrMdoPosSwitchGroup>(InBinData, BinSwitchData->GroupsOffset);
		BinSwitches = mm::Mem::Offset<ml::bin::DrMdoPosSwitch>(InBinData, BinSwitchData->SwitchesOffset);
	}

	for (uint32 i = 0; i < InBinData->AnimatedPartCount; ++i)
	{
		ml::DrMdoPosPartAnim& Part = AnimatedParts[i];
		const ml::bin::DrMdoPosPart* BinPart = Part.GetBinPart();

		if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_NodeAnim)
		{
			const ml::bin::DrMdoPosPartNodeAnim* BinNodeAnims = mm::Mem::Offset<ml::bin::DrMdoPosPartNodeAnim>(InBinData, InBinData->NodeAnimsOffset, BinPart->NodeAnimIndex);

			Part.SetupNodeAnim(BinNodeAnims);
		}

		if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
		{
			Part.SetupInstanceAnim(&InstanceAnims[BinPart->InstanceAnimIndex], &AnimatedInstances[BinPart->InstanceAnimIndex]);
		}

		if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_Matrix)
		{
			const DirectX::XMFLOAT4X4* BinMatrix = mm::Mem::Offset<DirectX::XMFLOAT4X4>(InBinData, InBinData->MatricesOffset, BinPart->MatrixIndex);

			Part.SetupMatrix(BinMatrix);
		}

		if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_Switch)
		{
			const ml::bin::DrMdoPosSwitchGroup* BinSwitchGroup = &BinSwitchGroups[BinPart->SwitchGroupIndex];

			Part.SetupSwitch(&BinSwitches[BinSwitchGroup->FirstSwitchIndex], BinSwitchGroup->SwitchCount);
		}
	}

	for (uint32 i = 0; i < InBinData->StaticPartCount + InBinData->MapPartCount; ++i)
	{
		ml::DrMdoPosPart& Part = StaticParts[i];
		const ml::bin::DrMdoPosPart* BinPart = Part.GetBinPart();
		const DirectX::XMFLOAT4X4* BinMatrix = mm::Mem::Offset<DirectX::XMFLOAT4X4>(InBinData, InBinData->MatricesOffset, BinPart->MatrixIndex);

		Part.SetupMatrix(BinMatrix);
	}
}

void ml::DrMdoPosPartData::Update()
{
	if (not BinData)
	{
		return;
	}

	for (uint32 i = 0; i < BinData->AnimatedPartCount; ++i)
	{
		AnimatedParts[i].Update();
	}
}

bool ml::DrMdoPosPartData::IsValid() const
{
	return BinData != nullptr;
}

uint32 ml::DrMdoPosPartData::GetPartCount() const
{
	return BinData->PartCount;
}

uint32 ml::DrMdoPosPartData::GetAnimatedPartCount() const
{
	return BinData->AnimatedPartCount;
}

uint32 ml::DrMdoPosPartData::GetAnimatedInstanceCount() const
{
	return BinData->InstanceAnimCount;
}

uint32 ml::DrMdoPosPartData::GetFirstDynamicPartIndex() const
{
	return BinData->InstanceAnimCount;
}

uint32 ml::DrMdoPosPartData::GetFirstStaticPartIndex() const
{
	return BinData->AnimatedPartCount;
}

ml::DrMdoPosPart& ml::DrMdoPosPartData::GetPart(uint32 InPartIndex)
{
	MM_ASSERT(BinData);
	MM_ASSERT(InPartIndex < BinData->PartCount);

	return *Parts[InPartIndex];
}

const ml::DrMdoPosPart& ml::DrMdoPosPartData::GetPart(uint32 InPartIndex) const
{
	MM_ASSERT(BinData);
	MM_ASSERT(InPartIndex < BinData->PartCount);

	return *Parts[InPartIndex];
}

ml::DrMdoPosPartAnim& ml::DrMdoPosPartData::GetAnimatedPart(uint32 InPartIndex)
{
	MM_ASSERT(BinData);
	MM_ASSERT(InPartIndex < BinData->AnimatedPartCount);

	return AnimatedParts[InPartIndex];
}

const ml::DrMdoPosPartAnim& ml::DrMdoPosPartData::GetAnimatedPart(uint32 InPartIndex) const
{
	MM_ASSERT(BinData);
	MM_ASSERT(InPartIndex < BinData->AnimatedPartCount);

	return AnimatedParts[InPartIndex];
}
