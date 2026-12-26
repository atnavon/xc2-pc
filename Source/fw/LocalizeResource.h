#pragma once

#include "fw.h"

#include "CommonResource.h"

#include "ml/IDeviceFileEvent.h"

MM_NAMESPACE(fw)

enum LocalizeResourceState : uint32
{
	LocalizeResourceState_CheckLocalized,
	LocalizeResourceState_CheckFallback,
	LocalizeResourceState_CheckingLocalized,
	LocalizeResourceState_CheckingFallback,
	LocalizeResourceState_CheckComplete,
};

class LocalizeResource : public fw::CommonResource, public ml::IDeviceFileEvent
{
public:
	static fw::CommonResource* Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority = ml::FILE_PRIO_DEFAULT);

	explicit LocalizeResource(mm::MemHandle InMemHandle, uint32 InPriority);
	virtual ~LocalizeResource() override;
	virtual void Update() override;
	virtual const char* GetAssetPath() const override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	mm::Str128 MakeLocalizedPath(const char* InLanguageFolder);

private:
	mm::Str128 OriginalPath;
	fw::LocalizeResourceState State = fw::LocalizeResourceState_CheckLocalized;
};

MM_NAMESPACE_END()
