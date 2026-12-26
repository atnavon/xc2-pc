#include "ObjectList.h"

#include "Chara.h"
#include "Manager.h"
#include "ObjectCamera.h"
#include "ObjectCharacter.h"
#include "ObjectEffect.h"
#include "ObjectLight.h"
#include "ObjectPartyList.h"
#include "ObjectTree.h"

#include "gf/GfComTransform.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataNpc.h"
#include "gf/GfGameManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::ObjectList::ObjectList(const char* InSceneName, bool bInClone)
{
	SceneName = InSceneName;

	if (bInClone)
	{
		Flags.Set(event::ObjectListFlag_Clone);
	}

	RootTree = mm::New<event::ObjectTree>(MM_TAG_ALLOC(event::Mem_System), "\x83\x8B\x81\x5B\x83\x67");

	CharacterTree = mm::New<event::ObjectTree>(MM_TAG_ALLOC(event::Mem_System), "\x83\x4C\x83\x83\x83\x89\x83\x63\x83\x8A\x81\x5B");
	RootTree->AddChild(CharacterTree);

	CameraTree = mm::New<event::ObjectTree>(MM_TAG_ALLOC(event::Mem_System), "\x83\x4A\x83\x81\x83\x89\x83\x63\x83\x8A\x81\x5B");
	RootTree->AddChild(CameraTree);

	EffectTree = mm::New<event::ObjectTree>(MM_TAG_ALLOC(event::Mem_System), "\x83\x47\x83\x74\x83\x46\x83\x4E\x83\x67\x83\x63\x83\x8A\x81\x5B");
	RootTree->AddChild(EffectTree);

	LightTree = mm::New<event::ObjectTree>(MM_TAG_ALLOC(event::Mem_System), "\x83\x89\x83\x43\x83\x67\x83\x63\x83\x8A\x81\x5B");
	RootTree->AddChild(LightTree);
}

event::ObjectList::~ObjectList()
{
	Clear();

	EffectTree->ClearChildren();
	CharacterTree->ClearChildren();
	CameraTree->ClearChildren();
	LightTree->ClearChildren();

	mm::Delete(event::Mem_System, RootTree);
}

void event::ObjectList::Clear()
{
	if (RootTree)
	{
		Clear(RootTree);
	}
}

void event::ObjectList::Clear(event::Object* InObject)
{
	InObject->Clear();

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		Clear(IterObject);
	}
}

void event::ObjectList::StartScene()
{
	if (RootTree)
	{
		StartScene(RootTree);
	}
}

void event::ObjectList::StartScene(event::Object* InObject)
{
	InObject->Start();

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		StartScene(IterObject);
	}
}

void event::ObjectList::StartPage()
{
	EffectTree->ClearChildren();
	EffectCount = 0;
	ActiveObject = nullptr;
}

void event::ObjectList::EndScene()
{
	if (RootTree)
	{
		EndScene(RootTree);
	}
}

void event::ObjectList::EndScene(event::Object* InObject)
{
	InObject->End();

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		EndScene(IterObject);
	}
}

void event::ObjectList::Update()
{
	if (RootTree)
	{
		Update(RootTree);
	}
}

void event::ObjectList::Update(event::Object* InObject)
{
	InObject->Update();

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		Update(IterObject);
	}
}

void event::ObjectList::Tail()
{
	if (RootTree)
	{
		Tail(RootTree);
	}
}

void event::ObjectList::Tail(event::Object* InObject)
{
	InObject->Tail();

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		Tail(IterObject);
	}
}

const char* event::ObjectList::GetSceneName() const
{
	return SceneName;
}

event::ObjectCamera* event::ObjectList::CreateCamera(const char* InName, uint32 InViewIndex)
{
	if (InViewIndex < CameraCount)
	{
		return GetCamera(InViewIndex);
	}

	event::ObjectCamera* Object = mm::New<event::ObjectCamera>(MM_TAG_ALLOC(event::Mem_System), InName, InViewIndex);

	CameraTree->AddChild(Object);
	CameraCount++;
	ActiveObject = Object;

	return Object;
}

event::ObjectCharacter* event::ObjectList::CreateGhost(const char* InName)
{
	event::ObjectCharacter* Object = mm::New<event::ObjectCharacter>(MM_TAG_ALLOC(event::Mem_System), InName);

	Object->CreateGhost();

	CharacterTree->AddChild(Object);
	CharacterCount++;
	ActiveObject = Object;

	if (not DefaultCharacterObject)
	{
		DefaultCharacterObject = Object;
	}

	AdjustDefaultPos(Object, false);

	return Object;
}

event::ObjectCharacter* event::ObjectList::CreateGameObj(const char* InName, GfObjHandle InGameObjHandle)
{
	event::ObjectCharacter* Object = mm::New<event::ObjectCharacter>(MM_TAG_ALLOC(event::Mem_System), InName);

	Object->CreateGameObj(InGameObjHandle);

	CharacterTree->AddChild(Object);
	CharacterCount++;
	ActiveObject = Object;

	if (not DefaultCharacterObject)
	{
		DefaultCharacterObject = Object;
	}

	return Object;
}

event::ObjectCharacter* event::ObjectList::CreateGameObj(const char* InName, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId)
{
	event::ObjectCharacter* Object = mm::New<event::ObjectCharacter>(MM_TAG_ALLOC(event::Mem_System), InName);

	Object->CreateGameObj(InGameObjType, InGameObjId, InViewIndex, InBladeId);

	CharacterTree->AddChild(Object);
	CharacterCount++;
	ActiveObject = Object;

	if (not DefaultCharacterObject)
	{
		DefaultCharacterObject = Object;
	}

	AdjustDefaultPos(Object, false);

	return Object;
}

event::ObjectCharacter* event::ObjectList::CreateGameObjPartyIn(const char* InName, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId)
{
	bool bPartyIn = true;

	if (InGameObjType == event::CharaGameObjType_Driver)
	{
		if (GfDataDriver::IsActivateUnuse(InGameObjId))
		{
			bPartyIn = false;
		}
	}
	else if (InGameObjType == event::CharaGameObjType_Blade)
	{
		if (GfDataBlade::IsActivateUnuse(InGameObjId))
		{
			bPartyIn = false;
		}
	}

	if (bPartyIn)
	{
		return CreateGameObj(InName, InGameObjType, InGameObjId, InViewIndex, InBladeId);
	}
	else
	{
		return CreateGhost(InName);
	}
}

event::ObjectCharacter* event::ObjectList::CreateGameObjDriverByWalkId(const char* InName, uint32 InWalkId, uint32 InViewIndex)
{
	GfObjHandle GameObjHandle = event::ObjectPartyList::Get().GetDriverByWalkId(InWalkId);

	if (Flags.Test(event::ObjectListFlag_Clone))
	{
		if (GameObjHandle)
		{
			GfObjAcc GameObjAcc(GameObjHandle);

			return CreateGameObj(InName, event::CharaGameObjType_Driver, GameObjAcc.GetId(), InViewIndex, 0);
		}
		else
		{
			return CreateGhost(InName);
		}
	}
	else
	{
		return CreateGameObj(InName, GameObjHandle);
	}
}

event::ObjectCharacter* event::ObjectList::CreateGameObjDriverByBladeId(const char* InName, uint32 InBladeId, uint32 InViewIndex)
{
	if (Flags.Test(event::ObjectListFlag_Clone))
	{
		uint32 DriverId = GfDataBlade::GetCreatorDriverId(InBladeId);

		if (not DriverId)
		{
			DriverId = GfDriverId_Sieg;
		}

		return CreateGameObj(InName, event::CharaGameObjType_Driver, DriverId, InViewIndex, 0);
	}
	else
	{
		return CreateGameObj(InName, event::ObjectPartyList::Get().GetDriverByBladeId(InBladeId));
	}
}

event::ObjectCharacter* event::ObjectList::CreateGameObjBladeByWalkId(const char* InName, uint32 InWalkId, uint32 InViewIndex)
{
	GfObjHandle GameObjHandle = event::ObjectPartyList::Get().GetBladeByWalkId(InWalkId);

	if (Flags.Test(event::ObjectListFlag_Clone))
	{
		if (GameObjHandle)
		{
			GfObjAcc GameObjAcc(GameObjHandle);

			if (GameObjAcc.GetId() == GfBladeId_Nia and SearchCharacterById(GfObjType_Driver, GfDriverId_Nia))
			{
				return CreateGhost(InName);
			}

			return CreateGameObj(InName, event::CharaGameObjType_Blade, GameObjAcc.GetId(), InViewIndex, 0);
		}
		else
		{
			return CreateGhost(InName);
		}
	}
	else
	{
		return CreateGameObj(InName, GameObjHandle);
	}
}

event::ObjectCharacter* event::ObjectList::CreateGameObjBladeByDriverId(const char* InName, uint32 InDriverId, uint32 InViewIndex)
{
	if (Flags.Test(event::ObjectListFlag_Clone))
	{
		uint32 BladeId = GfDataDriver::GetBladeId(InDriverId, NO_INDEX);

		if (not BladeId)
		{
			BladeId = GfBladeId_Homura;
		}

		if (BladeId == GfBladeId_Nia and SearchCharacterById(GfObjType_Driver, GfDriverId_Nia))
		{
			return CreateGhost(InName);
		}

		return CreateGameObj(InName, event::CharaGameObjType_Blade, BladeId, InViewIndex, 0);
	}
	else
	{
		return CreateGameObj(InName, event::ObjectPartyList::Get().GetBladeByDriverId(InDriverId));
	}
}

event::ObjectCharacter* event::ObjectList::CreateGameObjTalk(const char* InName)
{
	GfObjHandle TalkNpcObjHandle = event::Manager::Get().GetTalkNpcObjHandle();

	if (GfObjUtil::IsValid(TalkNpcObjHandle))
	{
		return CreateGameObj(InName, TalkNpcObjHandle);
	}

	uint32 TalkNpcId = event::Manager::Get().GetTalkNpcId();

	if (not GfDataNpc::IsValidId(TalkNpcId))
	{
		TalkNpcId = GfNpcId_Nirunii;
	}

	event::ObjectCharacter* Object = CreateGameObj(InName, event::CharaGameObjType_Npc, TalkNpcId, 0, 0);

	AdjustDefaultPos(Object, true);

	return Object;
}

event::ObjectCharacter* event::ObjectList::CreateModel(const char* InName, const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex)
{
	event::ObjectCharacter* Object = mm::New<event::ObjectCharacter>(MM_TAG_ALLOC(event::Mem_System), InName);

	Object->CreateModel(InPath, InExtraPartsId, InViewIndex);

	CharacterTree->AddChild(Object);
	CharacterCount++;
	ActiveObject = Object;

	if (not DefaultCharacterObject)
	{
		DefaultCharacterObject = Object;
	}

	AdjustDefaultPos(Object, false);

	return Object;
}

event::ObjectEffect* event::ObjectList::CreateEffect(const char* InName)
{
	event::ObjectEffect* Object = mm::New<event::ObjectEffect>(MM_TAG_ALLOC(event::Mem_System), InName);

	EffectTree->AddChild(Object);
	EffectCount++;
	ActiveObject = Object;

	return Object;
}

event::ObjectLight* event::ObjectList::CreateLight(const char* InName, uint32 InViewIndex)
{
	if (InViewIndex < LightCount)
	{
		return GetLight(InViewIndex);
	}

	event::ObjectLight* Object = mm::New<event::ObjectLight>(MM_TAG_ALLOC(event::Mem_System), InName, InViewIndex);

	LightTree->AddChild(Object);
	LightCount++;
	ActiveObject = Object;

	return Object;
}

void event::ObjectList::ListObjectIds(mm::InlineVector<uint32, 256>& OutIds, GfObjType InObjType, bool bInAppend)
{
	if (not bInAppend)
	{
		OutIds.Clear();
	}

	if (CharacterTree)
	{
		for (event::Object* IterObject = CharacterTree->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
		{
			if (OutIds.IsFull())
			{
				break;
			}

			if (IterObject->GetType() == event::ObjectType_Character)
			{
				event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(IterObject);

				if (GfObjHandle GameObjHandle = CharacterObject->GetCharacter()->GetGameObjHandle())
				{
					GfObjAcc GameObjAcc(GameObjHandle);

					if (GameObjAcc.GetType() == InObjType)
					{
						OutIds.Add(GameObjAcc.GetId());
					}
				}
			}
		}
	}
}

void event::ObjectList::SetActiveObject(event::Object* InObject)
{
	ActiveObject = InObject;
}

void event::ObjectList::SetActiveObject(const char* InPath)
{
	if (not RootTree)
	{
		return;
	}

	if (mm::String::IsEmpty(InPath))
	{
		ActiveObject = nullptr;
	}
	else
	{
		ActiveObject = SearchObjectByPath(InPath);
	}
}

event::Object* event::ObjectList::SearchObjectByPath(const char* InPath) const
{
	if (not RootTree)
	{
		return nullptr;
	}

	event::Object* Object = SearchObjectByPath(RootTree, InPath);

	if (mm::OneOf(Object, RootTree, CameraTree, CharacterTree, EffectTree, LightTree))
	{
		return nullptr;
	}

	return Object;
}

event::Object* event::ObjectList::SearchObjectByPath(event::Object* InObject, const char* InPath) const
{
	uint32 PathIndex = mm::String::FindFront(InPath, '/');

	if (PathIndex == NO_INDEX)
	{
		PathIndex = mm::String::Length(InPath);
	}

	mm::Str256 Name(InPath, PathIndex);

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		if (mm::String::Equals(IterObject->GetName(), Name))
		{
			return IterObject->SearchChildByPath(InPath);
		}
	}

	return nullptr;
}

event::Object* event::ObjectList::SearchObjectByName(const char* InName) const
{
	if (not RootTree)
	{
		return nullptr;
	}

	event::Object* Object = SearchObjectByName(RootTree, InName);

	if (mm::OneOf(Object, RootTree, CameraTree, CharacterTree, EffectTree, LightTree))
	{
		return nullptr;
	}

	return Object;
}

event::Object* event::ObjectList::SearchObjectByName(event::Object* InObject, const char* InName) const
{
	if (mm::String::Equals(InObject->GetName(), InName))
	{
		return InObject;
	}

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		if (event::Object* Object = SearchObjectByName(IterObject, InName))
		{
			return Object;
		}
	}

	return nullptr;
}

event::ObjectCharacter* event::ObjectList::SearchCharacterByHandle(GfObjHandle InGameObjHandle) const
{
	if (not CharacterTree)
	{
		return nullptr;
	}

	for (event::Object* IterObject = CharacterTree->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		if (IterObject->GetType() == event::ObjectType_Character)
		{
			event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(IterObject);

			if (CharacterObject->GetCharacter()->GetGameObjHandle() == InGameObjHandle)
			{
				return CharacterObject;
			}
		}
	}

	return nullptr;
}

event::ObjectCharacter* event::ObjectList::SearchCharacterById(GfObjType InGameObjType, uint32 InGameObjId) const
{
	if (not CharacterTree)
	{
		return nullptr;
	}

	for (event::Object* IterObject = CharacterTree->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		if (IterObject->GetType() == event::ObjectType_Character)
		{
			event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(IterObject);
			GfObjAcc GameObjAcc(CharacterObject->GetCharacter()->GetGameObjHandle());

			if (GameObjAcc.GetType() == InGameObjType and GameObjAcc.GetId() == InGameObjId)
			{
				return CharacterObject;
			}
		}
	}

	return nullptr;
}

void event::ObjectList::AdjustDefaultPos(event::ObjectCharacter* InObject, bool bInTalk)
{
	GfObj* Obj = GfObjUtil::GetObj(GfGameManager::GetControlMover());

	if (not Obj)
	{
		return;
	}

	GfComTransform* TransformComponent = Obj->GetTransformComponent();

	if (not TransformComponent)
	{
		return;
	}

	mm::Vec3 Position;
	mm::Vec3 Rotation;

	if (bInTalk)
	{
		Position = TransformComponent->GetPosition() + mm::Quat::Rotate(TransformComponent->GetRotation(), mm::Vec3::UnitZ);
		Rotation = mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation()) + mm::Vec3(0.0f, MM_PI, 0.0f);
	}
	else
	{
		Position = TransformComponent->GetPosition();
		Rotation = mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation());
	}

	InObject->SetPosition(event::PosAxis(event::PosAxisType_Pos, Position));
	InObject->SetRotation(event::RotAxis(event::RotAxisType_Angle, Rotation));
}

void event::ObjectList::StopEffect()
{
	for (uint32 i = 0; i < EffectCount; ++i)
	{
		GetEffect(i)->Stop();
	}
}

event::Object* event::ObjectList::GetActiveObject()
{
	return ActiveObject;
}

event::ObjectCamera* event::ObjectList::GetActiveCamera()
{
	if (not ActiveObject)
	{
		return nullptr;
	}

	if (ActiveObject->GetType() != event::ObjectType_Camera)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectCamera>(ActiveObject);
}

event::ObjectCharacter* event::ObjectList::GetActiveCharacter()
{
	if (not ActiveObject)
	{
		return nullptr;
	}

	if (ActiveObject->GetType() != event::ObjectType_Character)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectCharacter>(ActiveObject);
}

event::ObjectEffect* event::ObjectList::GetActiveEffect()
{
	if (not ActiveObject)
	{
		return nullptr;
	}

	if (ActiveObject->GetType() != event::ObjectType_Effect)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectEffect>(ActiveObject);
}

event::ObjectLight* event::ObjectList::GetActiveLight()
{
	if (not ActiveObject)
	{
		return nullptr;
	}

	if (ActiveObject->GetType() != event::ObjectType_Light)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectLight>(ActiveObject);
}

event::ObjectCharacter* event::ObjectList::GetDefaultCharacter()
{
	return DefaultCharacterObject;
}

event::ObjectCamera* event::ObjectList::GetCamera(uint32 InIndex)
{
	if (InIndex >= CameraCount)
	{
		return nullptr;
	}

	if (not CameraTree)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectCamera>(CameraTree->GetChild(InIndex));
}

event::ObjectCharacter* event::ObjectList::GetCharacter(uint32 InIndex)
{
	if (InIndex >= CharacterCount)
	{
		return nullptr;
	}

	if (not CharacterTree)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectCharacter>(CharacterTree->GetChild(InIndex));
}

event::ObjectEffect* event::ObjectList::GetEffect(uint32 InIndex)
{
	if (InIndex >= EffectCount)
	{
		return nullptr;
	}

	if (not EffectTree)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectEffect>(EffectTree->GetChild(InIndex));
}

event::ObjectLight* event::ObjectList::GetLight(uint32 InIndex)
{
	if (InIndex >= LightCount)
	{
		return nullptr;
	}

	if (not LightTree)
	{
		return nullptr;
	}

	return mm::BaseCast<event::ObjectLight>(LightTree->GetChild(InIndex));
}

uint32 event::ObjectList::GetCameraCount() const
{
	return CameraCount;
}

uint32 event::ObjectList::GetCharacterCount() const
{
	return CharacterCount;
}

uint32 event::ObjectList::GetEffectCount() const
{
	return EffectCount;
}

uint32 event::ObjectList::GetLightCount() const
{
	return LightCount;
}

bool event::ObjectList::IsClone() const
{
	return Flags.Test(event::ObjectListFlag_Clone);
}

bool event::ObjectList::IsLoading() const
{
	if (not RootTree)
	{
		return false;
	}

	return IsLoading(RootTree);
}

bool event::ObjectList::IsLoading(event::Object* InObject) const
{
	if (InObject->IsLoading())
	{
		return true;
	}

	for (event::Object* IterObject = InObject->GetFirstChild(); IterObject; IterObject = IterObject->GetNextChild())
	{
		if (IsLoading(IterObject))
		{
			return true;
		}
	}

	return false;
}

bool event::ObjectList::IsPlayEffect()
{
	for (uint32 i = 0; i < EffectCount; ++i)
	{
		if (GetEffect(i)->IsPlay())
		{
			return true;
		}
	}

	return false;
}
