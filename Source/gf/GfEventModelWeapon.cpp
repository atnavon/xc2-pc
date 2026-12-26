#include "GfEventModelWeapon.h"

#include "GfComAsm.h"
#include "GfComPackAnim.h"
#include "GfGameUtil.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"

GfEventModelWeapon* GfEventModelWeapon::Create(GfObjParamsWeapon& InParams)
{
	return mm::New<GfEventModelWeapon>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelWeapon::GfEventModelWeapon(GfObjParamsWeapon& InParams)
	: GfEventModel(GfEventModelType_Weapon, InParams.Id)
{
	DriverId = InParams.DriverId;

	if (IsChangeLayerUI())
	{
		InParams.Layer = ChangeLayerUI(InParams.Layer);
	}

	AppendHandles = *GfObjFactory::CreateDriverWeapon(InParams);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle AppendObjHandle = AppendHandles.GetObjHandle(i))
		{
			ObjHandle = AppendObjHandle;

			break;
		}
	}
}

GfEventModelWeapon::~GfEventModelWeapon()
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		GfObjUtil::Destroy(AppendHandles.GetObjHandle(i));
	}
}

void GfEventModelWeapon::SetWeaponBattleCommand()
{
	mm::Str32 BattleCommand = GfGameUtil::MakeWeaponCommandBattle(DriverId, true, false);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle AppendObjHandle = AppendHandles.GetObjHandle(i))
		{
			if (GfObj* AppendObj = GfObjUtil::GetObj(AppendObjHandle))
			{
				if (GfComAsm* AsmComponent = AppendObj->GetAsmComponent())
				{
					AsmComponent->ExecCommand(BattleCommand);
				}
			}
		}
	}
}

void GfEventModelWeapon::SetWeaponFieldCommand()
{
	mm::Str32 FieldCommand = GfGameUtil::MakeWeaponCommandBattle(DriverId, false, false);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle AppendObjHandle = AppendHandles.GetObjHandle(i))
		{
			if (GfObj* AppendObj = GfObjUtil::GetObj(AppendObjHandle))
			{
				if (GfComAsm* AsmComponent = AppendObj->GetAsmComponent())
				{
					AsmComponent->ExecCommand(FieldCommand);
				}
			}
		}
	}
}

void GfEventModelWeapon::SetWeaponBattleState()
{
	mm::Str32 IdleState = GfGameUtil::MakeWeaponStateIdle(DriverId, true);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle AppendObjHandle = AppendHandles.GetObjHandle(i))
		{
			if (GfObj* AppendObj = GfObjUtil::GetObj(AppendObjHandle))
			{
				if (GfComAsm* AsmComponent = AppendObj->GetAsmComponent())
				{
					AsmComponent->SetState(IdleState);
				}
			}
		}
	}
}

void GfEventModelWeapon::SetWeaponFieldState()
{
	mm::Str32 IdleState = GfGameUtil::MakeWeaponStateIdle(DriverId, false);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle AppendObjHandle = AppendHandles.GetObjHandle(i))
		{
			if (GfObj* AppendObj = GfObjUtil::GetObj(AppendObjHandle))
			{
				if (GfComAsm* AsmComponent = AppendObj->GetAsmComponent())
				{
					AsmComponent->SetState(IdleState);
				}
			}
		}
	}
}

void GfEventModelWeapon::SetScale(float InScale)
{
	GfObjAcc GameObjAcc(ObjHandle);

	GameObjAcc.SetModelScale(InScale);
}

void GfEventModelWeapon::PlayAnim(const char* InPath)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComPackAnim* PackAnimComponent = GameObj->GetPackAnimComponent())
		{
			PackAnimComponent->Play(InPath);
		}
	}
}

void GfEventModelWeapon::PlayAnim(const void* InBinData)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComPackAnim* PackAnimComponent = GameObj->GetPackAnimComponent())
		{
			PackAnimComponent->Play(InBinData);
		}
	}
}

void GfEventModelWeapon::SetAnimSpeed(float InSpeed)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComPackAnim* PackAnimComponent = GameObj->GetPackAnimComponent())
		{
			PackAnimComponent->SetSpeed(InSpeed);
		}
	}
}

bool GfEventModelWeapon::IsAnimPlayEnd() const
{
	if (GfObj* GameObj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComPackAnim* PackAnimComponent = GameObj->GetPackAnimComponent())
		{
			return PackAnimComponent->IsPlayEnd();
		}
	}

	return false;
}
