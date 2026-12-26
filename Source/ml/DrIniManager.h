#pragma once

#include "ml.h"

#include "DrPostParams.h"

#include "csvb/Data.h"

#include "grlib/Texture.h"

MM_NAMESPACE(ml)

class DrIniManager : public mm::NoCopy
{
public:
	explicit DrIniManager(ml::DrManager* InDrawManager);
	~DrIniManager();
	void Initialize();
	void ReadIniFile();
	void ReadTextureFile(grlib::Texture& InTexture, const char* InName);
	void ReadCameraLight();
	void ReadGlassBreak();
	void ReadWetnessData();
	void ReadFilterLut();
	grlib::Texture* GetAmbientBRDFTexture();
	grlib::Texture* GetIBLEnvTexture();
	grlib::Texture* GetOrientationTexture();
	grlib::Texture* GetToonLightGradTexture();
	grlib::Texture* GetToonDarkGradTexture();
	grlib::Texture* GetToonRimTexture();
	grlib::Texture* GetRainTexture();
	grlib::Texture* GetRainDepthTexture();
	grlib::Texture* GetDitherTexture(uint32 InIndex);
	grlib::Texture* GetFlagWaveTexture(uint32 InIndex);
	grlib::Texture* GetVolumeTexture(uint32 InIndex);
	ml::File* GetCameraLightFile();
	ml::File* GetGlassBreakFile();
	void GetWetnessParams(uint32 InWeather, bool& bOutWet, int32& OutFadeTime, int32& OutPuddlesFadeTime, float& OutShininessScale);
	ml::DrPostParams& GetDefaultPostParams();

private:
	static constexpr uint32 DITHER_TEXTURE_COUNT = 3;
	static constexpr uint32 FLAG_WAVE_TEXTURE_COUNT = 2;
	static constexpr uint32 VOLUME_TEXTURE_COUNT = 5;

	ml::DrManager* DrawManager = nullptr;
	grlib::Texture AmbientBRDFTexture;
	grlib::Texture IBLEnvTexture;
	grlib::Texture OrientationTexture;
	grlib::Texture ToonLightGradTexture;
	grlib::Texture ToonDarkGradTexture;
	grlib::Texture ToonRimTexture;
	grlib::Texture RainTexture;
	grlib::Texture RainDepthTexture;
	grlib::Texture DitherTextures[DITHER_TEXTURE_COUNT];
	grlib::Texture FlagWaveTextures[FLAG_WAVE_TEXTURE_COUNT];
	grlib::Texture VolumeTextures[VOLUME_TEXTURE_COUNT];
	ml::File* CameraLightFile = nullptr;
	ml::File* GlassBreakFile = nullptr;
	ml::File* FilterLutFile = nullptr;
	csvb::Data* WetnessData = nullptr;
	ml::DrPostParams DefaultPostParams;
};

MM_NAMESPACE_END()
