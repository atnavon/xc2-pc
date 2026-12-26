#pragma once

#include "fw.h"

#include "Resource.h"
#include "SoundCommon.h"

MM_NAMESPACE(fw)

enum SoundResourceState : uint32
{
	SoundResourceState_None,
	SoundResourceState_Loading,
	SoundResourceState_Loaded,
};

struct SoundResourceParams
{
	fw::SoundCategory Category = fw::SoundCategory_System;
	uint32 Priority = 0;
	uint32 SoundMax = 128;
};

class SoundResource : public fw::Resource
{
public:
	static fw::SoundResource* Request(mm::MemHandle InMemHandle, const char* InPath, const fw::SoundResourceParams& InParams, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static fw::SoundResource* Search(mm::MemHandle InMemHandle, const char* InPath);

	explicit SoundResource(mm::MemHandle InMemHandle, uint32 InPriority);
	virtual ~SoundResource() override;
	virtual void Update() override;
	virtual bool IsLoaded() const override;
	fw::SoundPack* GetPack() const;

protected:
	fw::SoundResourceState State = fw::SoundResourceState_None;
	fw::SoundResourceParams Params;
	mm::Ref<fw::AssetLoader> AssetLoader;
	mm::Ref<fw::Asset> Asset;
	fw::SoundPack* Pack = nullptr;
};

MM_NAMESPACE_END()
