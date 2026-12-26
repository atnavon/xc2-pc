#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum ObjectManagerFlag : uint8
{
	ObjectManagerFlag_Clone,
	ObjectManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ObjectManagerFlag, ObjectManagerFlags);

class ObjectManager : public event::IManager, public mm::Singleton<event::ObjectManager>
{
public:
	ObjectManager();
	virtual ~ObjectManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Init();
	void SetupScene();
	void StartScene();
	void StartPage();
	void EndScene();
	void Clear();
	void Update();
	void Tail();
	void UpdateActiveScene();
	event::ObjectList* CreateScene(const char* InName);
	event::ObjectCamera* CreateCamera(const char* InName, uint32 InViewIndex);
	event::ObjectCharacter* CreateGameObj(const char* InName, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId);
	event::ObjectCharacter* CreateGameObjPartyIn(const char* InName, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId);
	event::ObjectCharacter* CreateGameObjDriverByWalkId(const char* InName, uint32 InWalkId, uint32 InViewIndex);
	event::ObjectCharacter* CreateGameObjDriverByBladeId(const char* InName, uint32 InBladeId, uint32 InViewIndex);
	event::ObjectCharacter* CreateGameObjBladeByWalkId(const char* InName, uint32 InWalkId, uint32 InViewIndex);
	event::ObjectCharacter* CreateGameObjBladeByDriverId(const char* InName, uint32 InDriverId, uint32 InViewIndex);
	event::ObjectCharacter* CreateGameObjTalk(const char* InName);
	event::ObjectCharacter* CreateModel(const char* InName, const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex);
	event::ObjectEffect* CreateEffect(const char* InName);
	event::ObjectLight* CreateLight(const char* InName, uint32 InViewIndex);
	void SetActiveObject(event::Object* InObject);
	void SetActiveObjectPath(const char* InPath);
	void ListObjectIds(mm::InlineVector<uint32, 256>& OutIds, GfObjType InObjType, bool bInAppend);
	event::Object* SearchObjectByName(const char* InName) const;
	event::ObjectCharacter* SearchCharacterByHandle(GfObjHandle InGameObjHandle) const;
	event::ObjectCharacter* SearchCharacterById(GfObjType InGameObjType, uint32 InGameObjId) const;
	event::ObjectList* GetActiveObjectList();
	event::Object* GetActiveObject();
	event::ObjectCamera* GetActiveCamera();
	event::ObjectCharacter* GetActiveCharacter();
	event::ObjectEffect* GetActiveEffect();
	event::ObjectLight* GetActiveLight();
	event::ObjectCharacter* GetDefaultCharacter();
	event::ObjectCamera* GetCamera(uint32 InIndex);
	event::ObjectCharacter* GetCharacter(uint32 InIndex);
	event::ObjectEffect* GetEffect(uint32 InIndex);
	event::ObjectLight* GetLight(uint32 InIndex);
	uint32 GetCameraCount() const;
	uint32 GetCharacterCount() const;
	uint32 GetEffectCount() const;
	uint32 GetLightCount() const;
	void SetCloneMode(bool bInEnable);
	void StopEffect();
	bool IsLoading() const;
	bool IsPlayEffect() const;

private:
	event::ObjectManagerFlags Flags;
	event::ObjectList* ActiveObjectList = nullptr;
	mm::InlineVector<event::ObjectList*, 16> ObjectLists;
	mm::Str64 SceneName;
	mm::Str64 PendingSceneName;
};

MM_NAMESPACE_END()
