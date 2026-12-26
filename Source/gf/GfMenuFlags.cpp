#include "GfMenuFlags.h"

#include "GfDataFlags.h"
#include "GfFlags.h"

void GfMenuFlags::Set(GfMenuFlag1 InFlag, bool bInValue)
{
	GfDataFlags::Set(GfFlag1_Menu_Start, InFlag, bInValue);
}

void GfMenuFlags::Set(GfMenuFlag1 InFlag, uint32 InIndex, bool bInValue)
{
	GfDataFlags::Set(GfFlag1_Menu_Start, InFlag + InIndex, bInValue);
}

void GfMenuFlags::Set(GfMenuFlag2 InFlag, uint8 InValue)
{
	GfDataFlags::Set(GfFlag2_Menu_Start, InFlag, InValue);
}

void GfMenuFlags::Set(GfMenuFlag2 InFlag, uint32 InIndex, uint8 InValue)
{
	GfDataFlags::Set(GfFlag2_Menu_Start, InFlag + InIndex, InValue);
}

void GfMenuFlags::Set(GfMenuFlag4 InFlag, uint8 InValue)
{
	GfDataFlags::Set(GfFlag4_Menu_Start, InFlag, InValue);
}

void GfMenuFlags::Set(GfMenuFlag4 InFlag, uint32 InIndex, uint8 InValue)
{
	GfDataFlags::Set(GfFlag4_Menu_Start, InFlag + InIndex, InValue);
}

bool GfMenuFlags::Get(GfMenuFlag1 InFlag)
{
	return GfDataFlags::Get(GfFlag1_Menu_Start, InFlag);
}

bool GfMenuFlags::Get(GfMenuFlag1 InFlag, uint32 InIndex)
{
	return GfDataFlags::Get(GfFlag1_Menu_Start, InFlag + InIndex);
}

uint8 GfMenuFlags::Get(GfMenuFlag2 InFlag)
{
	return GfDataFlags::Get(GfFlag2_Menu_Start, InFlag);
}

uint8 GfMenuFlags::Get(GfMenuFlag2 InFlag, uint32 InIndex)
{
	return GfDataFlags::Get(GfFlag2_Menu_Start, InFlag + InIndex);
}

uint8 GfMenuFlags::Get(GfMenuFlag4 InFlag)
{
	return GfDataFlags::Get(GfFlag4_Menu_Start, InFlag);
}

uint8 GfMenuFlags::Get(GfMenuFlag4 InFlag, uint32 InIndex)
{
	return GfDataFlags::Get(GfFlag4_Menu_Start, InFlag + InIndex);
}
