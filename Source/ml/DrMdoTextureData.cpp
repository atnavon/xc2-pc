#include "DrMdoTextureData.h"

#include "DrManager.h"
#include "DrStreamingList.h"
#include "DrTextureBinary.h"

#include "grlib/Texture.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoTextureData::DrMdoTextureData(const ml::bin::DrMdoTextureData* InBinTextureData)
{
	BinTextureData = InBinTextureData;
	BinBase = InBinTextureData;
	StreamingList = nullptr;

	Initialize(nullptr);
	LoadDefaultTextures();
}

ml::DrMdoTextureData::DrMdoTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, const void* InBinBase)
{
	BinTextureData = InBinTextureData;
	BinBase = InBinBase;
	StreamingList = nullptr;

	Initialize(nullptr);
	LoadDefaultTextures();
}

ml::DrMdoTextureData::DrMdoTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, ml::DrStreamingList* InStreamingList, const void* InBinBase, const uint16* InBinTextureIndices)
{
	BinTextureData = InBinTextureData;
	BinBase = InBinBase;
	StreamingList = InStreamingList;

	Initialize(InBinTextureIndices);
	LoadDefaultTextures();
}

ml::DrMdoTextureData::~DrMdoTextureData()
{
	Finalize();
}

uint32 ml::DrMdoTextureData::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 ml::DrMdoTextureData::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

void ml::DrMdoTextureData::Update()
{
	if (Flags.Test(ml::DrMdoTextureDataFlag_Streaming))
	{
		if (Flags.Test(ml::DrMdoTextureDataFlag_StreamHigh))
		{
			StreamingList->SetUseMode(ml::DrStreamingListUseMode_HighRes);
		}
		else if (Flags.Test(ml::DrMdoTextureDataFlag_StreamMid))
		{
			StreamingList->SetUseMode(ml::DrStreamingListUseMode_MidRes);
		}
		else
		{
			StreamingList->SetUseMode(ml::DrStreamingListUseMode_LowRes);
		}

		bTexturesStreamed = StreamingList->AreTexturesReady();
	}

	Flags.Clear(ml::DrMdoTextureDataFlag_StreamMid);
	Flags.Clear(ml::DrMdoTextureDataFlag_StreamHigh);
}

void ml::DrMdoTextureData::Initialize(const uint16* InBinTextureIndices)
{
	Finalize();

	TextureCount = BinTextureData->TextureCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<grlib::Texture>(TextureCount);

	if (StreamingList)
	{
		Builder.Reserve<uint16>(TextureCount);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	DefaultTextures = Builder.AddMany<grlib::Texture>(TextureCount);

	if (StreamingList)
	{
		StreamingTextureIndicesPlusOne = Builder.AddMany<uint16>(TextureCount);
		Flags.Set(ml::DrMdoTextureDataFlag_Streaming);

		if (InBinTextureIndices)
		{
			for (uint32 i = 0; i < StreamingList->GetTextureCount(); ++i)
			{
				StreamingTextureIndicesPlusOne[InBinTextureIndices[i]] = i + 1;
			}
		}
	}
	else
	{
		StreamingTextureIndicesPlusOne = nullptr;
	}
}

void ml::DrMdoTextureData::Finalize()
{
	mm::SafeDestructN(DefaultTextures, TextureCount);

	TextureCount = 0;
	StreamingTextureIndicesPlusOne = nullptr;
	bBaseTexturesLoaded = false;

	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);

	Flags.Clear();
	bTexturesStreamed = false;
}

void ml::DrMdoTextureData::LoadDefaultTextures()
{
	for (uint32 i = 0; i < TextureCount; ++i)
	{
		const ml::bin::DrMdoTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoTexture>(BinTextureData, BinTextureData->TexturesOffset, i);

		DefaultTextures[i].Initialize(mm::Mem::Offset(BinBase, BinTexture->DataOffset), BinTexture->DataSize, grlib::TextureUsageFlag_Texture);

		if (BinTexture->NameOffset and BinTexture->NameOffset != UINT32_MAX)
		{
			DefaultTextures[i].SetDebugName(mm::Mem::Offset<char>(BinTextureData, BinTexture->NameOffset));
		}
	}

	Flags.Set(ml::DrMdoTextureDataFlag_TextureListReady);
}

const ml::bin::DrMdoTextureData* ml::DrMdoTextureData::GetBinTextureData()
{
	return BinTextureData;
}

ml::DrStreamingList* ml::DrMdoTextureData::GetStreamingList()
{
	return StreamingList;
}

grlib::Texture* ml::DrMdoTextureData::GetDefaultTexture(uint32 InIndex)
{
	return &DefaultTextures[InIndex];
}

grlib::Texture* ml::DrMdoTextureData::GetStreamedTexture(uint32 InIndex)
{
	if (StreamingTextureIndicesPlusOne[InIndex])
	{
		return StreamingList->GetTexture(StreamingTextureIndicesPlusOne[InIndex] - 1);
	}
	else
	{
		return &DefaultTextures[InIndex];
	}
}

uint32 ml::DrMdoTextureData::GetTextureCount()
{
	return TextureCount;
}

bool ml::DrMdoTextureData::AreTexturesStreamed()
{
	return bTexturesStreamed;
}

void ml::DrMdoTextureData::SetStreamMidResTextures()
{
	Flags.Set(ml::DrMdoTextureDataFlag_StreamMid);
}

void ml::DrMdoTextureData::SetStreamHighResTextures()
{
	Flags.Set(ml::DrMdoTextureDataFlag_StreamMid);
	Flags.Set(ml::DrMdoTextureDataFlag_StreamHigh);
}
