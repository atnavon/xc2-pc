#include "TextureData.h"

#include "ObjBinary.h"
#include "TextureManager.h"

#include "grlib/Texture.h"

#include "mm/PackedBufferBuilder.h"

layer::TextureData::TextureData(const layer::bin::TextureData* InBinData, layer::TextureManager* InManager)
{
	Manager = InManager;

	Initialize(InBinData);
}

layer::TextureData::~TextureData()
{
	Finalize();
}

uint32 layer::TextureData::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 layer::TextureData::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

void layer::TextureData::Initialize(const layer::bin::TextureData* InBinData)
{
	Finalize();

	BinData = InBinData;
	TextureCount = InBinData->TextureCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<grlib::Texture>(BinData->TextureCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(Mem_Graphics));

	Textures = Builder.AddMany<grlib::Texture>(BinData->TextureCount);
}

void layer::TextureData::Finalize()
{
	if (not WorkBuffer)
	{
		return;
	}

	mm::SafeDestructN(Textures, TextureCount);
	mm::SafeFree(Mem_Graphics, WorkBuffer);

	TextureCount = 0;
}

void layer::TextureData::InitResources()
{
	if (not bNeedsSetup)
	{
		return;
	}

	for (uint32 i = 0; i < TextureCount; ++i)
	{
		const layer::bin::Texture* BinTexture = mm::Mem::Offset<layer::bin::Texture>(BinData, BinData->TexturesOffset, i);

		Textures[i].Initialize(mm::Mem::Offset(BinData, BinTexture->DataOffset), BinTexture->DataSize, grlib::TextureUsageFlag_Texture);
	}

	bNeedsSetup = false;
}

void layer::TextureData::Release()
{
	Manager->ReleaseTextureData(this);
}

const layer::bin::TextureData* layer::TextureData::GetBinData()
{
	return BinData;
}

grlib::Texture* layer::TextureData::GetTexture(uint32 InIndex)
{
	MM_ASSERT(InIndex < TextureCount);

	return &Textures[InIndex];
}
