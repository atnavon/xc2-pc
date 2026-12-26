#pragma once

#include "event.h"

#include "IManager.h"
#include "TextCaption.h"
#include "TextWindow.h"

#include "mm/InlineString.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum TextManagerFlag : uint8
{
	TextManagerFlag_Caption,
	TextManagerFlag_AutoTalk,
	TextManagerFlag_AutoVoice,
	TextManagerFlag_BladeNameMode,
	TextManagerFlag_ReplaceMode,
	TextManagerFlag_CutChangeFrame,
	TextManagerFlag_LockFrame,
	TextManagerFlag_Play,
	TextManagerFlag_Write,
	TextManagerFlag_Wait,
	TextManagerFlag_COUNT,
};

MM_ENUM_BITMAP(TextManagerFlag, TextManagerFlags);

class TextManager : public event::IManager, public mm::Singleton<event::TextManager>
{
public:
	TextManager();
	virtual ~TextManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Init();
	void Clear();
	void Update();
	void Setup(bool bInCaption);
	void SetAutoTalkMode(bool bInEnable);
	void SetAutoVoiceMode(bool bInEnable);
	void SetBladeNameMode(bool bInEnable);
	void SetReplaceMode(bool bInEnable, const char* InVoice);
	void SetCutChangeFrame();
	void SetDefaultTalker(event::Chara* InCharacter);
	void Play(const char* InLabel, event::Chara* InTalkerCharacter, float InDuration, float InDelay, float InDelayBack, uint32 InCaptionType);
	void Stop();
	void Write(const char* InText, const bdat::Sheet* InTextSheet, uint32 InTextId, const char* InTalkerName, GfObjHandle InTalkerGameObjHandle);
	void Hide();
	void Reply(event::Chara* InCharacter, const bdat::Sheet* InTextSheet, uint32 InTextId);
	void ReplyEnd(event::Chara* InCharacter);
	event::Chara* GetTalkerCharacter() const;
	bool IsReplying() const;
	bool IsCutChangeFrame() const;

private:
	event::TextManagerFlags Flags;
	event::TextCaption Caption;
	event::TextWindow Window;
	float Life = 0.0f;
	float Delay = 0.0f;
	float DelayBack = 0.0f;
	uint32 CaptionType = 0;
	float EndFrame = 0.0f;
	const bdat::Sheet* TextSheet = nullptr;
	uint32 TextId = 0;
	mm::Str64 TextLabel;
	mm::Str512 Text;
	event::Chara* TalkerCharacter = nullptr;
	event::Chara* DefaultTalkerCharacter = nullptr;
	mm::Str32 ReplaceVoice;
};

MM_NAMESPACE_END()
