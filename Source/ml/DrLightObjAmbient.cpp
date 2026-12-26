#include "DrLightObjAmbient.h"

ml::DrLightObjAmbient::DrLightObjAmbient(ml::DrPixelManager* InPixelManager)
	: ml::DrLightObj(InPixelManager)
{
	Type = ml::DrLightObjType_Ambient;
}

void ml::DrLightObjAmbient::SetColor(const mm::Col3& InValue)
{
	Color = InValue;
}

const mm::Col3& ml::DrLightObjAmbient::GetColor() const
{
	return Color;
}
