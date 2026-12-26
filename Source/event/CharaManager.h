#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum CharaManagerFlag : uint8
{
	CharaManagerFlag_Stream,
	CharaManagerFlag_Offscreen,
	CharaManagerFlag_AutoTalk,
	CharaManagerFlag_SeamlessAction,
	CharaManagerFlag_UseHood,
	CharaManagerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaManagerFlag, CharaManagerFlags);

class CharaManager : public event::IManager, public mm::Singleton<event::CharaManager>
{
public:
	CharaManager();
	virtual ~CharaManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void LoadMotion(const char* InPath);
	void SetStreamMode(bool bInEnable);
	bool IsStreamMode() const;
	void SetOffscreenViewIndex(uint32 InViewIndex);
	uint32 GetOffscreenViewIndex() const;
	void SetOffscreenMode(bool bInEnable);
	bool IsOffscreenMode() const;
	void SetAutoTalkMode(bool bInEnable);
	bool IsAutoTalkMode() const;
	void SetSeamlessAction(bool bInEnable);
	bool IsSeamlessAction() const;
	void SetUseHood(bool bInEnable);
	bool IsUseHood() const;
	uint32 GetReuseIndex() const;
	void LoadModelStream(float InCutFrame, const char* InPath, uint32 InViewIndex);
	void LoadModelStream(float InCutFrame, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex);

private:
	event::CharaManagerFlags Flags;
	uint32 OffscreenViewIndex = 0;
	uint32 ReuseIndex = 0;
};

MM_NAMESPACE_END()
