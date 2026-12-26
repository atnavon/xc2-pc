#pragma once

#include "event.h"

#include "IManager.h"

#include "csvb/Data.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum LipsyncManagerFlag : uint8
{
	LipsyncManagerFlag_Ready,
	LipsyncManagerFlag_Active,
	LipsyncManagerFlag_COUNT,
};

MM_ENUM_BITMAP(LipsyncManagerFlag, LipsyncManagerFlags);

class LipsyncManager : public event::IManager, public mm::Singleton<event::LipsyncManager>
{
public:
	LipsyncManager();
	virtual ~LipsyncManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Load(const char* InName);
	void SetEvent(const char* InName);
	bool SetTarget(const char* InPath);
	float GetVolume(float InFrame) const;
	event::LipsyncResource* SearchResource(const char* InName);
	bool IsActive() const;
	bool IsLoading() const;

private:
	event::LipsyncManagerFlags Flags;
	csvb::Data* CsvbData = nullptr;
	event::LipsyncResource* ActiveResource = nullptr;
	mm::InlineVector<event::LipsyncResource*, 8> Resources;
	mm::Str128 TargetPath;
};

MM_NAMESPACE_END()
