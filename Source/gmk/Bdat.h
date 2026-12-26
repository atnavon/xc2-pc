#pragma once

#include "gmk.h"

#include "mm/Function.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gmk)

struct BdatParams
{
	mm::MemHandle MemHandle;
	mm::Str32 ArchivePath;
	uint32 LayerIndex = NO_INDEX;
};

class Bdat : public mm::NoCopy
{
public:
	Bdat();
	~Bdat();
	void Create(const gmk::BdatParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void SeqWaitResourceLoaded(float InDeltaTime);
	bool IsValid() const;

private:
	gmk::BdatParams Params;
	fw::CommonResource* Resource = nullptr;
	void* BdatData = nullptr;
	mm::MemberFunction<void(gmk::Bdat::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
