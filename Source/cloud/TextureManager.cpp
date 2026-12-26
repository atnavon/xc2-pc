#include "TextureManager.h"

#include "DataManager.h"
#include "Manager.h"

#include "grlib/Texture.h"

cloud::TextureManager::TextureManager()
{
}

cloud::TextureManager::~TextureManager()
{
	mm::Delete(cloud::Mem_Work, VolumeTextures[0]);
	mm::Delete(cloud::Mem_Work, VolumeTextures[1]);
	mm::Delete(cloud::Mem_Work, NoiseTexture);
	mm::Delete(cloud::Mem_Work, SmokeTexture);
}

void cloud::TextureManager::Initialize()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::DataManager& DataManager = CloudManager.GetDataManager();

	VolumeTextures[0] = mm::New<grlib::Texture>(MM_TAG_ALLOC(cloud::Mem_Work));
	VolumeTextures[1] = mm::New<grlib::Texture>(MM_TAG_ALLOC(cloud::Mem_Work));
	NoiseTexture = mm::New<grlib::Texture>(MM_TAG_ALLOC(cloud::Mem_Work));
	SmokeTexture = mm::New<grlib::Texture>(MM_TAG_ALLOC(cloud::Mem_Work));

	VolumeTextures[0]->Initialize(DataManager.GetBinVolumeTexture1Data(), DataManager.GetVolumeTexture1Size(), grlib::TextureUsageFlag_Texture);
	VolumeTextures[1]->Initialize(DataManager.GetBinVolumeTexture2Data(), DataManager.GetVolumeTexture2Size(), grlib::TextureUsageFlag_Texture);
	NoiseTexture->Initialize(DataManager.GetBinNoiseTextureData(), DataManager.GetNoiseTextureSize(), grlib::TextureUsageFlag_Texture);
	SmokeTexture->Initialize(DataManager.GetBinSmokeTextureData(), DataManager.GetSmokeTextureSize(), grlib::TextureUsageFlag_Texture);

	VolumeTextures[0]->SetDebugName("Cloud volume 1");
	VolumeTextures[1]->SetDebugName("Cloud volume 2");
	NoiseTexture->SetDebugName("Cloud noise");
	SmokeTexture->SetDebugName("Cloud smoke");
}

grlib::Texture* cloud::TextureManager::GetVolumeTexture(uint32 InIndex)
{
	return VolumeTextures[InIndex];
}

grlib::Texture* cloud::TextureManager::GetNoiseTexture()
{
	return NoiseTexture;
}

grlib::Texture* cloud::TextureManager::GetSmokeTexture()
{
	return SmokeTexture;
}
