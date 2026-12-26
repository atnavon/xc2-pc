#include "AttachActorCutscene.h"

#include "AttachUtil.h"

#include "fw/Transform.h"

#include "gf/GfObjAcc.h"

event::AttachActorCutscene::AttachActorCutscene(const char* InName)
	: event::AttachActor(InName)
{
}

event::AttachActorCutscene::~AttachActorCutscene()
{
	while (not EffectCasterInfos.IsEmpty())
	{
		event::AttachActorCutscene::SetEffectCaster(false, EffectCasterInfos[0]->EffectHandle);
	}

	while (not EffectMountInfos.IsEmpty())
	{
		event::AttachActorCutscene::SetEffectMount(false, EffectMountInfos[0]->EffectHandle, nullptr, mm::Vec3::Zero, false, event::AttachType_Pos);
	}
}

void event::AttachActorCutscene::SetGameObjHandle(GfObjHandle InGameObjHandle)
{
	for (event::AttachActorEffectCasterInfo* EffectCasterInfo : EffectCasterInfos)
	{
		event::AttachUtil::SetEffectCaster(false, GameObjHandle, EffectCasterInfo->EffectHandle);
	}

	for (event::AttachActorEffectMountInfo* EffectMountInfo : EffectMountInfos)
	{
		event::AttachUtil::SetEffectMount(false, GameObjHandle, EffectMountInfo->EffectHandle, nullptr, mm::Vec3::Zero, false, event::AttachType_Pos);
	}

	event::AttachActor::SetGameObjHandle(InGameObjHandle);

	for (event::AttachActorEffectCasterInfo* EffectCasterInfo : EffectCasterInfos)
	{
		event::AttachUtil::SetEffectCaster(true, GameObjHandle, EffectCasterInfo->EffectHandle);
	}

	for (event::AttachActorEffectMountInfo* EffectMountInfo : EffectMountInfos)
	{
		event::AttachUtil::SetEffectMount(true, GameObjHandle, EffectMountInfo->EffectHandle, EffectMountInfo->Name, EffectMountInfo->Offset, EffectMountInfo->bBone, EffectMountInfo->AttachType);
	}
}

void event::AttachActorCutscene::SetEffectCaster(bool bInEnable, fw::EffectHandle InEffectHandle)
{
	if (bInEnable)
	{
		event::AttachActorEffectCasterInfo* EffectCasterInfo = mm::New<event::AttachActorEffectCasterInfo>(MM_TAG_ALLOC(event::Mem_System));

		EffectCasterInfo->EffectHandle = InEffectHandle;

		event::AttachUtil::SetEffectCaster(bInEnable, GameObjHandle, InEffectHandle);

		EffectCasterInfos.Add(EffectCasterInfo);
	}
	else
	{
		for (auto Iter = EffectCasterInfos.Iter(); Iter; ++Iter)
		{
			event::AttachActorEffectCasterInfo* EffectCasterInfo = *Iter;

			if (EffectCasterInfo->EffectHandle == InEffectHandle)
			{
				Iter.RemoveCurrent();

				event::AttachUtil::SetEffectCaster(bInEnable, GameObjHandle, InEffectHandle);

				mm::Delete(event::Mem_System, EffectCasterInfo);

				break;
			}
		}
	}
}

void event::AttachActorCutscene::SetEffectMount(bool bInEnable, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType)
{
	if (bInEnable)
	{
		event::AttachActorEffectMountInfo* EffectMountInfo = mm::New<event::AttachActorEffectMountInfo>(MM_TAG_ALLOC(event::Mem_System));

		EffectMountInfo->EffectHandle = InEffectHandle;
		EffectMountInfo->Name = InName;
		EffectMountInfo->Offset = InOffset;
		EffectMountInfo->bBone = bInBone;
		EffectMountInfo->AttachType = InAttachType;

		event::AttachUtil::SetEffectMount(bInEnable, GameObjHandle, InEffectHandle, InName, InOffset, bInBone, InAttachType);

		EffectMountInfos.Add(EffectMountInfo);
	}
	else
	{
		for (auto Iter = EffectMountInfos.Iter(); Iter; ++Iter)
		{
			event::AttachActorEffectMountInfo* EffectMountInfo = *Iter;

			if (EffectMountInfo->EffectHandle == InEffectHandle)
			{
				Iter.RemoveCurrent();

				event::AttachUtil::SetEffectMount(bInEnable, GameObjHandle, InEffectHandle, InName, InOffset, bInBone, InAttachType);

				mm::Delete(event::Mem_System, EffectMountInfo);

				break;
			}
		}
	}
}
