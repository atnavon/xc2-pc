#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineString.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum CutsceneSoundManagerFlag : uint8
{
	CutsceneSoundManagerFlag_Preload,
	CutsceneSoundManagerFlag_Play,
	CutsceneSoundManagerFlag_Pause,
	CutsceneSoundManagerFlag_COUNT,
};

MM_ENUM_BITMAP(CutsceneSoundManagerFlag, CutsceneSoundManagerFlags);

class CutsceneSoundManager : public event::IManager, public mm::Singleton<event::CutsceneSoundManager>
{
public:
	CutsceneSoundManager();
	virtual ~CutsceneSoundManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Preload(const char* InPath);
	void PreloadAuto(const char* InName);
	void Play(const char* InPath);
	void PlayAuto(const char* InName);
	void Stop();
	void Pause(bool bInPause);
	void SetSyncFrame(float InFrame);
	void SetSyncFrameOffset(float InFrameOffset);
	void MakePath(mm::Str256& OutPath, const char* InName) const;
	float GetPlayFrame() const;
	float GetTotalFrame() const;
	float GetSyncFrame() const;
	float GetStartedTotalFrame() const;
	bool IsLoading() const;
	bool IsPlay() const;
	bool IsPause() const;

private:
	event::CutsceneSoundManagerFlags Flags;
	fw::SoundHandle PreloadSoundHandle;
	fw::SoundHandle SoundHandle;
	float SyncFrameOffset = 0.0f;
	float StartedTotalFrame = 0.0f;
	mm::Str256 PreloadPath;
	mm::Str256 PlayPath;
};

MM_NAMESPACE_END()
