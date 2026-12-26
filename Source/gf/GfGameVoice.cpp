#include "GfGameVoice.h"

#include "GfManager.h"
#include "GfObjUtil.h"
#include "GfSmallComFieldVoice.h"
#include "GfSoundManager.h"
#include "GfVoiceInfo.h"
#include "GfVoiceName.h"

#include "fw/Language.h"

void GfGameVoice::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		VoiceInfo->CheckInvalid();
	}

	for (auto Iter = This->PlayVoiceInfos.Iter(); Iter; ++Iter)
	{
		GfVoiceInfo* VoiceInfo = *Iter;

		if (VoiceInfo->IsEmpty())
		{
			This->FreeVoiceInfos.Add(VoiceInfo);

			Iter.RemoveCurrent();
		}
	}

	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		VoiceInfo->Update(InUpdateInfo);
	}
}

void GfGameVoice::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpFadeOut:
			StopAllVoice();
			break;
	}
}

void GfGameVoice::AddResult(const GfObjIdent& InObjIdent, GfVoiceHandle InVoiceHandle, GfGameVoiceResult InResult)
{
	if (This->Results.IsFull())
	{
		This->Results.PopFront();
	}

	GfGameVoiceResultInfo& ResultInfo = This->Results.PushBack();

	ResultInfo.ObjIdent = InObjIdent;
	ResultInfo.VoiceHandle = InVoiceHandle;
	ResultInfo.Result = InResult;
}

GfVoiceHandle GfGameVoice::PlayVoice(const char* InName)
{
	GfVoiceName VoiceName(InName);

	if (This->FreeVoiceInfos.IsEmpty())
	{
		return GfVoiceHandle();
	}

	GfVoiceInfo* VoiceInfo = This->FreeVoiceInfos.PopFront();

	This->PlayVoiceInfos.Add(VoiceInfo);

	GfVoiceHandle VoiceHandle;

	VoiceHandle.Counter = This->HandleCounter.Next();

	mm::Str16 CharPath;

	VoiceName.GetCharPath(CharPath);

	mm::Str256 VoicePath = mm::Str256::Format("/stream/voice/%s/%s%s.wav", fw::Language::GetVoiceFolder(), CharPath, VoiceName.GetName());

	GfSoundHandle SoundHandle = GfSoundManager::PlayVoice(VoicePath, 1.0f, false, fw::SoundCategory_Voice);

	VoiceInfo->AddPlay(VoiceHandle, SoundHandle, GfObjIdent(GfObjType_Driver, -2), VoiceName, 3);

	return VoiceHandle;
}

GfVoiceHandle GfGameVoice::PlayVoice(const GfObjIdent& InObjIdent, const char* InName, uint32 InPriority, bool bInParty)
{
	GfObjIdent ObjIdent = InObjIdent;
	GfVoiceName VoiceName(InName);

	if (GfManager::IsDestroyNow())
	{
		return GfVoiceHandle();
	}

	if (not VoiceName.IsValid())
	{
		return GfVoiceHandle();
	}

	GfVoiceInfo* VoiceInfo = GetPlayInfo(ObjIdent);

	if (mm::String::Contains(VoiceName.GetName(), "51740101")
		or mm::String::Contains(VoiceName.GetName(), "51740102")
		or mm::String::Contains(VoiceName.GetName(), "51740103"))
	{
		ObjIdent = GfObjIdent();
		VoiceInfo = nullptr;
	}

	if (VoiceInfo)
	{
		if (InPriority < VoiceInfo->GetPlayPriority())
		{
			return GfVoiceHandle();
		}
	}
	else if (This->FreeVoiceInfos.IsEmpty())
	{
		VoiceInfo = GetInfoLowestPrio();

		if (not VoiceInfo or InPriority < VoiceInfo->GetPlayPriority())
		{
			return GfVoiceHandle();
		}

		if (VoiceInfo->IsJobPending())
		{
			return GfVoiceHandle();
		}
	}
	else
	{
		VoiceInfo = This->FreeVoiceInfos.PopFront();

		This->PlayVoiceInfos.Add(VoiceInfo);
	}

	GfVoiceHandle VoiceHandle;

	VoiceHandle.Counter = This->HandleCounter.Next();

	if (ObjIdent)
	{
		VoiceInfo->AddStop(InPriority);
		VoiceInfo->AddWaitStop();
	}

	VoiceInfo->AddPlay(VoiceHandle, ObjIdent, VoiceName, InPriority);

	if (bInParty)
	{
		VoiceInfo->SetParty();
	}

	return VoiceHandle;
}

GfVoiceHandle GfGameVoice::PlayNarrationVoice(const char* InName)
{
	GfVoiceName VoiceName(InName);

	if (This->FreeVoiceInfos.IsEmpty())
	{
		return GfVoiceHandle();
	}

	GfVoiceInfo* VoiceInfo = This->FreeVoiceInfos.PopFront();

	This->PlayVoiceInfos.Add(VoiceInfo);

	GfVoiceHandle VoiceHandle;

	VoiceHandle.Counter = This->HandleCounter.Next();

	mm::Str16 CharPath;

	VoiceName.GetCharPath(CharPath);

	mm::Str256 VoicePath = mm::Str256::Format("/stream/voice/%s/%s%s.wav", fw::Language::GetVoiceFolder(), CharPath, VoiceName.GetName());

	GfSoundHandle SoundHandle = GfSoundManager::PlayVoice(VoicePath, 1.0f, false, fw::SoundCategory_NarratorVoice);

	VoiceInfo->AddPlay(VoiceHandle, SoundHandle, GfObjIdent(GfObjType_Driver, -1), VoiceName, 5);

	return VoiceHandle;
}

void GfGameVoice::StopVoice(GfVoiceHandle InVoiceHandle)
{
	if (GfVoiceInfo* VoiceInfo = GetPlayInfo(InVoiceHandle))
	{
		VoiceInfo->AddStop(0);
	}
}

void GfGameVoice::StopVoice(GfSmallComHandle InCommandHandle)
{
	GfSmallComFieldVoice::Stop(InCommandHandle);
}

void GfGameVoice::StopAllVoice()
{
	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		VoiceInfo->AddStop(0);
	}
}

GfGameVoiceResult GfGameVoice::GetResult(GfVoiceHandle InVoiceHandle)
{
	for (const GfGameVoiceResultInfo& ResultInfo : This->Results)
	{
		if (ResultInfo.VoiceHandle == InVoiceHandle)
		{
			return ResultInfo.Result;
		}
	}

	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (VoiceInfo->IsEnableVoiceHandle(InVoiceHandle))
		{
			return GfGameVoiceResult_Play;
		}
	}

	return GfGameVoiceResult_Stop;
}

GfGameVoiceResult GfGameVoice::GetResult(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return GfGameVoiceResult_None;
	}

	if (GfVoiceInfo* VoiceInfo = GetPlayInfo(GfObjIdent(InObjHandle)))
	{
		if (VoiceInfo->IsClear())
		{
			return GfGameVoiceResult_Clear;
		}

		return GetResult(VoiceInfo->GetPlayVoiceHandle());
	}

	for (const GfGameVoiceResultInfo& ResultInfo : This->Results)
	{
		if (ResultInfo.ObjIdent.ObjHandle == InObjHandle)
		{
			return ResultInfo.Result;
		}
	}

	return GfGameVoiceResult_None;
}

GfVoiceInfo* GfGameVoice::GetPlayInfo(GfVoiceHandle InVoiceHandle)
{
	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (VoiceInfo->GetPlayVoiceHandle() == InVoiceHandle)
		{
			return VoiceInfo;
		}
	}

	return nullptr;
}

GfVoiceInfo* GfGameVoice::GetPlayInfo(const GfObjIdent& InObjIdent)
{
	if (not InObjIdent)
	{
		return nullptr;
	}

	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (VoiceInfo->GetPlayObjIdent() == InObjIdent)
		{
			return VoiceInfo;
		}
	}

	return nullptr;
}

GfVoiceInfo* GfGameVoice::GetInfoLowestPrio()
{
	if (This->PlayVoiceInfos.IsEmpty())
	{
		return nullptr;
	}

	GfVoiceInfo* VoiceInfoLowestPrio = nullptr;

	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (not VoiceInfoLowestPrio or VoiceInfo->GetPlayPriority() < VoiceInfoLowestPrio->GetPlayPriority())
		{
			VoiceInfoLowestPrio = VoiceInfo;
		}
	}

	return VoiceInfoLowestPrio;
}

bool GfGameVoice::IsPlayVoice(GfObjHandle InObjHandle)
{
	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (VoiceInfo->IsSoundValid())
		{
			const GfObjIdent& ObjIdent = VoiceInfo->GetPlayObjIdent();

			if (ObjIdent.ObjHandle)
			{
				if (ObjIdent.ObjHandle == InObjHandle)
				{
					return true;
				}
			}
			else
			{
				if (ObjIdent.ObjType == GfObjUtil::GetType(InObjHandle) and ObjIdent.ObjId == GfObjUtil::GetId(InObjHandle))
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfGameVoice::IsPlayVoiceParty()
{
	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (VoiceInfo->IsSoundValid())
		{
			const GfObjIdent& ObjIdent = VoiceInfo->GetPlayObjIdent();
			GfObjType ObjType;

			if (ObjIdent.ObjHandle)
			{
				ObjType = GfObjUtil::GetType(ObjIdent.ObjHandle);
			}
			else
			{
				ObjType = ObjIdent.ObjType;
			}

			if (mm::OneOf(ObjType, GfObjType_Driver, GfObjType_Blade))
			{
				return true;
			}
		}
	}

	return false;
}

bool GfGameVoice::IsPlayVoiceEnemy()
{
	for (GfVoiceInfo* VoiceInfo : This->PlayVoiceInfos)
	{
		if (mm::Math::IsWithin(VoiceInfo->GetName().GetCharId(), 101, 159))
		{
			return true;
		}
	}

	return false;
}

GfGameVoice::GfGameVoice()
{
	while (not FreeVoiceInfos.IsFull())
	{
		FreeVoiceInfos.Add(mm::New<GfVoiceInfo>(MM_TAG_ALLOC(GfMem_Program)));
	}
}

GfGameVoice::~GfGameVoice()
{
	while (not FreeVoiceInfos.IsFull())
	{
		GfSleepTicks();
	}

	for (GfVoiceInfo* VoiceInfo : FreeVoiceInfos)
	{
		mm::Delete(GfMem_Program, VoiceInfo);
	}

	FreeVoiceInfos.Clear();
}
