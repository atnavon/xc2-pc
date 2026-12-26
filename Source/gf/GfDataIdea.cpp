#include "GfDataIdea.h"

#include "GfBdat_BLD_Idea.h"
#include "GfSaveData.h"

#include "mm/InlineVector.h"

uint32 GfDataIdea::GetLevel(const GfDriverIdeagramData& InIdeagramData, GfIdea InIdea)
{
	return InIdeagramData.Ideas[InIdea].Level;
}

void GfDataIdea::SetLevel(GfDriverIdeagramData& InIdeagramData, GfIdea InIdea, uint32 InLevel)
{
	InIdeagramData.Ideas[InIdea].Level = InLevel;
	InIdeagramData.Ideas[InIdea].Point = BLD_Idea_NeedPoint(InLevel);
}

uint32 GfDataIdea::GetPoint(const GfDriverIdeagramData& InIdeagramData, GfIdea InIdea)
{
	return InIdeagramData.Ideas[InIdea].Point;
}

void GfDataIdea::SetPoint(GfDriverIdeagramData& InIdeagramData, GfIdea InIdea, uint32 InPoint)
{
	InIdeagramData.Ideas[InIdea].Point = InPoint;
	InIdeagramData.Ideas[InIdea].Level = GF_DRIVER_IDEA_LEVEL_MAX;

	for (uint32 i = 0; i < GF_DRIVER_IDEA_LEVEL_MAX; ++i)
	{
		if (InPoint < BLD_Idea_NeedPoint(i + 1))
		{
			InIdeagramData.Ideas[InIdea].Level = i;

			break;
		}
	}
}

GfAttribute GfDataIdea::GetIdeaAttribute1(GfIdea InIdea)
{
	switch (InIdea)
	{
		case GfIdea_Bravery:
			return GfAttribute_Fire;
		case GfIdea_Truth:
			return GfAttribute_Wind;
		case GfIdea_Compassion:
			return GfAttribute_Earth;
		case GfIdea_Justice:
			return GfAttribute_Light;
	}

	return GfAttribute_None;
}

GfAttribute GfDataIdea::GetIdeaAttribute2(GfIdea InIdea)
{
	switch (InIdea)
	{
		case GfIdea_Bravery:
			return GfAttribute_Water;
		case GfIdea_Truth:
			return GfAttribute_Ice;
		case GfIdea_Compassion:
			return GfAttribute_Volt;
		case GfIdea_Justice:
			return GfAttribute_Dark;
	}

	return GfAttribute_None;
}

GfIdea GfDataIdea::GetAttributeIdea(GfAttribute InAttribute)
{
	switch (InAttribute)
	{
		case GfAttribute_Fire:
			return GfIdea_Bravery;
		case GfAttribute_Water:
			return GfIdea_Bravery;
		case GfAttribute_Wind:
			return GfIdea_Truth;
		case GfAttribute_Earth:
			return GfIdea_Compassion;
		case GfAttribute_Volt:
			return GfIdea_Compassion;
		case GfAttribute_Ice:
			return GfIdea_Truth;
		case GfAttribute_Light:
			return GfIdea_Justice;
		case GfAttribute_Dark:
			return GfIdea_Justice;
	}

	return GfIdea_COUNT;
}
