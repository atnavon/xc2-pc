#pragma once

#include "fw.h"

#include "mm/HashMap.h"
#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

class EffectPack : public mm::RefObj
{
public:
	static fw::EffectPack* Create(void* InBinData, uint32 InBinSize, const char* InPath, bool bInCommon);

	explicit EffectPack(mm::MemHandle InMemHandle, void* InBinData, uint32 InBinSize, const char* InName, bool bInCommon);
	virtual ~EffectPack() override;
	fw::EffectData* FindData(const char* InName) const;
	void* FindBinData(const char* InName) const;
	void* GetBinData() const;
	uint32 GetBinSize() const;
	const char* GetName() const;

private:
	void* BinData = nullptr;
	uint32 BinSize = 0;
	bool bCommon = false;
	mm::HashMap<const char*, fw::EffectData*> Effects;
	mm::Str128 Name;
};

MM_NAMESPACE_END()
