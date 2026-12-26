#include "SceneObjGlobalIBL.h"

#include "DrGlobalIBLManager.h"
#include "DrGlobalIBLPack.h"
#include "DrManager.h"
#include "Scene.h"
#include "SceneObjPool.h"

ml::SceneObjGlobalIBL* ml::SceneObjGlobalIBL::Create(ml::Scene* InScene, const void* InData, uint8 InViewIndex)
{
	if (not InScene->GetObjPool().CanInsert(ml::SceneObjType_GlobalIBL))
	{
		return nullptr;
	}

	ml::SceneObjGlobalIBL* Light = mm::New<ml::SceneObjGlobalIBL>(MM_TAG_ALLOC(InScene->GetMemHandle()), InScene, InData, InViewIndex);

	InScene->GetObjPool().Insert(Light);

	return Light;
}

ml::SceneObjGlobalIBL::SceneObjGlobalIBL(ml::Scene* InScene, const void* InData, uint8 InViewIndex)
	: ml::SceneObj(InScene, ml::SceneObjType_GlobalIBL)
{
	GlobalIBLPack = ml::DrManager::Get().GetGlobalIBLManager(InViewIndex).CreatePack(InData);
	Flags.Set(ml::SceneObjGlobalIBLFlag_Disp);
}

ml::SceneObjGlobalIBL::~SceneObjGlobalIBL()
{
	if (GlobalIBLPack)
	{
		GlobalIBLPack->Release();
	}
}

void ml::SceneObjGlobalIBL::Update()
{
	if (GlobalIBLPack)
	{
		GlobalIBLPack->SetEnabled(IsDisp());
	}
}

void ml::SceneObjGlobalIBL::SetDisp(bool bInEnable)
{
	Flags.Set(ml::SceneObjGlobalIBLFlag_Disp, bInEnable);
}

bool ml::SceneObjGlobalIBL::IsDisp() const
{
	return Flags.Test(ml::SceneObjGlobalIBLFlag_Disp);
}
