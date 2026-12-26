#include "GfDataDevelop.h"

#include "GfBdat_FLD_DevelopmentLevel.h"
#include "GfDataFlags.h"

void GfDataDevelop::SetLevel(uint32 InZoneId, uint32 InLevel)
{
	if (not InZoneId)
	{
		return;
	}

	GfDataFlags::Set(GfFlag4_DevelopLevels_Start, InZoneId, mm::Math::Clamp(InLevel, 1, GF_DEVELOP_LEVEL_MAX));
}

uint32 GfDataDevelop::GetLevel(uint32 InZoneId)
{
	if (not InZoneId)
	{
		return 0;
	}

	return GfDataFlags::Get(GfFlag4_DevelopLevels_Start, InZoneId);
}

void GfDataDevelop::SetPoint(uint32 InZoneId, uint32 InPoint)
{
	if (not InZoneId)
	{
		return;
	}

	uint32 PointMax = FLD_DevelopmentLevel_Value(GfDevelopConfigId_Level1Point + GF_DEVELOP_LEVEL_MAX - 1);

	GfDataFlags::Set(GfFlag16_DevelopPoint, InZoneId, mm::Math::Min(InPoint, PointMax));
}

uint32 GfDataDevelop::GetPoint(uint32 InZoneId)
{
	if (not InZoneId)
	{
		return 0;
	}

	return GfDataFlags::Get(GfFlag16_DevelopPoint, InZoneId);
}
