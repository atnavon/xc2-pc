#include "GfPcAgent.h"

GfPcAgent::GfPcAgent()
{
}

GfPcAgent::~GfPcAgent()
{
}

void GfPcAgent::Setup(GfComPropertyPc* InPropertyComponent)
{
}

void GfPcAgent::Cleanup(GfComPropertyPc* InPropertyComponent)
{
}

bool GfPcAgent::TestFieldAi() const
{
	return false;
}

void GfPcAgent::SetFieldAi(GfComPropertyPc* InPropertyComponent, bool bInEnable)
{
}

bool GfPcAgent::TestBattleAi() const
{
	return false;
}

void GfPcAgent::SetBattleAi(GfComPropertyPc* InPropertyComponent, bool bInEnable)
{
}

bool GfPcAgent::ReceiveMessage(GfComPropertyPc* InPropertyComponent, fw::MessageObj* InSender, fw::Message& InMsg)
{
	return false;
}
