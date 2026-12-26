#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum ObjectListFlag : uint8
{
	ObjectListFlag_Clone,
	ObjectListFlag_COUNT,
};

MM_ENUM_BITMAP(ObjectListFlag, ObjectListFlags);

class ObjectList : public mm::NoCopy
{
public:
	explicit ObjectList(const char* InSceneName, bool bInClone);
	~ObjectList();
	void Clear();
	void Clear(event::Object* InObject);
	void StartScene();
	void StartScene(event::Object* InObject);
	void StartPage();
	void EndScene();
	void EndScene(event::Object* InObject);
	void Update();
	void Update(event::Object* InObject);
	void Tail();
	void Tail(event::Object* InObject);
	const char* GetSceneName() const;
	event::ObjectCamera* CreateCamera(const char* InName, uint32 InViewIndex);
	event::ObjectCharacter* CreateGhost(const char* InName);
	event::ObjectCharacter* CreateGameObj(const char* InName, GfObjHandle InGameObjHandle);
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
	void ListObjectIds(mm::InlineVector<uint32, 256>& OutIds, GfObjType InObjType, bool bInAppend);
	void SetActiveObject(event::Object* InObject);
	void SetActiveObject(const char* InPath);
	event::Object* SearchObjectByPath(const char* InPath) const;
	event::Object* SearchObjectByPath(event::Object* InObject, const char* InPath) const;
	event::Object* SearchObjectByName(const char* InName) const;
	event::Object* SearchObjectByName(event::Object* InObject, const char* InName) const;
	event::ObjectCharacter* SearchCharacterByHandle(GfObjHandle InGameObjHandle) const;
	event::ObjectCharacter* SearchCharacterById(GfObjType InGameObjType, uint32 InGameObjId) const;
	void AdjustDefaultPos(event::ObjectCharacter* InObject, bool bInTalk);
	void StopEffect();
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
	bool IsClone() const;
	bool IsLoading() const;
	bool IsLoading(event::Object* InObject) const;
	bool IsPlayEffect();

private:
	event::ObjectListFlags Flags;
	event::ObjectTree* RootTree = nullptr;
	event::ObjectTree* CharacterTree = nullptr;
	event::ObjectTree* CameraTree = nullptr;
	event::ObjectTree* EffectTree = nullptr;
	event::ObjectTree* LightTree = nullptr;
	uint32 CharacterCount = 0;
	uint32 CameraCount = 0;
	uint32 EffectCount = 0;
	uint32 LightCount = 0;
	event::Object* ActiveObject = nullptr;
	event::ObjectCharacter* DefaultCharacterObject = nullptr;
	mm::Str64 SceneName;
};

MM_NAMESPACE_END()
