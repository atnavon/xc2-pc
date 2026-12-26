#include "GfMenuTagSpace.h"

const char* GfMenuTagSpace::GetTag() const
{
	return "ML:Space";
}

const char* GfMenuTagSpace::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	return " ";
}
