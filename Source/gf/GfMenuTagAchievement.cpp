#include "GfMenuTagAchievement.h"

#include "GfMenuReference.h"

#include "mm/InlineString.h"
#include "mm/Pair.h"

const char* GfMenuTagAchievement::GetTag() const
{
	return "ML:AchieveParam";
}

const char* GfMenuTagAchievement::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	return GfMenuReference::GetString(0).GetStr("<error>");
}
