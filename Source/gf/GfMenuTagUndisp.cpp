#include "GfMenuTagUndisp.h"

const char* GfMenuTagUndisp::GetTag() const
{
	return "ML:undisp";
}

const char* GfMenuTagUndisp::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	return " ";
}
