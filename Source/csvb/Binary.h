#pragma once

#include "csvb.h"

MM_NAMESPACE(csvb)
MM_NAMESPACE(bin)

inline constexpr uint32 MAGIC_LE = 'BVSC';
inline constexpr uint32 MAGIC_BE = 'CSVB';

struct Header
{
	uint32 Magic;
	uint16 RowCount;
	uint16 CellCount;
	uint32 ValueDataSize;
	uint32 StringDataSize;
};

struct Row
{
	uint16 ColumnCount;
};

enum CellType : int16
{
	CsvbCellType_Float = -1,
	CsvbCellType_Int32 = -2,
	CsvbCellType_Int16 = -3,
	CsvbCellType_Int8 = -4,
	CsvbCellType_Null = -5,
};

struct Cell
{
	CellType Type;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
