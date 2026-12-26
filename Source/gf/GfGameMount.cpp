#include "GfGameMount.h"

#include "GfAppend.h"
#include "GfAppendHandles.h"
#include "GfComAsm.h"
#include "GfDataBlade.h"
#include "GfGameObjManager.h"
#include "GfGameUtil.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"

GfGameMount::GfGameMount(GfAppendHandles* InAppendHandles, GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
	: mm::RefObj(GfMem_Program)
{
	AppendHandles = InAppendHandles;
	ObjHandle = InObjHandle;
	MountSlot = InMountSlot;
	PendingMountType = InMountType;
}

GfGameMount::~GfGameMount()
{
	mm::Delete(GfMem_Program, AppendHandles);
}

bool GfGameMount::ExecMount(GfObjMountType InMountType)
{
	uint32 MountObjCount = 0;
	uint32 ValidMountObjCount = 0;

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle MountObjHandle = AppendHandles->GetObjHandle(i))
		{
			MountObjCount++;

			if (GfGameObjManager::IsValidGameObj(MountObjHandle, true))
			{
				ValidMountObjCount++;
			}
			else
			{
				break;
			}
		}
	}

	if (not MountObjCount or ValidMountObjCount != MountObjCount)
	{
		PendingMountType = InMountType;

		return true;
	}

	UpdateWeaponOwner(InMountType);

	switch (InMountType)
	{
		case GfObjMountType_None:
		{
			Detach();

			MountType = GfObjMountType_None;

			return true;
		}
		case GfObjMountType_Out:
		case GfObjMountType_In:
		{
			Detach();
			Attach(InMountType, ObjHandle);

			MountType = InMountType;

			return true;
		}
	}

	return false;
}

bool GfGameMount::UpdateWeaponOwner(GfObjMountType InMountType)
{
	switch (InMountType)
	{
		case GfObjMountType_None:
		case GfObjMountType_Out:
		case GfObjMountType_In:
		{
			SetWeaponOwner(GetObjHandle(GfObjMountType_In));

			return true;
		}
	}

	return false;
}

GfObjHandle GfGameMount::GetObjHandle(GfObjMountType InMountType)
{
	switch (InMountType)
	{
		case GfObjMountType_Out:
		case GfObjMountType_In:
		{
			return ObjHandle;
		}
	}

	return GfObjHandle();
}

GfAppendInfo* GfGameMount::GetAppendInfo()
{
	return GfObjUtil::GetAppendInfo(ObjHandle, MountSlot);
}

static void SetWeaponIdleState(GfAppendHandles* InAppendHandles)
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle ObjHandle = InAppendHandles->GetObjHandle(i))
		{
			if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
			{
				if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
				{
					GfObjAcc OwnerObjAcc(GfGameUtil::GetWeaponOwner(ObjHandle));
					mm::Str32 AsmState = GfGameUtil::MakeWeaponStateIdle(OwnerObjAcc.GetHandle(), OwnerObjAcc.IsBattle());

					AsmComponent->SetState(AsmState);
				}
			}
		}
	}
}

void GfGameMount::Attach(GfObjMountType InMountType, GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	GfAppendInfo* AppendInfo = GetAppendInfo();

	if (AppendInfo and AppendInfo->GetAppendCount(true) > 0)
	{
		bool bDriverMount = mm::OneOf(InMountType, GfObjMountType_Out, GfObjMountType_In);

		AppendInfo->SetAlternate(not bDriverMount);

		AppendHandles->SetAlternate(not bDriverMount);

		GfMountManager::SetMountAlpha(InObjHandle, MountSlot, 0.0f);

		SetWeaponIdleState(AppendHandles);

		AppendInfo->SetAlternate(bDriverMount);

		AppendHandles->SetAlternate(bDriverMount);

		GfMountManager::SetMountAlpha(InObjHandle, MountSlot, 1.0f);

		SetWeaponIdleState(AppendHandles);
	}

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle MountObjHandle = AppendHandles->GetObjHandle(i))
		{
			GfObjAcc MountObjAcc(MountObjHandle);

			if (MountObjAcc.IsValidModel())
			{
				if (GfObjUtil::IsUpdate(InObjHandle) and not GfObjUtil::GetParentHandle(MountObjHandle))
				{
					if (GfAppend* Append = GfObjUtil::GetAppend(MountObjHandle, MountSlot))
					{
						GfObjUtil::MountToBone(MountObjHandle, InObjHandle, Append->GetBoneName(InMountType));
					}
				}
			}
		}
	}

	if (InMountType == GfObjMountType_Blade)
	{
		GfObjAcc ObjAcc(InObjHandle);

		if (ObjAcc.GetType() == GfObjType_Blade)
		{
			SetScale(GfDataBlade::GetWeaponScale(ObjAcc.GetBladeId()));
		}
	}
}

void GfGameMount::Detach()
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle MountObjHandle = AppendHandles->GetObjHandle(i))
		{
			GfObjUtil::UnmountFromBone(MountObjHandle);
		}
	}

	bPendingAttach = false;

	SetScale(1.0f);
}

void GfGameMount::ResetMountType()
{
	MountType = GfObjMountType_INVALID;
	bPendingAttach = true;
}

void GfGameMount::SetMountType(GfObjMountType InMountType)
{
	MountType = InMountType;
}

void GfGameMount::SetWeaponOwner(GfObjHandle InOwnerObjHandle)
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle MountObjHandle = AppendHandles->GetObjHandle(i))
		{
			GfObjUtil::SetOwner(MountObjHandle, InOwnerObjHandle);
		}
	}
}

void GfGameMount::SetScale(float InScale)
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle MountObjHandle = AppendHandles->GetObjHandle(i))
		{
			GfObjSetup* MountObjSetup = GfObjUtil::GetSetup(MountObjHandle);
			float MountObjScale = 1.0f;

			if (GfAppend* Append = GfObjUtil::GetAppend(MountObjHandle, MountSlot))
			{
				MountObjScale = MountObjSetup->Scale.X * Append->GetScale();
			}

			GfObjAcc MountObjAcc(MountObjHandle);

			MountObjAcc.SetModelScale(MountObjScale * InScale);
		}
	}
}

void GfGameMount::SetPendingAttach()
{
	bPendingAttach = true;
}

GfAppendHandles* GfGameMount::GetAppendHandles() const
{
	return AppendHandles;
}

GfObjMountSlot GfGameMount::GetMountSlot() const
{
	return MountSlot;
}

GfObjMountType GfGameMount::GetMountType() const
{
	return MountType;
}

GfObjMountType GfGameMount::GetPendingMountType() const
{
	return PendingMountType;
}

bool GfGameMount::IsPendingAttach() const
{
	return bPendingAttach;
}
