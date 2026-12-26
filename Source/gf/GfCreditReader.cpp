#include "GfCreditReader.h"

#include "GfCreditBinary.h"

GfCreditReader::GfCreditReader()
{
}

GfCreditReader::~GfCreditReader()
{
}

void GfCreditReader::Setup(const void* InData, uint32 InSize)
{
	Cleanup();

	const bin::GfCreditHeader* Header = mm::PtrCast<bin::GfCreditHeader>(InData);

	if (Header->Magic == bin::TRC_MAGIC)
	{
		RowCount = Header->RowCount;
		BinRows = mm::Mem::Offset<bin::GfCreditRow>(InData, Header->RowOffset);
		Text = mm::Mem::Offset<char>(InData, Header->TextOffset);
	}
}

void GfCreditReader::Cleanup()
{
	RowCount = 0;
	BinRows = nullptr;
	Text = nullptr;
}

uint32 GfCreditReader::GetRowCount() const
{
	return RowCount;
}

bool GfCreditReader::GetRow(uint32 InIndex, GfCreditRowInfo& OutRow) const
{
	if (InIndex >= RowCount
		or not BinRows
		or not Text)
	{
		return false;
	}

	const bin::GfCreditRow* BinRow = &BinRows[InIndex];

	OutRow = GfCreditRowInfo();
	OutRow.Size = BinRow->Size;
	OutRow.bSpacer = BinRow->Spacer != 0;
	OutRow.ImageIndex = BinRow->ImageIndex;

	if (BinRow->Spacer == 0)
	{
		for (uint32 i = 0; i < 3; ++i)
		{
			const bin::GfCreditColumn* BinColumn = &BinRow->Columns[i];

			OutRow.Columns[i].bBold = BinColumn->Bold != 0;
			OutRow.Columns[i].Size = BinColumn->Size;
			OutRow.Columns[i].Align = (ui::TextAlignHor)BinColumn->Align;

			if (BinColumn->TextOffset != -1)
			{
				OutRow.Columns[i].Text = mm::Mem::Offset<char>(Text, BinColumn->TextOffset);
			}
		}
	}

	return true;
}
