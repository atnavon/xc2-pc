#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineString.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum MovieManagerFlag : uint8
{
	MovieManagerFlag_Open,
	MovieManagerFlag_Preload,
	MovieManagerFlag_Play,
	MovieManagerFlag_AutoStop,
	MovieManagerFlag_Disp,
	MovieManagerFlag_Stop,
	MovieManagerFlag_PersistScreen,
	MovieManagerFlag_ScriptLoad,
	MovieManagerFlag_COUNT,
};

MM_ENUM_BITMAP(MovieManagerFlag, MovieManagerFlags);

class MovieManager : public event::IManager, public mm::Singleton<event::MovieManager>
{
public:
	MovieManager();
	virtual ~MovieManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Preload(const char* InPath, bool bInOffscreen);
	void PreloadAuto(const char* InName, bool bInOffscreen);
	void Play(const char* InPath, bool bInOffscreen, bool bInAutoStop);
	void PlayAuto(const char* InName, bool bInOffscreen, bool bInAutoStop);
	void Pause(bool bInPause);
	void Stop();
	void Close();
	void MakePath(mm::Str256& OutPath, const char* InName) const;
	void SetPersistScreen(bool bInEnable);
	void SetScriptLoad(bool bInEnable);
	bool IsLoaded(const char* InPath, bool bInOffscreen) const;
	bool IsLoadedAuto(const char* InName, bool bInOffscreen) const;
	bool IsSame(const char* InPath1, const char* InPath2) const;
	bool IsLoading() const;
	bool IsPlay() const;
	bool IsPersistScreen() const;
	bool IsScriptLoad() const;

private:
	event::MovieManagerFlags Flags;
	int32 DispFrameCounter = 0;
	int32 StopFrameCounter = 0;
	mm::Str256 Path;
	mm::Str256 PreloadPath;
	bool bPreloadOffscreen = false;
};

MM_NAMESPACE_END()
