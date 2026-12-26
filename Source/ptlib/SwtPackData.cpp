#include "SwtPackData.h"

#include "SwtBinary.h"

ptlib::SwtPackData::SwtPackData(const void* InBinData)
{
	BinData = mm::Cast<ptlib::bin::SwtData>(InBinData);
	BinStateInfos = mm::Mem::Offset<ptlib::bin::SwtStateInfo>(BinData, sizeof(ptlib::bin::SwtData));
	BinStateDataOffsets = mm::Mem::Offset<uint32>(InBinData, sizeof(ptlib::bin::SwtData) + BinData->StateCount * sizeof(ptlib::bin::SwtStateInfo));
}

ptlib::SwtPackData::~SwtPackData()
{
}

bool ptlib::SwtPackData::FindState(uint32& OutStateIndex, const char* InName) const
{
	for (uint32 i = 0; i < BinData->StateCount; ++i)
	{
		if (mm::String::Contains(BinStateInfos[i].Name, InName + 2))
		{
			OutStateIndex = i;

			return true;
		}
	}

	return false;
}

bool ptlib::SwtPackData::FindKeyFrame(uint32& InOutStateIndex, int32& InOutFrameIndex, uint32 InLocusIndex) const
{
	if (InOutStateIndex >= BinData->StateCount)
	{
		return false;
	}

	const ptlib::bin::SwtStateData* BinStateData = mm::Mem::Offset<ptlib::bin::SwtStateData>(BinData, BinStateDataOffsets[InOutStateIndex]);
	int32 FrameCount = GetFrameCount(InOutStateIndex, InLocusIndex);

	if (InOutFrameIndex < 0)
	{
		if (BinStateData->IndexInGroup == 0)
		{
			return false;
		}

		InOutFrameIndex = GetFrameCount(InOutStateIndex - 1, InLocusIndex) + InOutFrameIndex - 1;
		InOutStateIndex--;
	}
	else if (InOutFrameIndex >= FrameCount)
	{
		if (BinStateData->IndexInGroup + 1 >= BinStateData->GroupSize)
		{
			return false;
		}

		InOutFrameIndex = InOutFrameIndex - FrameCount;
		InOutStateIndex++;
	}

	return true;
}

bool ptlib::SwtPackData::GetKeyFrameData(mm::Vec3& OutPos0, mm::Vec3& OutPos1, uint32 InStateIndex, int32 InFrameIndex, uint32 InLocusIndex) const
{
	if (const ptlib::bin::SwtLocusData* BinLocusData0 = FindLocusData(InStateIndex, 2 * InLocusIndex))
	{
		const ptlib::bin::SwtKeyFrame* BinKeyFrame0 = mm::Mem::Offset<ptlib::bin::SwtKeyFrame>(BinLocusData0, sizeof(ptlib::bin::SwtLocusData), InFrameIndex);

		OutPos0 = mm::Vec3(BinKeyFrame0->Position[0], BinKeyFrame0->Position[1], BinKeyFrame0->Position[2]) / 1000.0f;
	}
	else
	{
		return false;
	}

	if (const ptlib::bin::SwtLocusData* BinLocusData1 = FindLocusData(InStateIndex, 2 * InLocusIndex + 1))
	{
		const ptlib::bin::SwtKeyFrame* BinKeyFrame1 = mm::Mem::Offset<ptlib::bin::SwtKeyFrame>(BinLocusData1, sizeof(ptlib::bin::SwtLocusData), InFrameIndex);

		OutPos1 = mm::Vec3(BinKeyFrame1->Position[0], BinKeyFrame1->Position[1], BinKeyFrame1->Position[2]) / 1000.0f;
	}
	else
	{
		return false;
	}

	return true;
}

uint32 ptlib::SwtPackData::GetFrameCount(uint32 InStateIndex, uint32 InLocusIndex) const
{
	if (const ptlib::bin::SwtLocusData* LocusData = FindLocusData(InStateIndex, 2 * InLocusIndex))
	{
		return LocusData->FrameCount;
	}

	return 0;
}

const ptlib::bin::SwtLocusData* ptlib::SwtPackData::FindLocusData(uint32 InStateIndex, uint32 InLocusIndex) const
{
	static constexpr const char* LocusTable[] =
	{
		"locusPoint_armR_00",
		"locusPoint_armR_01",
		"locusPoint_armL_00",
		"locusPoint_armL_01",
		"locusPoint_footR_01",
		"locusPoint_footR_00",
		"locusPoint_footL_01",
		"locusPoint_footL_00",
	};

	const ptlib::bin::SwtStateData* BinStateData = mm::Mem::Offset<ptlib::bin::SwtStateData>(BinData, BinStateDataOffsets[InStateIndex]);
	const ptlib::bin::SwtLocusData* BinLocusData = mm::Mem::Offset<ptlib::bin::SwtLocusData>(BinStateData, sizeof(ptlib::bin::SwtStateData));

	for (uint32 j = 0; j < BinStateData->LocusCount; ++j)
	{
		if (mm::String::Contains(BinLocusData->Name, LocusTable[InLocusIndex]))
		{
			return BinLocusData;
		}

		BinLocusData = mm::Mem::Offset<ptlib::bin::SwtLocusData>(BinLocusData, sizeof(ptlib::bin::SwtLocusData) + BinLocusData->FrameCount * sizeof(ptlib::bin::SwtKeyFrame));
	}

	return nullptr;
}
