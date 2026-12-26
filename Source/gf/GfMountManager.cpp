#include "GfMountManager.h"

#include "GfAppendHandles.h"
#include "GfGameMount.h"
#include "GfGameMountBlade.h"
#include "GfObjManager.h"
#include "GfObjUtil.h"

void GfMountManager::Event_GameObjEnter(GfObjHandle InObjHandle)
{
	ExecAttachMount(InObjHandle, GfObjMountSlot_Weapon);
	ExecAttachMount(InObjHandle, GfObjMountSlot_Extra);
	ExecAttachMount(InObjHandle, GfObjMountSlot_Belonging);
	ExecAttachMount(InObjHandle, GfObjMountSlot_TrinityWeapon);
}

void GfMountManager::Event_GameObjLeave(GfObjHandle InObjHandle)
{
}

GfMountHandle GfMountManager::CreateMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
{
	return CreateMount(InObjHandle, GfObjHandle(), InMountSlot, InMountType);
}

GfMountHandle GfMountManager::CreateMount(GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
{
	GfAppendHandles* AppendHandles = mm::New<GfAppendHandles>(MM_TAG_ALLOC(GfMem_Program));
	GfGameMount* Mount;

	if (InMountSlot == GfObjMountSlot_Extra)
	{
		Mount = mm::New<GfGameMount>(MM_TAG_ALLOC(GfMem_Program), AppendHandles, InObjHandle, InMountSlot, InMountType);
	}
	else
	{
		Mount = mm::New<GfGameMountBlade>(MM_TAG_ALLOC(GfMem_Program), AppendHandles, InObjHandle, InBladeObjHandle, InMountSlot, InMountType);
	}

	GfMountInfo& MountInfo = This->MountInfos.Add();

	MountInfo.Mount = Mount;
	MountInfo.Handle.Counter = This->HandleCounter.Next();

	return MountInfo.Handle;
}

void GfMountManager::AddMountHandle(GfObjHandle InObjHandle, GfMountHandle InMountHandle)
{
	if (not InMountHandle)
	{
		return;
	}

	if (not InObjHandle)
	{
		return;
	}

	if (GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle))
	{
		GfGameMount* Mount = GetMount(InMountHandle);

		Mount->AddRef();

		ObjInfo->Mounts[Mount->GetMountSlot()].MountHandle = InMountHandle;
	}
}

void GfMountManager::RemoveMountHandle(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	GfObjInfo* ObjInfo = GfObjManager::GetObjInfo(InObjHandle);

	if (not ObjInfo)
	{
		return;
	}

	GfMountHandle MountHandle = ObjInfo->Mounts[InMountSlot].MountHandle;

	if (not MountHandle)
	{
		return;
	}

	ObjInfo->Mounts[InMountSlot].MountHandle = GfMountHandle();

	GfGameMount* Mount = GetMount(MountHandle);

	Mount->GetAppendHandles()->RemoveObjHandle(InObjHandle);

	if (Mount->Release() == 1)
	{
		Mount->Release();

		This->MountInfos.RemoveWhere([MountHandle](const GfMountInfo& IterMountInfo)
		{
			return IterMountInfo.Handle == MountHandle;
		});
	}
}

void GfMountManager::ExecMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		Mount->ExecMount(InMountType);
	}
}

void GfMountManager::ExecAttachMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		if (Mount->IsPendingAttach())
		{
			switch (GfObjUtil::GetType(InObjHandle))
			{
				case GfObjType_Driver:
				case GfObjType_Blade:
				case GfObjType_Enemy:
				case GfObjType_DriverWeapon:
				case GfObjType_EnemyWeapon:
				case GfObjType_Belonging:
				case GfObjType_Extra:
				{
					GfObjMountType MountType = Mount->GetMountType();

					if (MountType == GfObjMountType_INVALID)
					{
						MountType = Mount->GetPendingMountType();
					}

					ExecMount(InObjHandle, InMountSlot, MountType);

					break;
				}
			}
		}
	}
}

void GfMountManager::ExecDetachMount(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		GfObjMountType MountType = Mount->GetMountType();

		ExecMount(InObjHandle, InMountSlot, GfObjMountType_None);

		Mount->SetMountType(MountType);
		Mount->SetPendingAttach();
	}
}

void GfMountManager::ResetMountType(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		Mount->ResetMountType();
	}
}

void GfMountManager::SetMountType(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		Mount->SetMountType(InMountType);
	}
}

void GfMountManager::SetMountAlpha(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, float InAlpha)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		Mount->GetAppendHandles()->SetAlpha(InAlpha);
	}
}

GfGameMount* GfMountManager::GetMount(GfMountHandle InHandle)
{
	for (const GfMountInfo& MountInfo : This->MountInfos)
	{
		if (MountInfo.Handle == InHandle)
		{
			return MountInfo.Mount;
		}
	}

	return nullptr;
}

GfObjHandle GfMountManager::GetObjHandle(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		return Mount->GetObjHandle(InMountType);
	}

	return GfObjHandle();
}

GfObjHandle GfMountManager::GetWeaponObjHandle(GfObjHandle InObjHandle, uint8 InHand)
{
	if (GfAppendHandles* AppendHandles = GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon))
	{
		return AppendHandles->GetObjHandle(InHand);
	}

	return GfObjHandle();
}

GfAppendHandles* GfMountManager::GetAppendHandles(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		return Mount->GetAppendHandles();
	}

	return nullptr;
}

GfObjMountType GfMountManager::GetMountType(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		return Mount->GetMountType();
	}

	return GfObjMountType_INVALID;
}

void GfMountManager::ReceiveMessage(GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, fw::MessageObj* InSender, fw::Message& InMessage)
{
	if (GfGameMount* Mount = GetMount(GfObjUtil::GetMountHandle(InObjHandle, InMountSlot)))
	{
		Mount->GetAppendHandles()->ReceiveMessage(InSender, InMessage);
	}
}

GfMountManager::GfMountManager()
{
	GfObjManager::AddListener(this, GfObjEventType_All);

	HandleCounter.Reset();
}

GfMountManager::~GfMountManager()
{
	GfObjManager::RemoveListener(this);
}

void GfMountManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	switch (InType)
	{
		case GfObjEventType_DestroyBegin:
		{
			ExecDetachMount(InObjHandle, GfObjMountSlot_Weapon);
			ExecDetachMount(InObjHandle, GfObjMountSlot_Extra);
			ExecDetachMount(InObjHandle, GfObjMountSlot_Belonging);
			ExecDetachMount(InObjHandle, GfObjMountSlot_TrinityWeapon);

			break;
		}
		case GfObjEventType_DestroyEnd:
		{
			RemoveMountHandle(InObjHandle, GfObjMountSlot_Weapon);
			RemoveMountHandle(InObjHandle, GfObjMountSlot_Extra);
			RemoveMountHandle(InObjHandle, GfObjMountSlot_Belonging);
			RemoveMountHandle(InObjHandle, GfObjMountSlot_TrinityWeapon);

			break;
		}
	}
}
