#include "AccDefObj.h"

#include "ObjTopDef.h"
#include "ObjTopMask.h"

layer::AccDefObj::AccDefObj(layer::Obj* InObj)
{
	Obj = InObj;
}

void layer::AccDefObj::SetIconIndex(uint16 InIndex)
{
	if (Obj->GetType() == layer::Type_Def)
	{
		mm::BaseCast<layer::ObjTopDef>(Obj)->SetIconIndex(InIndex);
	}
	else if (Obj->GetType() == layer::Type_Mask)
	{
		mm::BaseCast<layer::ObjTopMask>(Obj)->SetIconIndex(InIndex);
	}
}

void layer::AccDefObj::SetGaugeMode(layer::GaugeMode InMode)
{
	if (Obj->GetType() == layer::Type_Def)
	{
		mm::BaseCast<layer::ObjTopDef>(Obj)->SetGaugeMode(InMode);
	}
}

void layer::AccDefObj::SetGaugeValue(float InValue)
{
	if (Obj->GetType() == layer::Type_Def)
	{
		mm::BaseCast<layer::ObjTopDef>(Obj)->SetGaugeValue(InValue);
	}
}

void layer::AccDefObj::SetTextureData(const void* InBinData)
{
	if (Obj->GetType() == layer::Type_Def)
	{
		mm::BaseCast<layer::ObjTopDef>(Obj)->SetTextureData(0, InBinData);
	}
}

void layer::AccDefObj::SetTextureData(grlib::Texture* InTexture)
{
	if (Obj->GetType() == layer::Type_Def)
	{
		mm::BaseCast<layer::ObjTopDef>(Obj)->SetTextureData(0, InTexture);
	}
}

uint16 layer::AccDefObj::GetIconIndex() const
{
	if (Obj->GetType() == layer::Type_Def)
	{
		return mm::BaseCast<layer::ObjTopDef>(Obj)->GetIconIndex();
	}
	else if (Obj->GetType() == layer::Type_Mask)
	{
		return mm::BaseCast<layer::ObjTopMask>(Obj)->GetIconIndex();
	}
	else
	{
		return 0;
	}
}

uint16 layer::AccDefObj::GetIconCount() const
{
	if (Obj->GetType() == layer::Type_Def)
	{
		return mm::BaseCast<layer::ObjTopDef>(Obj)->GetIconCount();
	}
	else if (Obj->GetType() == layer::Type_Mask)
	{
		return mm::BaseCast<layer::ObjTopMask>(Obj)->GetIconCount();
	}
	else
	{
		return 0;
	}
}

layer::GaugeMode layer::AccDefObj::GetGaugeMode() const
{
	if (Obj->GetType() == layer::Type_Def)
	{
		return mm::BaseCast<layer::ObjTopDef>(Obj)->GetGaugeMode();
	}
	else
	{
		return layer::GaugeMode_None;
	}
}

float layer::AccDefObj::GetGaugeValue() const
{
	if (Obj->GetType() == layer::Type_Def)
	{
		return mm::BaseCast<layer::ObjTopDef>(Obj)->GetGaugeValue();
	}
	else
	{
		return 0.0f;
	}
}
