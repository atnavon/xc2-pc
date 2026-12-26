#include "Col3.h"

const mm::Col3 mm::Col3::White(1.0f, 1.0f, 1.0f);
const mm::Col3 mm::Col3::Gray(0.5f, 0.5f, 0.5f);
const mm::Col3 mm::Col3::Black(0.0f, 0.0f, 0.0f);
const mm::Col3 mm::Col3::Red(1.0f, 0.0f, 0.0f);
const mm::Col3 mm::Col3::Green(0.0f, 1.0f, 0.0f);
const mm::Col3 mm::Col3::Blue(0.0f, 0.0f, 1.0f);
const mm::Col3 mm::Col3::Yellow(1.0f, 1.0f, 0.0f);
const mm::Col3 mm::Col3::Cyan(0.0f, 1.0f, 1.0f);
const mm::Col3 mm::Col3::Magenta(1.0f, 0.0f, 1.0f);
const mm::Col3 mm::Col3::Salmon(1.0f, 0.5f, 0.5f);
const mm::Col3 mm::Col3::Orange(1.0f, 0.5f, 0.0f);

mm::Col3 mm::Col3::Lerp(mm::Col3 InA, mm::Col3 InB, float InAlpha)
{
	mm::Col3 Lerp;

	Lerp.R = mm::Math::Lerp(InA.R, InB.R, InAlpha);
	Lerp.G = mm::Math::Lerp(InA.G, InB.G, InAlpha);
	Lerp.B = mm::Math::Lerp(InA.B, InB.B, InAlpha);

	return Lerp;
}

mm::Col3 mm::Col3::LerpStable(mm::Col3 InA, mm::Col3 InB, float InAlpha)
{
	mm::Col3 Lerp;

	Lerp.R = mm::Math::LerpStable(InA.R, InB.R, InAlpha);
	Lerp.G = mm::Math::LerpStable(InA.G, InB.G, InAlpha);
	Lerp.B = mm::Math::LerpStable(InA.B, InB.B, InAlpha);

	return Lerp;
}
