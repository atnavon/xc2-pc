#pragma once

#include "csvb.h"

MM_NAMESPACE(csvb)

enum CellType : uint16
{
	CellType_Int,
	CellType_Float,
	CellType_Null,
	CellType_String,
};

class Data : public mm::NoCopy
{
public:
	~Data();
	bool Initialize(mm::MemHandle InMemHandle, const void* InBinData, uint64 InSize);
	bool Initialize(mm::MemHandle InMemHandle, const char* InPath);
	void Finalize();
	uint32 GetRowCount() const;
	uint32 GetColumnCount(uint32 InRowIndex) const;
	csvb::CellType GetType(uint32 InRowIndex, uint32 InColumnIndex) const;
	int32 GetInt(uint32 InRowIndex, uint32 InColumnIndex) const;
	float GetFloat(uint32 InRowIndex, uint32 InColumnIndex) const;
	const char* GetString(uint32 InRowIndex, uint32 InColumnIndex) const;

private:
	mm::MemHandle MemHandle;
	uint16 RowCount = 0;
	uint16 CellCount = 0;
	csvb::Row* Rows = nullptr;
	csvb::Cell* Cells = nullptr;
	void* StringData = nullptr;
};

struct Row
{
	uint16 ColumnCount;
	uint16 FirstCellIndex;
};

struct Cell
{
	csvb::CellType Type;
	union
	{
		int32 Int;
		float Float;
		const char* String;
	} Data;
};

MM_NAMESPACE_END()
