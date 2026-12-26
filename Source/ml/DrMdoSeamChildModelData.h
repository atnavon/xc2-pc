#pragma once

#include "ml.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ml)

enum DrMdoSeamChildModelDataFlag : uint8
{
	DrMdoSeamChildModelDataFlag_Release,
	DrMdoSeamChildModelDataFlag_PendingReleaseEven,
	DrMdoSeamChildModelDataFlag_PendingReleaseOdd,
	DrMdoSeamChildModelDataFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamChildModelDataFlag, DrMdoSeamChildModelDataFlags);

class DrMdoSeamChildModelData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamChildModelData* InBinData);
	static ml::DrMdoSeamChildModelData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamChildModelData* InBinData, const char* InFilePath);
	void Initialize(const ml::bin::DrMdoSeamChildModelData* InBinData, const char* InFilePath);
	void Finalize();
	void Release();
	void Update(const ml::DrMdoSeamReadManager& InReadManager, bool bInDisp, float InSpeed);

private:
	const ml::bin::DrMdoSeamChildModelData* BinData = nullptr;
	ml::DrMdoSeamChildModelInstance* Instances = nullptr;
	ml::DrMdoSeamChildModelDataFlags Flags;
	uint32 InstanceCount = 0;
	mm::Str256 StreamingFileDirectory;
};

MM_NAMESPACE_END()
