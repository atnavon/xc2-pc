#include "SoundPack.h"

#include "SoundBank.h"
#include "SoundManager.h"
#include "SoundSource.h"

#include "arc/Data.h"

#include "mm/Path.h"

fw::SoundPack* fw::SoundPack::Create(fw::SoundPackParams& InParams)
{
	return Create(nullptr, InParams);
}

fw::SoundPack* fw::SoundPack::Create(mm::MemHandle InMemHandle, fw::SoundPackParams& InParams)
{
	fw::SoundManager* SoundManager = fw::SoundManager::GetPtr();

	if (fw::SoundPack* Pack = SoundManager->FindPack(InParams.Path, InMemHandle))
	{
		Pack->AddRef();

		return Pack;
	}

	fw::SoundPack* Pack = mm::New<fw::SoundPack>(MM_TAG_ALLOC(fw::Mem_Proc), InParams.Category, InMemHandle, InParams.Path, InParams.Priority);

	Pack->Bank = fw::SoundBank::Create(mm::Str256::Format("%s_%p", InParams.Path, InMemHandle.Value), InParams.Category, InParams.SoundMax);

	Pack->SetSourceData(InParams.SourceData, InParams.SourceSize);

	fw::SoundManager::Get().AddPack(Pack);

	return Pack;
}

fw::SoundPack::SoundPack(fw::SoundCategory InCategory, mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority)
	: mm::RefObj(fw::Mem_Proc)
{
	Category = InCategory;
	MemHandle = InMemHandle;
	Priority = InPriority;
	Path = InPath;
	PathHash = mm::String::Hash(Path);
	FileName = mm::Path::GetFileNameWithoutExtension(Path);
}

fw::SoundPack::~SoundPack()
{
	if (Bank)
	{
		Bank->Stop(0.0f);
	}

	for (fw::SoundSource* Source : Sources)
	{
		mm::Release(Source);
	}

	mm::Release(Bank);

	fw::SoundManager::Get().RemovePack(this);
}

void fw::SoundPack::Stop(float InFadeTime)
{
	Bank->Stop(InFadeTime);
}

void fw::SoundPack::SetSourceData(const void* InData, uint32 InSize)
{
	SourceData = InData;
	SourceSize = InSize;

	arc::ArcData ArcData(InData);

	struct SoundPackSourceMetadata
	{
		float VolumeRangeNear;
		float VolumeNear;
		float VolumeRangeFar;
		float VolumeFar;
		uint16 Priority;
		uint16 Id;
		uint32 Pitch;
		uint32 PitchRandomness;
		float VolumeRandomness;
		uint32 UnitType;
	} Metadata;

	for (uint32 i = 0; i < ArcData.GetFileCount(); ++i)
	{
		ArcData.GetFileMetadata(i, &Metadata, sizeof(SoundPackSourceMetadata));

		fw::SoundBankWaveParams WaveParams;

		WaveParams.Path = Path;
		WaveParams.Name = ArcData.GetFileName(i);
		WaveParams.Data = ArcData.GetFileAddress(i);
		WaveParams.Size = ArcData.GetFileSize(i);
		WaveParams.Category = Category;
		WaveParams.Priority = Priority + Metadata.Priority;
		WaveParams.VolumeRangeNear = Metadata.VolumeRangeNear;
		WaveParams.VolumeNear = Metadata.VolumeNear;
		WaveParams.VolumeRangeFar = Metadata.VolumeRangeFar;
		WaveParams.VolumeFar = Metadata.VolumeFar;
		WaveParams.Pitch = Metadata.Pitch;
		WaveParams.PitchRandomness = Metadata.PitchRandomness;
		WaveParams.VolumeRandomness = Metadata.VolumeRandomness;
		WaveParams.b3D = Metadata.VolumeRangeFar > 0.00001f;
		WaveParams.bDecibel = Metadata.UnitType != 0;

		if (not WaveParams.Size)
		{
			continue;
		}

		fw::SoundSource* Source = Bank->AddWave(WaveParams);

		Source->AddRef();

		Sources.Add(Source);

		fw::SoundPackSourceInfo& SourceInfo = SourceInfos.Add();

		SourceInfo.Id = Metadata.Id;
		SourceInfo.NameHash = ArcData.GetFileNameHash(i);
	}
}

fw::SoundSource* fw::SoundPack::FindSource(const char* InName) const
{
	uint32 NameHash = mm::String::Hash(InName);

	for (uint32 i = 0; i < SourceInfos.GetSize(); ++i)
	{
		if (SourceInfos[i].NameHash == NameHash and mm::String::Equals(Sources[i]->GetName(), InName))
		{
			return Sources[i];
		}
	}

	return nullptr;
}

fw::SoundSource* fw::SoundPack::FindSource(uint32 InId) const
{
	for (uint32 i = 0; i < SourceInfos.GetSize(); ++i)
	{
		if (SourceInfos[i].Id == InId)
		{
			return Sources[i];
		}
	}

	return nullptr;
}

mm::MemHandle fw::SoundPack::GetMemHandle() const
{
	return MemHandle;
}

const char* fw::SoundPack::GetPath() const
{
	return Path;
}

const char* fw::SoundPack::GetFileName() const
{
	return FileName;
}

fw::SoundCategory fw::SoundPack::GetCategory() const
{
	return Category;
}
