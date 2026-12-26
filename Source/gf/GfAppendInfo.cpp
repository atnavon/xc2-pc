#include "GfAppendInfo.h"

#include "GfAppend.h"

GfAppendInfo::GfAppendInfo()
{
}

GfAppendInfo::~GfAppendInfo()
{
	Clear();
}

void GfAppendInfo::Clear()
{
	for (uint32 i = 0; i < Appends[0].GetSize(); ++i)
	{
		mm::Delete(GfMem_Program, Appends[0][i]);
	}

	Appends[0].Clear();

	for (uint32 i = 0; i < Appends[1].GetSize(); ++i)
	{
		mm::Delete(GfMem_Program, Appends[1][i]);
	}

	Appends[1].Clear();

	Alternate = 0;
}

void GfAppendInfo::AddAppend(GfAppend* InAppend)
{
	Appends[Alternate].Add(InAppend);
}

GfAppend* GfAppendInfo::GetAppend(uint32 InIndex) const
{
	return Appends[Alternate][InIndex];
}

GfAppend* GfAppendInfo::GetAppend(uint32 InIndex, bool bInAlternate) const
{
	return Appends[bInAlternate ? 1 : 0][InIndex];
}

void GfAppendInfo::SetAlternate(bool bInEnable)
{
	Alternate = bInEnable ? 1 : 0;
}

bool GfAppendInfo::IsAlternate() const
{
	return Alternate != 0;
}

uint32 GfAppendInfo::GetAppendCount() const
{
	return Appends[Alternate].GetSize();
}

uint32 GfAppendInfo::GetAppendCount(bool bInAlternate) const
{
	return Appends[bInAlternate ? 1 : 0].GetSize();
}
