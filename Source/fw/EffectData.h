#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

class EffectData : public mm::RefObj
{
public:
	static fw::EffectData* Create(void* InBinData, uint32 InBinSize, const char* InPath, bool bInPack);

	explicit EffectData(void* InBinData, uint32 InBinSize, const char* InName, bool bInPack);
	virtual ~EffectData() override;
	void* GetBinData() const;
	uint32 GetBinSize() const;
	const char* GetName() const;

private:
	void* BinData = nullptr;
	uint32 BinSize = 0;
	bool bPack = false;
	mm::Str128 Name;
};

MM_NAMESPACE_END()
