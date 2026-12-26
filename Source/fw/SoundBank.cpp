#include "SoundBank.h"

#include "SoundDriver.h"
#include "SoundSource.h"

#include "ml/MicroThread.h"
#include "ml/WorkCpu.h"

#include "mm/Counter.h"

static mm::FixedCounter<uint16, 1, UINT16_MAX> SourceIdCounter;

fw::SoundBank* fw::SoundBank::Create(const char* InName, fw::SoundCategory InCategory, uint32 InSoundMax)
{
	fw::SoundDriver* Driver = fw::SoundDriver::GetPtr();

	if (fw::SoundBank* Bank = Driver->FindBank(InName))
	{
		Bank->AddRef();

		return Bank;
	}

	static uint32 BankId = 0;

	BankId++;

	if (not BankId)
	{
		BankId++;
	}

	fw::SoundBankParams Params;

	Params.MemHandle = fw::Mem_Proc;
	Params.Id = BankId;
	Params.Name = InName;
	Params.Category = InCategory;
	Params.SoundMax = InSoundMax;

	fw::SoundBank* Bank = mm::New<fw::SoundBank>(MM_TAG_ALLOC(fw::Mem_Proc), Params);

	Driver->AddBank(Bank);

	return Bank;
}

fw::SoundBank::SoundBank(const fw::SoundBankParams& InParams)
	: mm::RefObj(fw::Mem_Proc)
{
	Id = InParams.Id;
	Name = InParams.Name;
	NameHash = mm::String::Hash(InParams.Name);
	Category = InParams.Category;
	SoundMax = mm::Math::Min(InParams.SoundMax, 256);

	Sources.Initialize(InParams.MemHandle);

	SsdBank.Initialize(Id, Name);
	SsdGroup.Initialize(Id, SoundMax);
	SsdBank.AddGroup(&SsdGroup);
}

fw::SoundBank::~SoundBank()
{
}

void fw::SoundBank::Finalize()
{
	while (not Sources.IsEmpty())
	{
		fw::SoundSource* Source = *Sources.Front();
		float WaitTime = ml::FrameToTime(90.0f);

		while (Source->GetSsdRefCount() > 0)
		{
			ml::MicroThread::SleepTicks(1);

			WaitTime -= ml::WorkCpu::GetFrameElapsedTime();

			if (WaitTime <= 0.0f)
			{
				break;
			}
		}

		Sources.Remove(Sources.Front());

		mm::SafeRelease(Source);
	}

	while (SsdBank.GetRefCount() > 0)
	{
		if (SsdBank.GetEntryCount() == 0)
		{
			break;
		}

		ml::MicroThread::SleepTicks(1);
	}

	Sources.Clear();

	SsdBank.Finalize();
}

void fw::SoundBank::Update()
{
	for (auto Iter = Sources.Iter(); Iter; ++Iter)
	{
		fw::SoundSource* Source = *Iter;

		if (Source->GetRefCount() == 1 and not Source->GetSsdRefCount())
		{
			Iter.RemoveCurrent();

			Source->Release();
		}
	}
}

void fw::SoundBank::Stop(float InFadeTime)
{
	SsdBank.Stop(InFadeTime);
}

fw::SoundSource* fw::SoundBank::AddStream(const char* InPath, fw::SoundCategory InCategory, uint32 InPriority)
{
	if (fw::SoundSource* Source = FindSource(InPath))
	{
		return Source;
	}

	fw::SoundSourceStreamParams Params;

	Params.Category = InCategory;
	Params.BankId = Id;
	Params.Path = InPath;
	Params.SsdParams.Id = SourceIdCounter.Next();
	Params.SsdParams.GroupId = SsdGroup.GetId();
	Params.SsdParams.CategoryId = InCategory;
	Params.SsdParams.Priority = InPriority;
	Params.SsdParams.Volume = fw::SoundDriver::Get().GetBgmVolume(InPath);

	return fw::SoundSource::CreateStream(Params);
}

fw::SoundSource* fw::SoundBank::AddWave(const fw::SoundBankWaveParams& InParams)
{
	if (fw::SoundSource* Source = FindSource(InParams.Name))
	{
		return Source;
	}

	fw::SoundSourceWaveParams Params;

	Params.Category = InParams.Category;
	Params.BankId = Id;
	Params.Path = InParams.Path;
	Params.Name = InParams.Name;
	Params.Data = InParams.Data;
	Params.Size = InParams.Size;
	Params.SsdParams.Id = SourceIdCounter.Next();
	Params.SsdParams.GroupId = SsdGroup.GetId();
	Params.SsdParams.CategoryId = InParams.Category;

	if (InParams.bDecibel)
	{
		Params.SsdParams.Volume = 0.0f;
	}

	if (InParams.Pitch)
	{
		Params.SsdParams.Pitch = InParams.Pitch / 100.0f;
	}

	if (InParams.PitchRandomness)
	{
		Params.SsdParams.PitchRandomness = InParams.PitchRandomness / 100.0f;
	}

	if (InParams.VolumeRandomness > MM_SMALL_FLOAT)
	{
		Params.SsdParams.VolumeRandomness = InParams.VolumeRandomness;
	}

	if (InParams.b3D)
	{
		Params.SsdParams.bVolume3D = true;
		Params.SsdParams.bPitch3D = false;
		Params.SsdParams.bPan3D = true;
	}
	else
	{
		Params.SsdParams.bVolume3D = false;
		Params.SsdParams.bPitch3D = false;
		Params.SsdParams.bPan3D = false;
		Params.SsdParams.Volume = InParams.VolumeNear;

		if (Params.SsdParams.Volume == 0.0f)
		{
			Params.SsdParams.Volume = 1.0f;
		}
	}

	Params.SsdParams.bDecibel = InParams.bDecibel;
	Params.SsdParams.VolumeNear = InParams.VolumeNear;
	Params.SsdParams.VolumeRangeNear = InParams.VolumeRangeNear;
	Params.SsdParams.VolumeFar = InParams.VolumeFar;
	Params.SsdParams.VolumeRangeFar = InParams.VolumeRangeFar;

	return fw::SoundSource::CreateWave(Params);
}

void fw::SoundBank::AddSource(fw::SoundSource* InSource)
{
	Sources.Add(InSource);
}

void fw::SoundBank::RemoveSource(fw::SoundSource* InSource)
{
	Sources.Remove(InSource);
}

fw::SoundSource* fw::SoundBank::FindSource(const char* InName)
{
	for (fw::SoundSource* Source : Sources)
	{
		if (mm::String::Equals(Source->GetPath(), InName))
		{
			return Source;
		}
	}

	return nullptr;
}

void fw::SoundBank::AddSsdEntry(ssd::Entry* InEntry)
{
	if (not InEntry)
	{
		return;
	}

	SsdBank.AddEntry(InEntry);
}

void fw::SoundBank::RemoveSsdEntry(ssd::Entry* InEntry)
{
	if (not InEntry)
	{
		return;
	}

	SsdBank.RemoveEntry(InEntry);
}

const char* fw::SoundBank::GetName() const
{
	return Name;
}

uint32 fw::SoundBank::GetNameHash() const
{
	return NameHash;
}

uint32 fw::SoundBank::GetId() const
{
	return Id;
}

uint32 fw::SoundBank::GetSsdRefCount() const
{
	return SsdBank.GetRefCount();
}

uint32 fw::SoundBank::GetSsdEntryCount() const
{
	return SsdBank.GetEntryCount();
}
