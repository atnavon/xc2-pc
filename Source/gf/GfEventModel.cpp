#include "GfEventModel.h"

#include "GfAnimCommon.h"
#include "GfAppendHandles.h"
#include "GfComAsm.h"
#include "GfComEventAnim.h"
#include "GfComTransform.h"
#include "GfEventModelBlade.h"
#include "GfEventModelDriver.h"
#include "GfEventModelWeapon.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameState.h"
#include "GfManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjUtil.h"

#include "event/Manager.h"

GfObjLayer GfEventModel::ChangeLayerUI(GfObjLayer InLayer)
{
	switch (InLayer)
	{
		case GfObjLayer_Event1:
			return GfObjLayer_UI1;
		case GfObjLayer_Event2:
			return GfObjLayer_UI2;
		case GfObjLayer_Event3:
			return GfObjLayer_UI3;
	}

	return InLayer;
}

GfEventModel::GfEventModel(GfEventModelType InType, uint32 InObjId)
	: mm::RefObj(GfMem_Program)
{
	Type = InType;
	ObjId = InObjId;

	GfObjManager::AddListener(this, GfObjEventType_All);
}

GfEventModel::~GfEventModel()
{
	Finalize();

	GfObjManager::RemoveListener(this);
}

void GfEventModel::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	switch (InType)
	{
		case GfObjEventType_CreateEnd:
		{
			for (GfEventModel* MountedModel : MountedModels)
			{
				ExecMount(MountedModel);
			}

			if (MountedToModel)
			{
				MountedToModel->ExecMount(this);
			}

			break;
		}
		case GfObjEventType_DestroyBegin:
		{
			for (GfEventModel* MountedModel : MountedModels)
			{
				ExecUnmount(MountedModel);
			}

			if (MountedToModel)
			{
				MountedToModel->ExecUnmount(this);
			}

			break;
		}
	}
}

void GfEventModel::Update(const fw::UpdateInfo& InUpdateInfo)
{
}

void GfEventModel::SetWeaponBattleCommand()
{
}

void GfEventModel::SetWeaponFieldCommand()
{
}

void GfEventModel::SetWeaponBattleState()
{
}

void GfEventModel::SetWeaponFieldState()
{
}

void GfEventModel::SetWeaponBattleMount()
{
}

void GfEventModel::SetWeaponFieldMount()
{
}

void GfEventModel::SetDispWeapon(bool bInDisp)
{
}

void GfEventModel::SetDispWeapon(uint8 InHand, bool bInDisp)
{
}

void GfEventModel::PlayWeaponAnim(uint8 InHand, const char* InName)
{
}

GfObjHandle GfEventModel::GetWeaponObjHandle(uint8 InHand)
{
	return GfObjHandle();
}

void GfEventModel::Finalize()
{
	GfGameEvent::RemoveEventModel(this);

	while (not MountedModels.IsEmpty())
	{
		MountedModels.GetHead()->ResetMount();
	}

	MM_ASSERT(not MountedToModel);

	GfObjUtil::Destroy(ObjHandle);

	ObjHandle = GfObjHandle();
}

void GfEventModel::SetMount(GfEventModel* InMountToModel, const char* InMountToBoneName, const mm::Vec3& InPosition, const mm::Vec3& InRotation)
{
	if (MountedToModel)
	{
		return;
	}

	if (InMountToModel->MountedModels.Contains(this))
	{
		return;
	}

	InMountToModel->MountedModels.Add(this);

	AddRef();

	MountedToModel = InMountToModel;
	MountedToBoneName = InMountToBoneName;

	InMountToModel->ExecMount(this, InPosition, InRotation);
}

void GfEventModel::ResetMount()
{
	if (not MountedToModel)
	{
		return;
	}

	MountedToModel->ExecUnmount(this);
	MountedToModel->MountedModels.Remove(this);

	MountedToModel = nullptr;
	MountedToBoneName.Clear();

	Release();
}

void GfEventModel::ExecMount(GfEventModel* InModel)
{
	if (GfObjUtil::GetParentHandle(InModel->ObjHandle) == ObjHandle)
	{
		return;
	}

	if (InModel->IsBusy())
	{
		return;
	}

	if (mm::String::Equals(InModel->MountedToBoneName, "MT_met"))
	{
		GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Extra, GfObjMountType_None);
	}

	GfObjUtil::MountToBone(InModel->ObjHandle, ObjHandle, InModel->MountedToBoneName);
}

void GfEventModel::ExecMount(GfEventModel* InModel, const mm::Vec3& InPosition, const mm::Vec3& InRotation)
{
	GfObjAcc MountToObjAcc(InModel->ObjHandle);

	if (GfComTransform* TransformComponent = MountToObjAcc.GetObj()->GetTransformComponent())
	{
		TransformComponent->SetPosition(InPosition);
		TransformComponent->SetRotation(mm::Quat::YawPitchRoll(InRotation));
		TransformComponent->SyncFrame();

		ExecMount(InModel);
	}
}

void GfEventModel::ExecUnmount(GfEventModel* InModel)
{
	if (GfObjUtil::GetParentHandle(InModel->ObjHandle) != ObjHandle)
	{
		return;
	}

	GfObjUtil::UnmountFromBone(InModel->ObjHandle);
}

void GfEventModel::SetAnimState(const char* InState)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
		{
			EventAnimComponent->SetState(InState);
		}
	}
}

void GfEventModel::SetWeaponAnimState(const char* InState)
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			if (GfObjHandle AppendObjHandle = AppendHandles->GetObjHandle(i))
			{
				if (GfObj* AppendObj = GfObjUtil::GetObj(AppendObjHandle))
				{
					if (GfComAsm* AsmComponent = AppendObj->GetAsmComponent())
					{
						AsmComponent->SetState(InState);
					}
				}
			}
		}
	}
}

void GfEventModel::ExecAnimCommand(const char* InCommand)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
		{
			EventAnimComponent->ExecCommand(InCommand);
		}
	}
}

void GfEventModel::ExecWeaponAnimCommand(const char* InCommand)
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			if (GfObjHandle AppendObjHandle = AppendHandles->GetObjHandle(i))
			{
				if (GfObj* AppendObj = GfObjUtil::GetObj(AppendObjHandle))
				{
					if (GfComAsm* AsmComponent = AppendObj->GetAsmComponent())
					{
						AsmComponent->ExecCommand(InCommand);
					}
				}
			}
		}
	}
}

void GfEventModel::ExecAnimCommand(const char* InCommand, const char* InExpectedState)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
		{
			EventAnimComponent->ExecCommand(InCommand);

			const char* State = EventAnimComponent->GetState();

			if (not State)
			{
				State = "";
			}

			if (not mm::String::Equals(State, InExpectedState))
			{
				EventAnimComponent->SetState(InExpectedState);
			}
		}
	}
}

bool GfEventModel::IsAnimEnd()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
		{
			return EventAnimComponent->IsEnd(GfAnimLayer_Main);
		}
	}

	return true;
}

bool GfEventModel::IsChangeLayerUI()
{
	if (GfManager::IsExecModeTheater())
	{
		if (event::Manager::Get().GetBladeCreateId())
		{
			return true;
		}
	}
	else if (GfGameManager::IsFullscreenMenu() and GfGameManager::IsInnerState(GfGameStateType_Menu))
	{
		return true;
	}

	return false;
}

GfEventModelType GfEventModel::GetType() const
{
	return Type;
}

GfObjHandle GfEventModel::GetObjHandle() const
{
	return ObjHandle;
}

bool GfEventModel::IsBusy() const
{
	if (not ObjHandle)
	{
		return false;
	}

	for (uint32 i = 0; i < GfObjMountSlot_COUNT; ++i)
	{
		if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot(i)))
		{
			for (uint32 j = 0; j < GF_APPEND_MAX; ++j)
			{
				if (GfObjHandle AppendObjHandle = AppendHandles->GetObjHandle(j))
				{
					if (GfObjUtil::GetObj(AppendObjHandle))
					{
						if (not GfGameObjManager::IsValidGameObj(AppendObjHandle, true))
						{
							return true;
						}
					}
				}
			}
		}
	}

	if (not GfGameObjManager::IsValidGameObj(ObjHandle, true))
	{
		return true;
	}

	return false;
}

GfEventModelDriver* GfEventModel::AsDriver()
{
	if (Type != GfEventModelType_Driver)
	{
		return nullptr;
	}

	return mm::BaseCast<GfEventModelDriver>(this);
}

GfEventModelBlade* GfEventModel::AsBlade()
{
	if (Type != GfEventModelType_Blade)
	{
		return nullptr;
	}

	return mm::BaseCast<GfEventModelBlade>(this);
}

GfEventModelWeapon* GfEventModel::AsWeapon()
{
	if (Type != GfEventModelType_Weapon)
	{
		return nullptr;
	}

	return mm::BaseCast<GfEventModelWeapon>(this);
}
