#include "Data.h"

#include "Binary.h"

#include "ml/DeviceFile.h"

csvb::Data::~Data()
{
	Finalize();
}

bool csvb::Data::Initialize(mm::MemHandle InMemHandle, const void* InBinData, uint64 InSize)
{
	Finalize();

	MemHandle = InMemHandle;

	const csvb::bin::Header* BinHeader = mm::Cast<csvb::bin::Header>(InBinData);

	if (BinHeader->Magic != csvb::bin::MAGIC_LE)
	{
		return false;
	}

	const csvb::bin::Row* BinRows = mm::Mem::Offset<csvb::bin::Row>(BinHeader, sizeof(csvb::bin::Header));
	const csvb::bin::Cell* BinCells = mm::Mem::Offset<csvb::bin::Cell>(BinRows, BinHeader->RowCount * sizeof(csvb::bin::Row));
	const void* BinValueData = mm::Mem::Offset(BinCells, BinHeader->CellCount * sizeof(csvb::bin::Cell));
	const void* BinStringData = mm::Mem::Offset(BinValueData, BinHeader->ValueDataSize);

	uint64 TotalSize = mm::Mem::OffsetOf(InBinData, BinStringData) + BinHeader->StringDataSize;

	if (TotalSize > InSize)
	{
		return false;
	}

	if (BinHeader->RowCount > 0)
	{
		RowCount = BinHeader->RowCount;
		Rows = mm::NewN<csvb::Row>(MM_TAG_ALLOC(InMemHandle), RowCount);

		uint16 CellCursor = 0;

		for (uint32 i = 0; i < RowCount; ++i)
		{
			const csvb::bin::Row* BinRow = &BinRows[i];
			csvb::Row& Row = Rows[i];

			Row.ColumnCount = BinRow->ColumnCount;
			Row.FirstCellIndex = CellCursor;

			CellCursor += BinRow->ColumnCount;
		}
	}

	if (BinHeader->CellCount > 0)
	{
		if (BinHeader->StringDataSize > 0)
		{
			StringData = mm::Malloc(MM_TAG_ALLOC(InMemHandle), BinHeader->StringDataSize);

			mm::Mem::Copy(StringData, BinStringData, BinHeader->StringDataSize);
		}

		CellCount = BinHeader->CellCount;
		Cells = mm::NewN<csvb::Cell>(MM_TAG_ALLOC(InMemHandle), CellCount);

		uint32 DataCursor = 0;

		for (uint32 i = 0; i < CellCount; ++i)
		{
			const csvb::bin::Cell* BinCell = &BinCells[i];
			csvb::Cell& Cell = Cells[i];

			switch (BinCell->Type)
			{
				case csvb::bin::CsvbCellType_Int8:
					Cell.Type = csvb::CellType_Int;
					Cell.Data.Int = *mm::Mem::Offset<int8>(BinValueData, DataCursor);
					DataCursor += sizeof(int8);
					break;
				case csvb::bin::CsvbCellType_Int16:
					Cell.Type = csvb::CellType_Int;
					Cell.Data.Int = *mm::Mem::Offset<int16>(BinValueData, DataCursor);
					DataCursor += sizeof(int16);
					break;
				case csvb::bin::CsvbCellType_Int32:
					Cell.Type = csvb::CellType_Int;
					Cell.Data.Int = *mm::Mem::Offset<int32>(BinValueData, DataCursor);
					DataCursor += sizeof(int32);
					break;
				case csvb::bin::CsvbCellType_Float:
					Cell.Type = csvb::CellType_Float;
					Cell.Data.Float = *mm::Mem::Offset<float>(BinValueData, DataCursor);
					DataCursor += sizeof(float);
					break;
				case csvb::bin::CsvbCellType_Null:
					Cell.Type = csvb::CellType_Null;
					break;
				default:
					Cell.Type = csvb::CellType_String;
					Cell.Data.String = mm::Mem::Offset<char>(StringData, BinCell->Type);
					break;
			}
		}
	}

	return true;
}

bool csvb::Data::Initialize(mm::MemHandle InMemHandle, const char* InPath)
{
	ml::DeviceFileReadParams ReadParams;

	ReadParams.MemHandle = ml::Mem_System;

	bool bSuccess = false;
	void* Data;
	uint64 Size;

	if (ml::DeviceFile::ReadSync(InPath, ReadParams, &Data, &Size))
	{
		bSuccess = Initialize(InMemHandle, Data, Size);

		mm::Free(ml::Mem_System, Data);
	}

	return bSuccess;
}

void csvb::Data::Finalize()
{
	mm::SafeDeleteN(MemHandle, Rows, RowCount);
	mm::SafeDeleteN(MemHandle, Cells, CellCount);
	mm::SafeFree(MemHandle, StringData);

	RowCount = 0;
	CellCount = 0;
	MemHandle = nullptr;
}

uint32 csvb::Data::GetRowCount() const
{
	return RowCount;
}

uint32 csvb::Data::GetColumnCount(uint32 InRowIndex) const
{
	MM_ASSERT(InRowIndex < RowCount);

	const csvb::Row& Row = Rows[InRowIndex];

	return Row.ColumnCount;
}

csvb::CellType csvb::Data::GetType(uint32 InRowIndex, uint32 InColumnIndex) const
{
	MM_ASSERT(InRowIndex < RowCount);

	const csvb::Row& Row = Rows[InRowIndex];

	MM_ASSERT(InColumnIndex < Row.ColumnCount);

	const csvb::Cell& Cell = Cells[Row.FirstCellIndex + InColumnIndex];

	return Cell.Type;
}

int32 csvb::Data::GetInt(uint32 InRowIndex, uint32 InColumnIndex) const
{
	MM_ASSERT(InRowIndex < RowCount);

	const csvb::Row& Row = Rows[InRowIndex];

	MM_ASSERT(InColumnIndex < Row.ColumnCount);

	const csvb::Cell& Cell = Cells[Row.FirstCellIndex + InColumnIndex];

	if (Cell.Type == csvb::CellType_Int)
	{
		return Cell.Data.Int;
	}
	else if (Cell.Type == csvb::CellType_Float)
	{
		return mm::Math::Trunc(Cell.Data.Float);
	}

	return 0;
}

float csvb::Data::GetFloat(uint32 InRowIndex, uint32 InColumnIndex) const
{
	MM_ASSERT(InRowIndex < RowCount);

	const csvb::Row& Row = Rows[InRowIndex];

	MM_ASSERT(InColumnIndex < Row.ColumnCount);

	const csvb::Cell& Cell = Cells[Row.FirstCellIndex + InColumnIndex];

	if (Cell.Type == csvb::CellType_Float)
	{
		return Cell.Data.Float;
	}
	else if (Cell.Type == csvb::CellType_Int)
	{
		return Cell.Data.Int;
	}

	return 0.0f;
}

const char* csvb::Data::GetString(uint32 InRowIndex, uint32 InColumnIndex) const
{
	MM_ASSERT(InRowIndex < RowCount);

	const csvb::Row& Row = Rows[InRowIndex];

	MM_ASSERT(InColumnIndex < Row.ColumnCount);

	const csvb::Cell& Cell = Cells[Row.FirstCellIndex + InColumnIndex];

	if (Cell.Type == csvb::CellType_String)
	{
		return Cell.Data.String;
	}

	return nullptr;
}
