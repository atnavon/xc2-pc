#include "TextureManager.h"

#include "Manager.h"
#include "TextureData.h"

#include "mm/Lock.h"

static mm::Lock Lock;

layer::TextureManager::TextureManager(layer::Manager* InManager)
{
	Manager = InManager;
}

layer::TextureManager::~TextureManager()
{
	TextureDatas.DeleteAll(Mem_Work);
}

layer::TextureData* layer::TextureManager::CreateTextureData(const layer::bin::TextureData* InBinData)
{
	MM_SCOPED_LOCK(Lock);

	for (layer::TextureData* TextureData : TextureDatas)
	{
		if (TextureData->GetBinData() == InBinData)
		{
			TextureData->AddRef();

			return TextureData;
		}
	}

	layer::TextureData* TextureData = mm::New<layer::TextureData>(MM_TAG_ALLOC(Mem_Work), InBinData, this);

	TextureDatas.Add(TextureData);

	return TextureData;
}

void layer::TextureManager::ReleaseTextureData(layer::TextureData* InTextureData)
{
	MM_SCOPED_LOCK(Lock);

	if (not InTextureData->DecRef())
	{
		TextureDatas.Delete(Mem_Work, InTextureData);
	}
}
