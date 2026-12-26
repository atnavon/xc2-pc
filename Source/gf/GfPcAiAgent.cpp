#include "GfPcAiAgent.h"

#include "GfComPropertyPc.h"

GfPcAiAgent::GfPcAiAgent()
{
}

GfPcAiAgent::~GfPcAiAgent()
{
}

void GfPcAiAgent::Setup(GfComPropertyPc* InPropertyComponent)
{
	if (InPropertyComponent->GetFormationIndex() != NO_INDEX)
	{
		Field.Setup(InPropertyComponent);
	}

	Battle.Setup(InPropertyComponent);
}

void GfPcAiAgent::Cleanup(GfComPropertyPc* InPropertyComponent)
{
	Battle.Cleanup(InPropertyComponent);

	if (InPropertyComponent->GetFormationIndex() != NO_INDEX)
	{
		Field.Cleanup(InPropertyComponent);
	}
}

void GfPcAiAgent::Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (InPropertyComponent->GetFormationIndex() != NO_INDEX)
	{
		if (TestFieldAi())
		{
			Field.Update(InPropertyComponent, InUpdateInfo);
		}
	}

	if (TestBattleAi())
	{
		Battle.Update(InPropertyComponent, InUpdateInfo);
	}
}

bool GfPcAiAgent::TestFieldAi() const
{
	return Flags.Test(GfPcAiAgentFlag_Field);
}

void GfPcAiAgent::SetFieldAi(GfComPropertyPc* InPropertyComponent, bool bInEnable)
{
	if (bInEnable != TestFieldAi())
	{
		if (bInEnable)
		{
			Flags.Set(GfPcAiAgentFlag_Field);
			Field.Activate(InPropertyComponent);
		}
		else
		{
			Flags.Clear(GfPcAiAgentFlag_Field);
			Field.Deactivate(InPropertyComponent);
		}
	}
}

bool GfPcAiAgent::TestBattleAi() const
{
	return Flags.Test(GfPcAiAgentFlag_Battle);
}

void GfPcAiAgent::SetBattleAi(GfComPropertyPc* InPropertyComponent, bool bInEnable)
{
	if (bInEnable != TestBattleAi())
	{
		if (bInEnable)
		{
			Flags.Set(GfPcAiAgentFlag_Battle);
			Battle.Activate(InPropertyComponent);
		}
		else
		{
			Flags.Clear(GfPcAiAgentFlag_Battle);
			Battle.Deactivate(InPropertyComponent);
		}
	}
}

bool GfPcAiAgent::ReceiveMessage(GfComPropertyPc* InPropertyComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	if (TestFieldAi())
	{
		return Field.ReceiveMessage(InPropertyComponent, InSender, InMsg);
	}
	else
	{
		return false;
	}
}

const ai::BehaviorTree* GfPcAiAgent::GetBehaviorTree() const
{
	if (TestFieldAi())
	{
		return &Field.GetBehaviorTree();
	}

	return nullptr;
}

const void* GfPcAiAgent::GetFieldParams(uint32 InIndex) const
{
	return Field.GetParams(InIndex);
}
