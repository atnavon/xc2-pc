#pragma once

#include "ptlib.h"

MM_NAMESPACE(ptlib)

class SwtPackData : public mm::NoCopy
{
public:
	explicit SwtPackData(const void* InBinData);
	~SwtPackData();
	bool FindState(uint32& OutStateIndex, const char* InName) const;
	bool FindKeyFrame(uint32& InOutStateIndex, int32& InOutFrameIndex, uint32 InLocusIndex) const;
	bool GetKeyFrameData(mm::Vec3& OutPos0, mm::Vec3& OutPos1, uint32 InStateIndex, int32 InFrameIndex, uint32 InLocusIndex) const;
	uint32 GetFrameCount(uint32 InStateIndex, uint32 InLocusIndex) const;
	const ptlib::bin::SwtLocusData* FindLocusData(uint32 InStateIndex, uint32 InLocusIndex) const;

private:
	const ptlib::bin::SwtData* BinData = nullptr;
	const ptlib::bin::SwtStateInfo* BinStateInfos = nullptr;
	const uint32* BinStateDataOffsets = nullptr;
};

MM_NAMESPACE_END()
