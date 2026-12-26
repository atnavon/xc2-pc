#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/RefObj.h"

#include "ssd/Entry.h"

MM_NAMESPACE(fw)

enum SoundSourceFlag : uint8
{
	SoundSourceFlag_Stream,
	SoundSourceFlag_3D,
	SoundSourceFlag_COUNT,
};

MM_ENUM_BITMAP(SoundSourceFlag, SoundSourceFlags);

struct SoundSourceStreamParams
{
	ssd::SoundParams SsdParams;
	fw::SoundCategory Category;
	uint32 BankId;
	const char* Path;
};

struct SoundSourceWaveParams
{
	ssd::SoundParams SsdParams;
	fw::SoundCategory Category;
	uint32 BankId;
	const char* Path;
	const char* Name;
	const void* Data;
	uint32 Size;
};

class SoundSource : public mm::RefObj
{
public:
	static fw::SoundSource* CreateStream(const fw::SoundSourceStreamParams& InParams);
	static fw::SoundSource* CreateWave(const fw::SoundSourceWaveParams& InParams);

	explicit SoundSource(const fw::SoundSourceStreamParams& InParams);
	explicit SoundSource(const fw::SoundSourceWaveParams& InParams);
	virtual ~SoundSource() override;
	const char* GetPath() const;
	const char* GetName() const;
	ssd::Entry* GetSsdEntry() const;
	uint32 GetBankId() const;
	uint32 GetSsdRefCount() const;
	bool IsStream() const;
	bool Is3D() const;
	bool IsLoop() const;

private:
	uint32 Id = 0;
	fw::SoundSourceFlags Flags;
	uint32 BankId = 0;
	fw::SoundBank* Bank = nullptr;
	ssd::Source* SsdSource = nullptr;
	ssd::Entry* SsdEntry = nullptr;
	uint32 PathHash = 0;
	uint32 NameHash = 0;
	mm::Str256 Path;
	mm::Str256 Name;
};

MM_NAMESPACE_END()
