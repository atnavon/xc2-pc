#include "MaterialManager.h"

#include "Binary.h"

ptlib::MaterialManager* ptlib::MaterialManager::Create()
{
	ptlib::MaterialManager* MaterialManager = mm::New<ptlib::MaterialManager>(MM_TAG_ALLOC(ptlib::Mem_System));

	return MaterialManager;
}

void ptlib::MaterialManager::Destroy()
{
	mm::Delete(ptlib::Mem_System, This);
}

ptlib::MaterialManager::MaterialManager()
{
	Textures = mm::NewN<ptlib::MaterialTexture>(MM_TAG_ALLOC(ptlib::Mem_System), TEXTURE_COUNT);

	for (uint32 i = 0; i < TEXTURE_COUNT; ++i)
	{
		FreeTextures.Add(&Textures[i]);
	}
}

ptlib::MaterialManager::~MaterialManager()
{
	mm::DeleteN(ptlib::Mem_System, This->Textures, TEXTURE_COUNT);
}

void ptlib::MaterialManager::FreeAll()
{
	FreeTextures.Clear();
	UsedTextures.Clear();

	mm::SafeDeleteN(ptlib::Mem_System, This->Textures, TEXTURE_COUNT);
}

ptlib::MaterialTexture* ptlib::MaterialManager::CreateTexture(const void* InBinData, uint32 InSize, ptlib::bin::TextureSwizzle InSwizzle)
{
	if (FreeTextures.IsEmpty())
	{
		return nullptr;
	}

	ptlib::MaterialTexture* Texture = FreeTextures[0];

	FreeTextures.RemoveAt(0);

	grlib::TextureSwizzle Swizzle[4] = {};

	switch (InSwizzle)
	{
		case ptlib::bin::TextureSwizzle_RRRR:
			Swizzle[0] = grlib::TextureSwizzle_Red;
			Swizzle[1] = grlib::TextureSwizzle_Red;
			Swizzle[2] = grlib::TextureSwizzle_Red;
			Swizzle[3] = grlib::TextureSwizzle_Red;
			break;
		case ptlib::bin::TextureSwizzle_RRRI:
			Swizzle[0] = grlib::TextureSwizzle_Red;
			Swizzle[1] = grlib::TextureSwizzle_Red;
			Swizzle[2] = grlib::TextureSwizzle_Red;
			Swizzle[3] = grlib::TextureSwizzle_One;
			break;
		case ptlib::bin::TextureSwizzle_IIIR:
			Swizzle[0] = grlib::TextureSwizzle_One;
			Swizzle[1] = grlib::TextureSwizzle_One;
			Swizzle[2] = grlib::TextureSwizzle_One;
			Swizzle[3] = grlib::TextureSwizzle_Red;
			break;
	}

	Texture->Texture.Initialize(InBinData, InSize, grlib::TextureUsageFlag_Texture, Swizzle);

	return Texture;
}

ptlib::MaterialTexture* ptlib::MaterialManager::GetOrCreateTexture(uint32 InKey, const void* InData, uint32 InSize, bool bInGlobal, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader, ptlib::bin::TextureSwizzle InSwizzle)
{
	for (ptlib::MaterialTexture* Texture : UsedTextures)
	{
		if (Texture->Data == InData and Texture->Size == InSize)
		{
			Texture->UseCount++;

			return Texture;
		}
	}

	ptlib::MaterialTexture* Texture = CreateTexture(InData, InSize, InSwizzle);

	Texture->Key = InKey;
	Texture->UseCount = 1;
	Texture->Data = InData;
	Texture->Size = InSize;
	Texture->bGlobal = bInGlobal;
	Texture->BinHeader = InBinHeader;
	Texture->BinPackHeader = InBinPackHeader;

	UsedTextures.Add(Texture);

	return Texture;
}

void ptlib::MaterialManager::FreeTexture(uint32 InKey, ptlib::bin::FxHeader* InBinPackHeader)
{
	for (auto Iter = UsedTextures.Iter(); Iter; ++Iter)
	{
		ptlib::MaterialTexture* Texture = *Iter;

		if (Texture->Key == InKey and not Texture->bGlobal and Texture->BinPackHeader == InBinPackHeader)
		{
			--Texture->UseCount;

			if (not Texture->UseCount)
			{
				Texture->Texture.Finalize();

				Iter.RemoveCurrent();

				FreeTextures.Add(Texture);
			}
		}
	}
}

ptlib::MaterialTexture* ptlib::MaterialManager::GetTextureByKey(uint32 InKey, ptlib::bin::FxHeader* InBinPackHeader)
{
	for (ptlib::MaterialTexture* Texture : UsedTextures)
	{
		if (Texture->Key == InKey)
		{
			if (Texture->bGlobal)
			{
				return Texture;
			}

			if (not Texture->BinPackHeader or Texture->BinPackHeader == InBinPackHeader)
			{
				return Texture;
			}
		}
	}

	return nullptr;
}
