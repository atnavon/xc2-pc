#pragma once

#include "ptlib.h"

#include "grlib/Texture.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ptlib)

struct MaterialTexture
{
	uint32 Key = 0;
	uint32 UseCount = 0;
	const void* Data = nullptr;
	uint32 Size = 0;
	bool bGlobal = false;
	ptlib::bin::FxHeader* BinHeader = nullptr;
	ptlib::bin::FxHeader* BinPackHeader = nullptr;
	grlib::Texture Texture;
};

class MaterialManager : public mm::PtrSingleton<ptlib::MaterialManager>
{
public:
	static ptlib::MaterialManager* Create();
	static void Destroy();

	MaterialManager();
	virtual ~MaterialManager() override;
	void FreeAll();
	ptlib::MaterialTexture* CreateTexture(const void* InBinData, uint32 InSize, ptlib::bin::TextureSwizzle InSwizzle);
	ptlib::MaterialTexture* GetOrCreateTexture(uint32 InKey, const void* InData, uint32 InSize, bool bInGlobal, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader, ptlib::bin::TextureSwizzle InSwizzle);
	void FreeTexture(uint32 InKey, ptlib::bin::FxHeader* InBinPackHeader);
	ptlib::MaterialTexture* GetTextureByKey(uint32 InKey, ptlib::bin::FxHeader* InBinPackHeader);

private:
	static constexpr uint32 TEXTURE_COUNT = 2048;

	mm::InlineVector<ptlib::MaterialTexture*, TEXTURE_COUNT> FreeTextures;
	mm::InlineVector<ptlib::MaterialTexture*, TEXTURE_COUNT> UsedTextures;
	ptlib::MaterialTexture* Textures = nullptr;
};

MM_NAMESPACE_END()
