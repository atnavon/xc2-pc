#include "DrMdoSeamTextureList.h"

#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamReadMemManager.h"
#include "DrTextureBinary.h"

#include "grlib/Texture.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoSeamTextureList::DrMdoSeamTextureList(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamTextureList::~DrMdoSeamTextureList()
{
	Finalize();
}

void ml::DrMdoSeamTextureList::InitializeResource(const void* InBinResource, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	ml::DrMdoSeamResource::InitializeResource(InBinResource, InResourceIndex, InReadBuffer);

	ReleaseElapsed = 0.0f;
}

void ml::DrMdoSeamTextureList::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamTextureList::Initialize(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ReleaseElapsed = 0.0f;

	const ml::bin::DrMdoTextureData* BinTextureList = mm::Cast<ml::bin::DrMdoTextureData>(ReadBufferObj->Buffer);

	TextureCount = BinTextureList->TextureCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<grlib::Texture>(TextureCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	Textures = Builder.AddMany<grlib::Texture>(TextureCount);

	for (uint32 i = 0; i < TextureCount; ++i)
	{
		const ml::bin::DrMdoTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoTexture>(BinTextureList, BinTextureList->TexturesOffset, i);

		Textures[i].Initialize(mm::Mem::Offset(BinTextureList, BinTexture->DataOffset), BinTexture->DataSize, grlib::TextureUsageFlag_Texture);

		if (BinTexture->NameOffset and BinTexture->NameOffset != UINT32_MAX)
		{
			Textures[i].SetDebugName(mm::Mem::Offset<char>(BinTextureList, BinTexture->NameOffset));
		}
	}

	InReadMemManager.FreeBufferObj(ReadBufferObj);

	ReadBufferObj = nullptr;
}

void ml::DrMdoSeamTextureList::Finalize()
{
	mm::SafeDestructN(Textures, TextureCount);

	TextureCount = 0;

	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);
}

float ml::DrMdoSeamTextureList::IncreaseReleaseElapsed(float InDeltaFrame)
{
	ReleaseElapsed += InDeltaFrame;

	return ReleaseElapsed;
}

void ml::DrMdoSeamTextureList::ResetReleaseElapsed()
{
	ReleaseElapsed = 0.0f;
}

grlib::Texture* ml::DrMdoSeamTextureList::GetTexture(uint16 InIndex)
{
	MM_ASSERT(InIndex < TextureCount);

	return &Textures[InIndex];
}

uint32 ml::DrMdoSeamTextureList::GetDataSize()
{
	return mm::Cast<ml::bin::DrMdoSeamResource>(BinResource)->DataSize;
}
