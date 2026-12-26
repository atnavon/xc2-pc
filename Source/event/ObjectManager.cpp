#include "ObjectManager.h"

#include "Chara.h"
#include "Manager.h"
#include "MemoryManager.h"
#include "Object.h"
#include "ObjectList.h"
#include "ObjectPartyList.h"
#include "SkipManager.h"

#include "gf/GfGameEvent.h"

event::ObjectManager::ObjectManager()
{
	PendingSceneName = "default";
}

event::ObjectManager::~ObjectManager()
{
}

void event::ObjectManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		{
			Init();

			break;
		}
		case event::MessageType_SetupScene:
		{
			SetupScene();

			break;
		}
		case event::MessageType_StartScene:
		{
			StartScene();

			break;
		}
		case event::MessageType_StartPage:
		{
			StartPage();

			break;
		}
		case event::MessageType_EndScene:
		{
			EndScene();

			break;
		}
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
		case event::MessageType_Tail:
		{
			Tail();

			break;
		}
	}
}

void event::ObjectManager::Init()
{
	Flags.Clear();
	SceneName = "";
	PendingSceneName = "default";

	event::ObjectPartyList::Get().Init();
}

void event::ObjectManager::SetupScene()
{
	PendingSceneName = event::Manager::Get().GetSceneName();

	UpdateActiveScene();
}

void event::ObjectManager::StartScene()
{
	PendingSceneName = event::Manager::Get().GetSceneName();

	UpdateActiveScene();

	if (ActiveObjectList)
	{
		ActiveObjectList->StartScene();
	}
}

void event::ObjectManager::StartPage()
{
	if (ActiveObjectList)
	{
		ActiveObjectList->StartPage();
	}
}

void event::ObjectManager::EndScene()
{
	if (ActiveObjectList)
	{
		ActiveObjectList->EndScene();
	}
}

void event::ObjectManager::Clear()
{
	for (uint32 i = 0; i < ObjectLists.GetSize(); ++i)
	{
		mm::SafeDelete(event::Mem_System, ObjectLists[i]);
	}

	ObjectLists.Clear();

	Flags.Clear();
	ActiveObjectList = nullptr;
	SceneName = "";
	PendingSceneName = "default";
}

void event::ObjectManager::Update()
{
	if (ActiveObjectList)
	{
		ActiveObjectList->Update();
	}
}

void event::ObjectManager::Tail()
{
	if (ActiveObjectList)
	{
		ActiveObjectList->Tail();
	}
}

void event::ObjectManager::UpdateActiveScene()
{
	if (SceneName.Equals(PendingSceneName))
	{
		return;
	}

	ActiveObjectList = nullptr;

	for (event::ObjectList* ObjectList : ObjectLists)
	{
		if (PendingSceneName.Equals(ObjectList->GetSceneName()))
		{
			ActiveObjectList = ObjectList;

			break;
		}
	}

	if (not ActiveObjectList)
	{
		ActiveObjectList = CreateScene(PendingSceneName);
	}

	if (not ActiveObjectList)
	{
		return;
	}

	SceneName = PendingSceneName;
}

event::ObjectList* event::ObjectManager::CreateScene(const char* InName)
{
	event::ObjectList* ObjectList = mm::New<event::ObjectList>(MM_TAG_ALLOC(event::Mem_System), InName, Flags.Test(event::ObjectManagerFlag_Clone));

	ObjectLists.Add(ObjectList);

	return ObjectList;
}

event::ObjectCamera* event::ObjectManager::CreateCamera(const char* InName, uint32 InViewIndex)
{
	return GetActiveObjectList()->CreateCamera(InName, InViewIndex);
}

event::ObjectCharacter* event::ObjectManager::CreateGameObj(const char* InName, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		return GetActiveObjectList()->CreateGameObj(InName, InGameObjType, InGameObjId, InViewIndex, InBladeId);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateGameObjPartyIn(const char* InName, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		return GetActiveObjectList()->CreateGameObjPartyIn(InName, InGameObjType, InGameObjId, InViewIndex, InBladeId);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateGameObjDriverByWalkId(const char* InName, uint32 InWalkId, uint32 InViewIndex)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		return GetActiveObjectList()->CreateGameObjDriverByWalkId(InName, InWalkId, InViewIndex);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateGameObjDriverByBladeId(const char* InName, uint32 InBladeId, uint32 InViewIndex)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		return GetActiveObjectList()->CreateGameObjDriverByBladeId(InName, InBladeId, InViewIndex);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateGameObjBladeByWalkId(const char* InName, uint32 InWalkId, uint32 InViewIndex)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		return GetActiveObjectList()->CreateGameObjBladeByWalkId(InName, InWalkId, InViewIndex);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateGameObjBladeByDriverId(const char* InName, uint32 InDriverId, uint32 InViewIndex)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		return GetActiveObjectList()->CreateGameObjBladeByDriverId(InName, InDriverId, InViewIndex);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateGameObjTalk(const char* InName)
{
	event::ObjectList* ObjectList = GetActiveObjectList();

	if (event::SkipManager::Get().IsSkipFast())
	{
		return ObjectList->CreateGhost(InName);
	}
	else
	{
		return ObjectList->CreateGameObjTalk(InName);
	}
}

event::ObjectCharacter* event::ObjectManager::CreateModel(const char* InName, const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return GetActiveObjectList()->CreateGhost(InName);
	}
	else
	{
		mm::Str128 Path = InPath;

		GfGameEvent::ReplaceEquipModel(Path);

		return GetActiveObjectList()->CreateModel(InName, Path, InExtraPartsId, InViewIndex);
	}
}

event::ObjectEffect* event::ObjectManager::CreateEffect(const char* InName)
{
	return GetActiveObjectList()->CreateEffect(InName);
}

event::ObjectLight* event::ObjectManager::CreateLight(const char* InName, uint32 InViewIndex)
{
	return GetActiveObjectList()->CreateLight(InName, InViewIndex);
}

void event::ObjectManager::SetActiveObject(event::Object* InObject)
{
	GetActiveObjectList()->SetActiveObject(InObject);
}

void event::ObjectManager::SetActiveObjectPath(const char* InPath)
{
	GetActiveObjectList()->SetActiveObject(InPath);
}

void event::ObjectManager::ListObjectIds(mm::InlineVector<uint32, 256>& OutIds, GfObjType InObjType, bool bInAppend)
{
	if (not ActiveObjectList)
	{
		return;
	}

	ActiveObjectList->ListObjectIds(OutIds, InObjType, bInAppend);
}

event::Object* event::ObjectManager::SearchObjectByName(const char* InName) const
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->SearchObjectByName(InName);
}

event::ObjectCharacter* event::ObjectManager::SearchCharacterByHandle(GfObjHandle InGameObjHandle) const
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->SearchCharacterByHandle(InGameObjHandle);
}

event::ObjectCharacter* event::ObjectManager::SearchCharacterById(GfObjType InGameObjType, uint32 InGameObjId) const
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->SearchCharacterById(InGameObjType, InGameObjId);
}

event::ObjectList* event::ObjectManager::GetActiveObjectList()
{
	UpdateActiveScene();

	return ActiveObjectList;
}

event::Object* event::ObjectManager::GetActiveObject()
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetActiveObject();
}

event::ObjectCamera* event::ObjectManager::GetActiveCamera()
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetActiveCamera();
}

event::ObjectCharacter* event::ObjectManager::GetActiveCharacter()
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetActiveCharacter();
}

event::ObjectEffect* event::ObjectManager::GetActiveEffect()
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetActiveEffect();
}

event::ObjectLight* event::ObjectManager::GetActiveLight()
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetActiveLight();
}

event::ObjectCharacter* event::ObjectManager::GetDefaultCharacter()
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetDefaultCharacter();
}

event::ObjectCamera* event::ObjectManager::GetCamera(uint32 InIndex)
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetCamera(InIndex);
}

event::ObjectCharacter* event::ObjectManager::GetCharacter(uint32 InIndex)
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetCharacter(InIndex);
}

event::ObjectEffect* event::ObjectManager::GetEffect(uint32 InIndex)
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetEffect(InIndex);
}

event::ObjectLight* event::ObjectManager::GetLight(uint32 InIndex)
{
	if (not ActiveObjectList)
	{
		return nullptr;
	}

	return ActiveObjectList->GetLight(InIndex);
}

uint32 event::ObjectManager::GetCameraCount() const
{
	if (not ActiveObjectList)
	{
		return 0;
	}

	return ActiveObjectList->GetCameraCount();
}

uint32 event::ObjectManager::GetCharacterCount() const
{
	if (not ActiveObjectList)
	{
		return 0;
	}

	return ActiveObjectList->GetCharacterCount();
}

uint32 event::ObjectManager::GetEffectCount() const
{
	if (not ActiveObjectList)
	{
		return 0;
	}

	return ActiveObjectList->GetEffectCount();
}

uint32 event::ObjectManager::GetLightCount() const
{
	if (not ActiveObjectList)
	{
		return 0;
	}

	return ActiveObjectList->GetLightCount();
}

void event::ObjectManager::SetCloneMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::ObjectManagerFlag_Clone);
	}
	else
	{
		Flags.Clear(event::ObjectManagerFlag_Clone);
	}
}

void event::ObjectManager::StopEffect()
{
	for (event::ObjectList* ObjectList : ObjectLists)
	{
		ObjectList->StopEffect();
	}
}

bool event::ObjectManager::IsLoading() const
{
	if (not ActiveObjectList)
	{
		return false;
	}

	return ActiveObjectList->IsLoading();
}

bool event::ObjectManager::IsPlayEffect() const
{
	if (not ActiveObjectList)
	{
		return false;
	}

	return ActiveObjectList->IsPlayEffect();
}
