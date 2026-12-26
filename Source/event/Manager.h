#pragma once

#include "event.h"

#include "ml/IWorkBackground.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(event)

enum ManagerFlag : uint8
{
	ManagerFlag_Play,
	ManagerFlag_Error,
	ManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ManagerFlag, ManagerFlags);

enum ManagerStateFlag : uint8
{
	ManagerStateFlag_Init,
	ManagerStateFlag_SceneSetup,
	ManagerStateFlag_SceneStart,
	ManagerStateFlag_PageStart,
	ManagerStateFlag_PageEnd,
	ManagerStateFlag_End,
	ManagerStateFlag_COUNT,
};

MM_ENUM_BITMAP(ManagerStateFlag, ManagerStateFlags);

enum LanguageMode : uint32
{
	LanguageMode_Any,
	LanguageMode_Japanese,
	LanguageMode_English,
};

class Manager : public mm::PtrSingleton<event::Manager>, public ml::IWorkBackground
{
public:
	static void Create(ml::Scene* InScene);
	static void Destroy();

	explicit Manager(ml::Scene* InScene);
	virtual ~Manager() override;
	virtual void IWorkBackground_SetBackground(bool bInBackground) override;
	void Update();
	void Tail();
	void Render();
	void ExecMessage(event::MessageType InType);
	void Clear();
	void ClearAlways();
	bool Init(const char* InName);
	bool SetupScene(const char* InName);
	bool SetupSceneEnd();
	bool StartScene(const char* InName, uint32 InPageCount);
	bool StartPage(const char* InName, uint32 InIndex, float InMaxFrame);
	bool EndScene();
	bool End();
	void Play(const char* InName, GfObjHandle InTalkNpcObjHandle, uint32 InTalkNpcId, uint32 InTalkNpcTurnType, uint32 InOffscreenViewIndex, uint32 InBladeCreateId);
	void Stop();
	void FinishNewGameWait();
	void SetLanguageMode(event::LanguageMode InMode);
	bool CheckLanguageMode() const;
	bool IsPlay() const;
	ml::Scene* GetScene() const;
	const char* GetEventName() const;
	const char* GetSceneName() const;
	uint32 GetPageCount() const;
	uint32 GetOffscreenViewIndex() const;
	uint32 GetBladeCreateId() const;
	GfObjHandle GetTalkNpcObjHandle() const;
	uint32 GetTalkNpcTurnType() const;
	uint32 GetTalkNpcId() const;

private:
	event::ManagerFlags Flags;
	event::ManagerStateFlags StateFlags;
	mm::InlineVector<event::IManager*, 64> Managers;
	mm::Str32 EventName;
	mm::Str32 SceneName;
	uint32 PageCount = 0;
	uint32 OffscreenViewIndex = 0;
	uint32 BladeCreateId = 0;
	GfObjHandle TalkNpcObjHandle;
	uint32 TalkNpcId = 0;
	uint32 TalkNpcTurnType = 0;
	event::LanguageMode LanguageMode = event::LanguageMode_Any;
	ml::Scene* Scene = nullptr;
};

MM_NAMESPACE_END()
