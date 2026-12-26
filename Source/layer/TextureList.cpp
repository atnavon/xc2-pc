#include "TextureList.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "RenderManager.h"
#include "TextureData.h"
#include "TextureManager.h"

layer::TextureList::TextureList()
{
}

layer::TextureList::~TextureList()
{
	Clear();
}

void layer::TextureList::Update(grlib::Texture** InTextures, layer::TextureData* InDefaultTextureData)
{
	for (auto Iter = Items.Iter(); Iter; ++Iter)
	{
		layer::TextureListItem* Item = *Iter;

		if (Item->Flags.Test(layer::TextureListItemFlag_PendingReleaseEven + layer::DblNow))
		{
			if (InTextures)
			{
				InTextures[Item->Index] = InDefaultTextureData->GetTexture(Item->Index);
			}

			mm::SafeRelease(Item->TextureData);

			Iter.DeleteCurrent(Mem_Work);
		}
	}

	for (auto Iter = PendingAddItems_Dbl[layer::DblNow].Iter(); Iter; ++Iter)
	{
		layer::TextureListItem* Item = *Iter;

		Iter.RemoveCurrent();

		if (Item->Flags.Test(layer::TextureListItemFlag_RawTexture))
		{
			if (InTextures)
			{
				InTextures[Item->Index] = Item->Texture;
			}
		}
		else
		{
			const layer::bin::Def* BinDefData = mm::Cast<layer::bin::Def>(Item->BinData);

			if (BinDefData->TextureDataOffset)
			{
				Item->TextureData = layer::Manager::Get().GetRenderManager().GetTextureManager().CreateTextureData(mm::Mem::Offset<layer::bin::TextureData>(BinDefData, BinDefData->TextureDataOffset));
				Item->TextureData->InitResources();
			}

			if (InTextures)
			{
				InTextures[Item->Index] = Item->TextureData->GetTexture(0);
			}
		}

		Items.Add(Item);
	}
}

void layer::TextureList::AddTexture(uint16 InIndex, const void* InBinData)
{
	MM_ASSERT(InBinData);

	for (layer::TextureListItem* Item : Items)
	{
		if (Item->Index == InIndex)
		{
			Item->Flags.Set(layer::TextureListItemFlag_PendingReleaseEven + layer::DblNext);
		}
	}

	layer::TextureListItem* Item = mm::New<layer::TextureListItem>(MM_TAG_ALLOC(Mem_Work));

	Item->BinData = InBinData;
	Item->Index = InIndex;

	PendingAddItems_Dbl[layer::DblNext].Add(Item);
}

void layer::TextureList::AddTexture(uint16 InIndex, grlib::Texture* InTexture)
{
	MM_ASSERT(InTexture);

	for (layer::TextureListItem* Item : Items)
	{
		if (Item->Index == InIndex)
		{
			Item->Flags.Set(layer::TextureListItemFlag_PendingReleaseEven + layer::DblNext);
		}
	}

	layer::TextureListItem* Item = mm::New<layer::TextureListItem>(MM_TAG_ALLOC(Mem_Work));

	Item->Texture = InTexture;
	Item->Index = InIndex;
	Item->Flags.Set(layer::TextureListItemFlag_RawTexture);

	PendingAddItems_Dbl[layer::DblNext].Add(Item);
}

grlib::Texture* layer::TextureList::GetTexture(uint32 InListIndex, uint32 InTextureIndex) const
{
	for (const layer::TextureListItem* Item : Items)
	{
		if (Item->Index == InListIndex)
		{
			if (Item->Flags.Test(layer::TextureListItemFlag_RawTexture))
			{
				return Item->Texture;
			}
			else
			{
				return Item->TextureData->GetTexture(InTextureIndex);
			}
		}
	}

	return nullptr;
}

void layer::TextureList::Clear()
{
	for (layer::TextureListItem* Item : Items)
	{
		mm::SafeRelease(Item->TextureData);
	}

	Items.DeleteAll(Mem_Work);

	for (layer::TextureListItem* Item : PendingAddItems_Dbl[0])
	{
		mm::SafeRelease(Item->TextureData);
	}

	PendingAddItems_Dbl[0].DeleteAll(Mem_Work);

	for (layer::TextureListItem* Item : PendingAddItems_Dbl[1])
	{
		mm::SafeRelease(Item->TextureData);
	}

	PendingAddItems_Dbl[1].DeleteAll(Mem_Work);
}
