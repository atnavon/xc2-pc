#include "GfPcAiAgentBattle.h"

#include "fw/NaviManager.h"

#include "navi/Obj.h"

GfPcAiAgentBattle::GfPcAiAgentBattle()
{
}

GfPcAiAgentBattle::~GfPcAiAgentBattle()
{
}

void GfPcAiAgentBattle::Setup(GfComPropertyPc* InPropertyComponent)
{
	NaviObj = fw::NaviManager::Get().CreateObj();
}

void GfPcAiAgentBattle::Cleanup(GfComPropertyPc* InPropertyComponent)
{
	if (NaviObj)
	{
		if (fw::NaviManager* NaviManager = fw::NaviManager::GetPtr())
		{
			NaviManager->ReleaseObj(NaviObj);
		}

		NaviObj = nullptr;
	}
}

void GfPcAiAgentBattle::Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo)
{
}

void GfPcAiAgentBattle::Activate(GfComPropertyPc* InPropertyComponent)
{
	if (NaviObj)
	{
		NaviObj->SetActive(true);
	}
}

void GfPcAiAgentBattle::Deactivate(GfComPropertyPc* InPropertyComponent)
{
	if (NaviObj)
	{
		NaviObj->SetActive(false);
	}
}
