#pragma once

#include "layer.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(layer)

struct SecondTextureParams
{
	explicit SecondTextureParams(const void* InBinData);
	~SecondTextureParams();
	void InitResources();
	void Update();
	grlib::Texture* GetTexture();

	const layer::bin::Def* BinData = nullptr;
	layer::TextureData* TextureData = nullptr;
	grlib::Buffer2 UniformBlock;
	uint16 IconCount = 0;
	uint16 IconIndex = 0;
	float BlendFactor = 1.0f;
};

MM_NAMESPACE_END()
