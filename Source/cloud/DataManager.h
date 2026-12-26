#pragma once

#include "cloud.h"

#include "ml/IDeviceFileEvent.h"

MM_NAMESPACE(cloud)

class DataManager : public mm::NoCopy, public ml::IDeviceFileEvent
{
public:
	DataManager();
	virtual ~DataManager() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	const void* GetBinShaderData() const;
	const void* GetBinVolumeTexture1Data() const;
	const void* GetBinVolumeTexture2Data() const;
	const void* GetBinNoiseTextureData() const;
	const void* GetBinSmokeTextureData() const;
	uint32 GetVolumeTexture1Size();
	uint32 GetVolumeTexture2Size();
	uint32 GetNoiseTextureSize();
	uint32 GetSmokeTextureSize();
	bool IsReadComplete() const;

private:
	void* BinShaderData = nullptr;
	void* BinVolumeTexture1Data = nullptr;
	void* BinVolumeTexture2Data = nullptr;
	void* BinNoiseTextureData = nullptr;
	void* BinSmokeTextureData = nullptr;
	uint32 ShaderDataSize = 0;
	uint32 VolumeTexture1DataSize = 0;
	uint32 VolumeTexture2DataSize = 0;
	uint32 NoiseTextureDataSize = 0;
	uint32 SmokeTextureDataSize = 0;
	ml::DeviceFileHandle* ShaderFileHandle = nullptr;
	ml::DeviceFileHandle* VolumeTexture1FileHandle = nullptr;
	ml::DeviceFileHandle* VolumeTexture2FileHandle = nullptr;
	ml::DeviceFileHandle* NoiseTextureFileHandle = nullptr;
	ml::DeviceFileHandle* SmokeTextureFileHandle = nullptr;
};

MM_NAMESPACE_END()
