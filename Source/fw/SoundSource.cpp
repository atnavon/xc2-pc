#include "SoundSource.h"

#include "SoundBank.h"
#include "SoundDriver.h"

#include "mm/Path.h"

#include "ssd/Entry.h"
#include "ssd/Source.h"

fw::SoundSource* fw::SoundSource::CreateStream(const fw::SoundSourceStreamParams& InParams)
{
	fw::SoundSource* Source = mm::New<fw::SoundSource>(MM_TAG_ALLOC(fw::Mem_Proc), InParams);

	Source->Id = InParams.SsdParams.Id;
	Source->Flags.Set(fw::SoundSourceFlag_Stream);

	Source->SsdSource = mm::New<ssd::Source>(MM_TAG_ALLOC(fw::Mem_Proc));
	Source->SsdSource->InitializeFile(InParams.Path);

	Source->SsdEntry = mm::New<ssd::Entry>(MM_TAG_ALLOC(fw::Mem_Proc));
	Source->SsdEntry->Initialize(Source->SsdSource, InParams.SsdParams);

	Source->Bank->AddSsdEntry(Source->SsdEntry);
	Source->Bank->AddSource(Source);

	return Source;
}

fw::SoundSource* fw::SoundSource::CreateWave(const fw::SoundSourceWaveParams& InParams)
{
	fw::SoundSource* Source = mm::New<fw::SoundSource>(MM_TAG_ALLOC(fw::Mem_Proc), InParams);

	Source->Id = InParams.SsdParams.Id;

	Source->SsdSource = mm::New<ssd::Source>(MM_TAG_ALLOC(fw::Mem_Proc));
	Source->SsdSource->InitializeMemory(InParams.Data, InParams.Size);

	Source->SsdEntry = mm::New<ssd::Entry>(MM_TAG_ALLOC(fw::Mem_Proc));
	Source->SsdEntry->Initialize(Source->SsdSource, InParams.SsdParams);

	Source->Bank->AddSsdEntry(Source->SsdEntry);
	Source->Bank->AddSource(Source);

	if (InParams.SsdParams.bVolume3D)
	{
		Source->Flags.Set(fw::SoundSourceFlag_3D);
	}

	return Source;
}

fw::SoundSource::SoundSource(const fw::SoundSourceStreamParams& InParams)
	: mm::RefObj(fw::Mem_Proc)
{
	Path = InParams.Path;
	PathHash = mm::String::Hash(Path);

	Name = mm::Path::FindFileName(InParams.Path);
	NameHash = mm::String::Hash(Name);

	BankId = InParams.BankId;
	Bank = fw::SoundDriver::Get().FindBank(InParams.BankId);
}

fw::SoundSource::SoundSource(const fw::SoundSourceWaveParams& InParams)
	: mm::RefObj(fw::Mem_Proc)
{
	Path = InParams.Path;
	PathHash = mm::String::Hash(Path);

	if (not mm::String::IsNullOrEmpty(InParams.Name))
	{
		Name = InParams.Name;
		NameHash = mm::String::Hash(Name);
	}

	BankId = InParams.BankId;
	Bank = fw::SoundDriver::Get().FindBank(InParams.BankId);
}

fw::SoundSource::~SoundSource()
{
	Bank->RemoveSsdEntry(SsdEntry);

	mm::Delete(fw::Mem_Proc, SsdEntry);
	mm::Delete(fw::Mem_Proc, SsdSource);

	Bank->RemoveSource(this);
}

const char* fw::SoundSource::GetPath() const
{
	return Path;
}

const char* fw::SoundSource::GetName() const
{
	return Name;
}

ssd::Entry* fw::SoundSource::GetSsdEntry() const
{
	return SsdEntry;
}

uint32 fw::SoundSource::GetBankId() const
{
	return BankId;
}

uint32 fw::SoundSource::GetSsdRefCount() const
{
	if (not SsdSource)
	{
		return 0;
	}

	return SsdSource->GetRefCount();
}

bool fw::SoundSource::IsStream() const
{
	return Flags.Test(fw::SoundSourceFlag_Stream);
}

bool fw::SoundSource::Is3D() const
{
	return Flags.Test(fw::SoundSourceFlag_3D);
}

bool fw::SoundSource::IsLoop() const
{
	if (not SsdSource)
	{
		return false;
	}

	return SsdSource->GetAudioDataInfo().bLoop;
}
