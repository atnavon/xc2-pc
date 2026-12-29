#include "FontIconSet.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "RenderManager.h"
#include "TextureData.h"
#include "TextureManager.h"

layer::FontIconSet::FontIconSet(const void* InBinData, layer::Type InType)
{
	Type = InType;

	BinData = mm::Cast<layer::bin::Def>(InBinData);

	if (BinData->Flags & layer::bin::DefFlag_Icon)
	{
		BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinData, BinData->IconDataOffset);
		IconCount = BinIconData->IconCount;
	}

	if (BinData->TextureDataOffset)
	{
		TextureData = layer::Manager::Get().GetRenderManager().GetTextureManager().CreateTextureData(mm::Mem::Offset<layer::bin::TextureData>(BinData, BinData->TextureDataOffset));
	}

	const layer::bin::DefInfoData* BinInfoData = mm::Mem::Offset<layer::bin::DefInfoData>(BinData, BinData->InfoDataOffset);

	Size = mm::Vec2(BinInfoData->PixelWidth, BinInfoData->PixelHeight);

#ifdef SWITCH2_EDITION
	Size *= 0.75f;
#endif
}

layer::FontIconSet::~FontIconSet()
{
	if (TextureData)
	{
		TextureData->Release();
	}
}

void layer::FontIconSet::InitResources()
{
	if (TextureData)
	{
		TextureData->InitResources();
	}
}

grlib::Texture* layer::FontIconSet::GetTexture() const
{
	return TextureData->GetTexture(0);
}

mm::Vec2 layer::FontIconSet::GetSize(uint32 InIndex) const
{
	if (not BinIconData)
	{
		return Size;
	}

	if (InIndex >= IconCount)
	{
		InIndex = 0;
	}

	const layer::bin::DefIcon* BinIcon = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset, InIndex);

	return Size * BinIcon->Scale;
}

mm::Vec2 layer::FontIconSet::GetUVPos(uint32 InIndex) const
{
	if (not BinIconData)
	{
		return mm::Vec2::Zero;
	}

	if (InIndex >= IconCount)
	{
		InIndex = 0;
	}

	const layer::bin::DefIcon* BinIcon = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset, InIndex);

	return BinIcon->UVPos;
}

mm::Vec2 layer::FontIconSet::GetUVSize(uint32 InIndex) const
{
	if (not BinIconData)
	{
		return mm::Vec2::One;
	}

	if (InIndex >= IconCount)
	{
		InIndex = 0;
	}

	const layer::bin::DefIcon* BinIcon = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset, InIndex);

	return BinIcon->UVSize;
}
