#include "ObjDef.h"

#include "ObjManager.h"

layer::ObjDef::ObjDef()
{
}

layer::ObjDef::~ObjDef()
{
}

void layer::ObjDef::UpdateTextures()
{
	TextureList.Update(Textures, TextureData);
}

void layer::ObjDef::SetIconIndex(uint16 InIndex)
{
	IconIndex = InIndex;
}

void layer::ObjDef::SetGaugeMode(layer::GaugeMode InMode)
{
	GaugeMode = InMode;
}

void layer::ObjDef::SetGaugeValue(float InValue)
{
	GaugeValue = InValue;
}

void layer::ObjDef::SetTextureData(uint32 InIndex, const void* InBinData)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	TextureList.AddTexture(InIndex, InBinData);
}

void layer::ObjDef::SetTextureData(uint32 InIndex, grlib::Texture* InTexture)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	TextureList.AddTexture(InIndex, InTexture);
}

uint16 layer::ObjDef::GetIconIndex() const
{
	return IconIndex;
}

uint16 layer::ObjDef::GetIconCount() const
{
	return IconCount;
}

layer::GaugeMode layer::ObjDef::GetGaugeMode() const
{
	return GaugeMode;
}

float layer::ObjDef::GetGaugeValue() const
{
	return GaugeValue;
}
