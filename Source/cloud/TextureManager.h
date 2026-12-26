#pragma once

#include "cloud.h"

MM_NAMESPACE(cloud)

class TextureManager : public mm::NoCopy
{
public:
	TextureManager();
	~TextureManager();
	void Initialize();
	grlib::Texture* GetVolumeTexture(uint32 InIndex);
	grlib::Texture* GetNoiseTexture();
	grlib::Texture* GetSmokeTexture();

private:
	grlib::Texture* VolumeTextures[2];
	grlib::Texture* NoiseTexture;
	grlib::Texture* SmokeTexture;
};

MM_NAMESPACE_END()
