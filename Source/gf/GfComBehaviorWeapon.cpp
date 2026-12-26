#include "GfComBehaviorWeapon.h"

#include "GfComAsm.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfSmallComObjAlpha.h"

GfComBehaviorWeapon::GfComBehaviorWeapon()
{
	AsmCommands.Initialize(GfMem_Program);
}

GfComBehaviorWeapon::~GfComBehaviorWeapon()
{
}

bool GfComBehaviorWeapon::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjNotifyAsmCallback::MessageId:
			ProcMsgObjNotifyAsmCallback(InSender, InMsg.As<GfMsgObjNotifyAsmCallback>());
			return true;
		case GfMsgObjChangeWeapon::MessageId:
			ProcMsgObjChangeWeapon(InSender, InMsg.As<GfMsgObjChangeWeapon>());
			return true;
	}

	return false;
}

void GfComBehaviorWeapon::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		for (const char* AsmCommand : AsmCommands)
		{
			AsmComponent->ExecCommand(AsmCommand);
		}

		AsmCommands.Clear();
	}
}

void GfComBehaviorWeapon::ProcMsgObjNotifyAsmCallback(fw::MessageObj* InSender, GfMsgObjNotifyAsmCallback& InMsg)
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		if (mm::String::Equals(InMsg.Notify->Name, GF_ASM_NOTIFY_NAME_WEAPON_TRANSFORM))
		{
			if (InMsg.Notify->DataType == anm::AsmNotifyDataType_String)
			{
				AsmCommands.Add(InMsg.Notify->Data.String);
			}
		}
		else if (mm::String::Equals(InMsg.Notify->Name, GF_ASM_NOTIFY_NAME_BATTLE_START_END))
		{
			if (InMsg.Notify->DataType == anm::AsmNotifyDataType_String)
			{
				GfObjFadeParams FadeParams;

				if (GfObjUtil::ParseFadeParams(InMsg.Notify->Data.String, FadeParams))
				{
					float InvFPS;

					AsmComponent->GetClipInvFPS(AsmComponent->GetState(), 0, InvFPS);

					GfSmallComObjAlpha::Create(GetObjHandle(), FadeParams.FrameCount * InvFPS, FadeParams.bOut ? 0.0f : 1.0f);
				}
			}
		}
	}
}

void GfComBehaviorWeapon::ProcMsgObjChangeWeapon(fw::MessageObj* InSender, GfMsgObjChangeWeapon& InMsg)
{
	mm::Str32 State;

	State.Append("S_");

	if (const char* MotionResource = GfObjUtil::GetMotionResourceName(InMsg.MountObjHandle))
	{
		State.Append(MotionResource + 3);
		State.Append("_");
	}

	if (mm::OneOf(InMsg.MountType, GfObjMountType_Out, GfObjMountType_Blade))
	{
		State.Append("btidle");
	}
	else
	{
		State.Append("idle");
	}

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetState(State);
	}
}
