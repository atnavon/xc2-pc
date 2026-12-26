#include "GfComBehaviorExtra.h"

#include "GfComAsm.h"
#include "GfMessage.h"
#include "GfObj.h"

#include "fw/Message.h"

GfComBehaviorExtra::GfComBehaviorExtra()
{
	AsmCommands.Initialize(GfMem_Program);
}

GfComBehaviorExtra::~GfComBehaviorExtra()
{
}

void GfComBehaviorExtra::Update(const fw::UpdateInfo& InUpdateInfo)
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

bool GfComBehaviorExtra::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyExtraEvent::MessageId:
			ProcMsgPcFieldNotifyExtraEvent(InSender, InMsg.As<GfMsgPcFieldNotifyExtraEvent>());
			return true;
		case GfMsgObjNotifyAsmCallback::MessageId:
			ProcMsgObjNotifyAsmCallback(InSender, InMsg.As<GfMsgObjNotifyAsmCallback>());
			return true;
	}

	return false;
}

void GfComBehaviorExtra::Setup()
{
}

void GfComBehaviorExtra::ProcMsgPcFieldNotifyExtraEvent(fw::MessageObj* InSender, GfMsgPcFieldNotifyExtraEvent& InMsg)
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->ExecCommand("C_schedule_00_00");
	}
}

void GfComBehaviorExtra::ProcMsgObjNotifyAsmCallback(fw::MessageObj* InSender, GfMsgObjNotifyAsmCallback& InMsg)
{
	if (GetObj()->GetAsmComponent())
	{
		if (mm::String::Equals(InMsg.Notify->Name, GF_ASM_NOTIFY_NAME_ATTACHMENT_TRANSFER))
		{
			if (InMsg.Notify->DataType == anm::AsmNotifyDataType_String)
			{
				AsmCommands.Add(InMsg.Notify->Data.String);
			}
		}
	}
}
