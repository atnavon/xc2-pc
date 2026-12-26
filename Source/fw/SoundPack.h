#pragma once

#include "fw.h"

#include "SoundCommon.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

struct SoundPackParams
{
	mm::Str128 Path;
	fw::SoundCategory Category = fw::SoundCategory_None;
	uint32 Priority = 0;
	uint32 SoundMax = 0;
	const void* SourceData = nullptr;
	uint32 SourceSize = 0;
};

struct SoundPackSourceInfo
{
	uint32 Id;
	uint32 NameHash;
};

class SoundPack : public mm::RefObj
{
public:
	static fw::SoundPack* Create(fw::SoundPackParams& InParams);
	static fw::SoundPack* Create(mm::MemHandle InMemHandle, fw::SoundPackParams& InParams);

	explicit SoundPack(fw::SoundCategory InCategory, mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority);
	virtual ~SoundPack() override;
	void Stop(float InFadeTime);
	void SetSourceData(const void* InData, uint32 InSize);
	fw::SoundSource* FindSource(const char* InName) const;
	fw::SoundSource* FindSource(uint32 InId) const;
	mm::MemHandle GetMemHandle() const;
	const char* GetPath() const;
	const char* GetFileName() const;
	fw::SoundCategory GetCategory() const;

private:
	fw::SoundBank* Bank = nullptr;
	mm::MemHandle MemHandle;
	fw::SoundCategory Category = fw::SoundCategory_None;
	uint32 Priority;
	const void* SourceData = nullptr;
	uint32 SourceSize = 0;
	uint32 PathHash = 0;
	mm::Str256 Path;
	mm::Str64 FileName;
	mm::InlineVector<fw::SoundSource*, 256> Sources;
	mm::InlineVector<fw::SoundPackSourceInfo, 256> SourceInfos;
};

MM_NAMESPACE_END()
