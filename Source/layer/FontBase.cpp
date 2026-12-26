#include "FontBase.h"

layer::FontBase::FontBase()
{
}

void layer::FontBase::Release()
{
	bRelease_Dbl[layer::DblNext] = true;
}

void layer::FontBase::InitResources()
{
}

bool layer::FontBase::IsRelease() const
{
	return bRelease_Dbl[layer::DblNow];
}
