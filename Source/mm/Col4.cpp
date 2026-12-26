#include "Col4.h"

const mm::Col4 mm::Col4::Transparent(0.0f, 0.0f, 0.0f, 0.0f);
const mm::Col4 mm::Col4::White(1.0f, 1.0f, 1.0f, 1.0f);
const mm::Col4 mm::Col4::Gray(0.5f, 0.5f, 0.5f, 1.0f);
const mm::Col4 mm::Col4::Black(0.0f, 0.0f, 0.0f, 1.0f);
const mm::Col4 mm::Col4::Red(1.0f, 0.0f, 0.0f, 1.0f);
const mm::Col4 mm::Col4::Green(0.0f, 1.0f, 0.0f, 1.0f);
const mm::Col4 mm::Col4::Blue(0.0f, 0.0f, 1.0f, 1.0f);
const mm::Col4 mm::Col4::Yellow(1.0f, 1.0f, 0.0f, 1.0f);
const mm::Col4 mm::Col4::Cyan(0.0f, 1.0f, 1.0f, 1.0f);
const mm::Col4 mm::Col4::Magenta(1.0f, 0.0f, 1.0f, 1.0f);
const mm::Col4 mm::Col4::Salmon(1.0f, 0.5f, 0.5f, 1.0f);
const mm::Col4 mm::Col4::Orange(1.0f, 0.5f, 0.0f, 1.0f);

mm::Col4 mm::Col4::Lerp(mm::Col4 InA, mm::Col4 InB, float InAlpha)
{
	mm::Col4 Lerp;

	Lerp.R = mm::Math::Lerp(InA.R, InB.R, InAlpha);
	Lerp.G = mm::Math::Lerp(InA.G, InB.G, InAlpha);
	Lerp.B = mm::Math::Lerp(InA.B, InB.B, InAlpha);
	Lerp.A = mm::Math::Lerp(InA.A, InB.A, InAlpha);

	return Lerp;
}

mm::Col4 mm::Col4::LerpStable(mm::Col4 InA, mm::Col4 InB, float InAlpha)
{
	mm::Col4 Lerp;

	Lerp.R = mm::Math::LerpStable(InA.R, InB.R, InAlpha);
	Lerp.G = mm::Math::LerpStable(InA.G, InB.G, InAlpha);
	Lerp.B = mm::Math::LerpStable(InA.B, InB.B, InAlpha);
	Lerp.A = mm::Math::LerpStable(InA.A, InB.A, InAlpha);

	return Lerp;
}
