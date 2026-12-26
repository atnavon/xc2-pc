#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class TextureList : public mm::NoCopy
{
public:
	TextureList();
	~TextureList();
	void Update(grlib::Texture** InTextures, layer::TextureData* InDefaultTextureData);
	void AddTexture(uint16 InIndex, const void* InBinData);
	void AddTexture(uint16 InIndex, grlib::Texture* InTexture);
	grlib::Texture* GetTexture(uint32 InListIndex, uint32 InTextureIndex) const;
	void Clear();

private:
	mm::IntrusiveList<layer::TextureListItem> Items;
	mm::IntrusiveList<layer::TextureListItem> PendingAddItems_Dbl[2];
};

enum TextureListItemFlag : uint8
{
	TextureListItemFlag_PendingReleaseEven,
	TextureListItemFlag_PendingReleaseOdd,
	TextureListItemFlag_RawTexture,
	TextureListItemFlag_COUNT,
};

MM_ENUM_BITMAP(TextureListItemFlag, TextureListItemFlags);

struct TextureListItem
{
	MM_INTRUSIVE_LIST_OBJ(TextureListItem);
	union
	{
		const void* BinData = nullptr;
		grlib::Texture* Texture;
	};
	layer::TextureData* TextureData = nullptr;
	layer::TextureListItemFlags Flags;
	uint16 Index = 0;
};

MM_NAMESPACE_END()
