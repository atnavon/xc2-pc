#include "GfVoiceInfo.h"

#include "GfGameVoice.h"
#include "GfObjAcc.h"
#include "GfSoundManager.h"

#include "fw/Language.h"

GfVoiceInfo::GfVoiceInfo()
{
	Clear();
}

GfVoiceInfo::~GfVoiceInfo()
{
}

void GfVoiceInfo::Clear()
{
	if (PlaySoundHandle)
	{
		GfSoundManager::Stop(PlaySoundHandle, 0.0f);

		PlaySoundHandle = GfSoundHandle();
	}

	PlayPriority = 0;
	PlayVoiceHandle = GfVoiceHandle();
	PlayElapsed = 0.0f;
	PlayObjIdent = GfObjIdent();
	bClear = true;
	bParty = false;

	for (Job* Job : JobQueue)
	{
		mm::Delete(GfMem_Program, Job);
	}

	JobQueue.Clear();
}

void GfVoiceInfo::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = JobQueue.Iter(); Iter; ++Iter)
	{
		Job* Job = *Iter;

		if (not Job->Update())
		{
			break;
		}

		mm::Delete(GfMem_Program, Job);

		Iter.RemoveCurrent();
	}

	PlayElapsed += InUpdateInfo.ElapsedGameTime;
}

void GfVoiceInfo::CheckInvalid()
{
	if (not PlaySoundHandle)
	{
		return;
	}

	if (GfSoundManager::IsPlaying(PlaySoundHandle) or GfSoundManager::IsPreparing(PlaySoundHandle))
	{
		if (PlayElapsed <= 60.0f)
		{
			return;
		}
	}

	GfGameVoice::AddResult(PlayObjIdent, PlayVoiceHandle, GfGameVoiceResult_Stop);
	GfSoundManager::Stop(PlaySoundHandle, 0.0f);

	PlaySoundHandle = GfSoundHandle();
	PlayVoiceHandle = GfVoiceHandle();
	PlayPriority = 0;
	PlayElapsed = 0.0f;
}

void GfVoiceInfo::AddPlay(GfVoiceHandle InVoiceHandle, GfSoundHandle InSoundHandle, const GfObjIdent& InObjIdent, const GfVoiceName& InName, uint32 InPriority)
{
	PlaySoundHandle = InSoundHandle;
	PlayVoiceHandle = InVoiceHandle;
	PlayObjIdent = InObjIdent;
	PlayPriority = InPriority;
}

void GfVoiceInfo::AddPlay(GfVoiceHandle InVoiceHandle, const GfObjIdent& InObjIdent, const GfVoiceName& InName, uint32 InPriority)
{
	if (not JobQueue.IsFull())
	{
		PlayObjIdent = InObjIdent;

		JobQueue.PushBack(mm::New<JobPlay>(MM_TAG_ALLOC(GfMem_Program), this, InVoiceHandle, InObjIdent, InName, InPriority));
	}
}

void GfVoiceInfo::AddStop(uint32 InPriority)
{
	if (not JobQueue.IsFull() and PlaySoundHandle)
	{
		JobQueue.PushBack(mm::New<JobStop>(MM_TAG_ALLOC(GfMem_Program), this, InPriority));
	}
}

void GfVoiceInfo::AddWaitStop()
{
	if (not JobQueue.IsFull() and PlaySoundHandle)
	{
		JobQueue.PushBack(mm::New<JobWaitStop>(MM_TAG_ALLOC(GfMem_Program), this));
	}
}

void GfVoiceInfo::SetPlayInfoStart(GfVoiceHandle InVoiceHandle, GfSoundHandle InSoundHandle, const GfObjIdent& InObjIdent, uint32 InPriority)
{
	bClear = false;

	if (InSoundHandle)
	{
		GfSoundManager::Stop(PlaySoundHandle, 0.0f);

		PlayVoiceHandle = InVoiceHandle;
		PlaySoundHandle = InSoundHandle;
		PlayPriority = InPriority;
		PlayElapsed = 0.0f;
	}
	else
	{
		SetPlayInfoFailed(InVoiceHandle, InObjIdent);
	}
}

void GfVoiceInfo::SetPlayInfoStop(uint32 InPriority)
{
	if (PlayPriority == InPriority)
	{
		GfGameVoice::AddResult(PlayObjIdent, PlayVoiceHandle, GfGameVoiceResult_StopSamePrio);
	}
	else if (PlayPriority < InPriority)
	{
		GfGameVoice::AddResult(PlayObjIdent, PlayVoiceHandle, GfGameVoiceResult_StopHigherPrio);
	}
	else
	{
		GfGameVoice::AddResult(PlayObjIdent, PlayVoiceHandle, GfGameVoiceResult_Stop);
	}

	PlaySoundHandle = GfSoundHandle();
	PlayVoiceHandle = GfVoiceHandle();
	PlayPriority = 0;
}

void GfVoiceInfo::SetPlayInfoFailed(GfVoiceHandle InVoiceHandle, const GfObjIdent& InObjIdent)
{
	GfGameVoice::AddResult(InObjIdent, InVoiceHandle, GfGameVoiceResult_Fail);
}

void GfVoiceInfo::SetParty()
{
	bParty = true;
}

const GfObjIdent& GfVoiceInfo::GetPlayObjIdent() const
{
	return PlayObjIdent;
}

GfVoiceHandle GfVoiceInfo::GetPlayVoiceHandle() const
{
	return PlayVoiceHandle;
}

uint32 GfVoiceInfo::GetPlayPriority() const
{
	return PlayPriority;
}

bool GfVoiceInfo::IsEnableVoiceHandle(GfVoiceHandle InVoiceHandle) const
{
	if (not InVoiceHandle)
	{
		return false;
	}

	if (PlayVoiceHandle == InVoiceHandle)
	{
		return true;
	}

	for (Job* Job : JobQueue)
	{
		if (Job->GetVoiceHandle() == InVoiceHandle)
		{
			return true;
		}
	}

	return false;
}

bool GfVoiceInfo::IsSoundValid() const
{
	return PlaySoundHandle != GfSoundHandle();
}

bool GfVoiceInfo::IsJobPending() const
{
	return not JobQueue.IsEmpty();
}

bool GfVoiceInfo::IsEmpty() const
{
	return not IsSoundValid() and not IsJobPending();
}

bool GfVoiceInfo::IsClear() const
{
	return bClear;
}

const GfVoiceName& GfVoiceInfo::GetName()
{
	static GfVoiceName EmptyName("");

	for (Job* Job : JobQueue)
	{
		if (const GfVoiceName* Name = Job->GetName())
		{
			return *Name;
		}
	}

	return EmptyName;
}

GfVoiceInfo::JobPlay::JobPlay(GfVoiceInfo* InVoiceInfo, GfVoiceHandle InVoiceHandle, const GfObjIdent& InObjIdent, const GfVoiceName& InName, uint32 InPriority)
	: Name(InName)
{
	VoiceInfo = InVoiceInfo;
	VoiceHandle = InVoiceHandle;
	ObjIdent = InObjIdent;
	Priority = InPriority;
}

bool GfVoiceInfo::JobPlay::Update()
{
	if (VoiceInfo->bParty)
	{
		if (GfGameVoice::IsPlayVoiceParty())
		{
			return false;
		}
	}

	fw::SoundCategory Category;

	if (GfDataObjAcc(ObjIdent).GetType() == GfObjType_Enemy)
	{
		Category = fw::SoundCategory_EnemyVoice;
	}
	else
	{
		Category = fw::SoundCategory_Voice;
	}

	mm::Str16 Path;

	Name.GetCharPath(Path);

	GfSoundHandle SoundHandle = GfSoundManager::PlayVoice(mm::Str256::Format("/stream/voice/%s/%s%s.wav", fw::Language::GetVoiceFolder(), Path, Name.GetName()), 1.0f, false, Category);

	VoiceInfo->SetPlayInfoStart(VoiceHandle, SoundHandle, ObjIdent, Priority);

	return true;
}

const GfVoiceName* GfVoiceInfo::JobPlay::GetName() const
{
	return &Name;
}

GfVoiceHandle GfVoiceInfo::JobPlay::GetVoiceHandle() const
{
	return VoiceHandle;
}

GfVoiceInfo::JobStop::JobStop(GfVoiceInfo* InVoiceInfo, uint32 InPriority)
{
	VoiceInfo = InVoiceInfo;
	Priority = InPriority;
}

bool GfVoiceInfo::JobStop::Update()
{
	if (VoiceInfo->IsSoundValid())
	{
		GfSoundManager::Stop(VoiceInfo->PlaySoundHandle, 0.0f);

		VoiceInfo->SetPlayInfoStop(Priority);
	}

	return true;
}

const GfVoiceName* GfVoiceInfo::JobStop::GetName() const
{
	return nullptr;
}

GfVoiceHandle GfVoiceInfo::JobStop::GetVoiceHandle() const
{
	return GfVoiceHandle();
}

GfVoiceInfo::JobWaitStop::JobWaitStop(GfVoiceInfo* InVoiceInfo)
{
	VoiceInfo = InVoiceInfo;
}

bool GfVoiceInfo::JobWaitStop::Update()
{
	if (VoiceInfo->IsSoundValid())
	{
		return false;
	}

	return true;
}

const GfVoiceName* GfVoiceInfo::JobWaitStop::GetName() const
{
	return nullptr;
}

GfVoiceHandle GfVoiceInfo::JobWaitStop::GetVoiceHandle() const
{
	return GfVoiceHandle();
}
