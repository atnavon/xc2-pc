#include "DataManager.h"

#include "ml/DeviceFile.h"

cloud::DataManager::DataManager()
{
	ml::DeviceFileReadParams ReadParams;

	ReadParams.MemHandle = cloud::Mem_Data;

	ShaderFileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/cloud/shd_cloud.wishp", ReadParams, this);
	VolumeTexture1FileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/cloud/volume.witex", ReadParams, this);
	VolumeTexture2FileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/cloud/volume2.witex", ReadParams, this);
	NoiseTextureFileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/cloud/pnoise.witex", ReadParams, this);
	SmokeTextureFileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/cloud/tg_smoke_01_n.witex", ReadParams, this);
}

cloud::DataManager::~DataManager()
{
	if (ShaderFileHandle)
	{
		ml::DeviceFile::CancelAsync(ShaderFileHandle);
	}

	if (VolumeTexture1FileHandle)
	{
		ml::DeviceFile::CancelAsync(VolumeTexture1FileHandle);
	}

	if (VolumeTexture2FileHandle)
	{
		ml::DeviceFile::CancelAsync(VolumeTexture2FileHandle);
	}

	if (NoiseTextureFileHandle)
	{
		ml::DeviceFile::CancelAsync(NoiseTextureFileHandle);
	}

	if (SmokeTextureFileHandle)
	{
		ml::DeviceFile::CancelAsync(SmokeTextureFileHandle);
	}

	mm::Free(cloud::Mem_Data, BinShaderData);
	mm::Free(cloud::Mem_Data, BinVolumeTexture1Data);
	mm::Free(cloud::Mem_Data, BinVolumeTexture2Data);
	mm::Free(cloud::Mem_Data, BinNoiseTextureData);
	mm::Free(cloud::Mem_Data, BinSmokeTextureData);
}

void cloud::DataManager::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result != ml::DeviceFileResult_ReadSuccess)
	{
		return;
	}

	if (InInfo.FileHandle == ShaderFileHandle)
	{
		InInfo.FileHandle->ReadBuffer = nullptr;

		BinShaderData = InInfo.Buffer;
		ShaderDataSize = InInfo.Size;
		ShaderFileHandle = nullptr;
	}
	else if (InInfo.FileHandle == VolumeTexture1FileHandle)
	{
		InInfo.FileHandle->ReadBuffer = nullptr;

		BinVolumeTexture1Data = InInfo.Buffer;
		VolumeTexture1DataSize = InInfo.Size;
		VolumeTexture1FileHandle = nullptr;
	}
	else if (InInfo.FileHandle == VolumeTexture2FileHandle)
	{
		InInfo.FileHandle->ReadBuffer = nullptr;

		BinVolumeTexture2Data = InInfo.Buffer;
		VolumeTexture2DataSize = InInfo.Size;
		VolumeTexture2FileHandle = nullptr;
	}
	else if (InInfo.FileHandle == NoiseTextureFileHandle)
	{
		InInfo.FileHandle->ReadBuffer = nullptr;

		BinNoiseTextureData = InInfo.Buffer;
		NoiseTextureDataSize = InInfo.Size;
		NoiseTextureFileHandle = nullptr;
	}
	else if (InInfo.FileHandle == SmokeTextureFileHandle)
	{
		InInfo.FileHandle->ReadBuffer = nullptr;

		BinSmokeTextureData = InInfo.Buffer;
		SmokeTextureDataSize = InInfo.Size;
		SmokeTextureFileHandle = nullptr;
	}
}

const void* cloud::DataManager::GetBinShaderData() const
{
	return BinShaderData;
}

const void* cloud::DataManager::GetBinVolumeTexture1Data() const
{
	return BinVolumeTexture1Data;
}

const void* cloud::DataManager::GetBinVolumeTexture2Data() const
{
	return BinVolumeTexture2Data;
}

const void* cloud::DataManager::GetBinNoiseTextureData() const
{
	return BinNoiseTextureData;
}

const void* cloud::DataManager::GetBinSmokeTextureData() const
{
	return BinSmokeTextureData;
}

uint32 cloud::DataManager::GetVolumeTexture1Size()
{
	return VolumeTexture1DataSize;
}

uint32 cloud::DataManager::GetVolumeTexture2Size()
{
	return VolumeTexture2DataSize;
}

uint32 cloud::DataManager::GetNoiseTextureSize()
{
	return NoiseTextureDataSize;
}

uint32 cloud::DataManager::GetSmokeTextureSize()
{
	return SmokeTextureDataSize;
}

bool cloud::DataManager::IsReadComplete() const
{
	return BinShaderData and BinVolumeTexture1Data and BinVolumeTexture2Data and BinNoiseTextureData and BinSmokeTextureData;
}
