#include "DrMdoTextureManager.h"

#include "DrManager.h"
#include "DrMdoTextureData.h"

ml::DrMdoTextureManager::DrMdoTextureManager()
{
}

ml::DrMdoTextureManager::~DrMdoTextureManager()
{
	TextureDataList.DeleteAll(ml::DrManager::Get().GetClassMem());
}

void ml::DrMdoTextureManager::Update()
{
	for (ml::DrMdoTextureData* TextureData : TextureDataList)
	{
		TextureData->Update();
	}
}

ml::DrMdoTextureData* ml::DrMdoTextureManager::CreateTextureData(const ml::bin::DrMdoTextureData* InBinTextureData)
{
	for (ml::DrMdoTextureData* TextureData : TextureDataList)
	{
		if (TextureData->GetBinTextureData() == InBinTextureData)
		{
			TextureData->AddRef();

			return TextureData;
		}
	}

	ml::DrMdoTextureData* TextureData = mm::New<ml::DrMdoTextureData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinTextureData);

	TextureDataList.Add(TextureData);

	return TextureData;
}

ml::DrMdoTextureData* ml::DrMdoTextureManager::CreateTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, const void* InBinBase)
{
	for (ml::DrMdoTextureData* TextureData : TextureDataList)
	{
		if (TextureData->GetBinTextureData() == InBinTextureData)
		{
			TextureData->AddRef();

			return TextureData;
		}
	}

	ml::DrMdoTextureData* TextureData = mm::New<ml::DrMdoTextureData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinTextureData, InBinBase);

	TextureDataList.Add(TextureData);

	return TextureData;
}

ml::DrMdoTextureData* ml::DrMdoTextureManager::CreateTextureData(const ml::bin::DrMdoTextureData* InBinTextureData, ml::DrStreamingList* InStreamingList, const void* InBinBase, const uint16* InBinTextureIndices)
{
	for (ml::DrMdoTextureData* TextureData : TextureDataList)
	{
		if (TextureData->GetStreamingList() == InStreamingList)
		{
			TextureData->AddRef();

			return TextureData;
		}
	}

	ml::DrMdoTextureData* TextureData = mm::New<ml::DrMdoTextureData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinTextureData, InStreamingList, InBinBase, InBinTextureIndices);

	TextureDataList.Add(TextureData);

	return TextureData;
}

void ml::DrMdoTextureManager::ReleaseTextureData(ml::DrMdoTextureData* InTextureData)
{
	if (not InTextureData->DecRef())
	{
		TextureDataList.Delete(ml::DrManager::Get().GetClassMem(), InTextureData);
	}
}
