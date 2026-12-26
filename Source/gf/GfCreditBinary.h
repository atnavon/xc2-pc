#pragma once

#include "gf.h"

MM_NAMESPACE(gf)
MM_NAMESPACE(bin)

inline constexpr uint32 TRC_MAGIC = 'TRC';

struct GfCreditHeader
{
	uint32 Magic;
	uint32 RowCount;
	int32 RowOffset;
	int32 TextOffset;
};

struct GfCreditColumn
{
	uint32 Bold;
	int32 Size;
	int32 Align;
	int32 TextOffset;
};

struct GfCreditRow
{
	float Size;
	uint32 Spacer;
	uint32 ImageIndex;
	MM_UNUSED_FIELD(uint32);
	GfCreditColumn Columns[3];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
