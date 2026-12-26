#include "ListInfoBase.h"

ui::ListInfoBase::ListInfoBase(mm::MemHandle InMemHandle)
	: mm::RefObj(InMemHandle)
{
}

void ui::ListInfoBase::Clear()
{
	bPositionChange = false;
	Count = 0;
	Index = 0;
	RowOffset = 0;
	ColumnOffset = 0;
}

void ui::ListInfoBase::Update()
{
	bPositionChange = false;
}

void ui::ListInfoBase::Initialize(const ui::ListInfoParams& InParams)
{
	Params = InParams;

	if (not Params.ColumnSize)
	{
		Params.ColumnSize = Params.PageColumnSize;
	}

	Clear();
	SetIndex(InParams.StartIndex);
}

void ui::ListInfoBase::AddSize(uint32 InSize)
{
	Count += InSize;
}

void ui::ListInfoBase::SubSize(uint32 InSize)
{
	if (not InSize)
	{
		return;
	}

	if (not Count)
	{
		return;
	}

	if (InSize < Count)
	{
		Count -= InSize;
	}
	else
	{
		Count = 0;
	}

	if (Count > GetPageSize())
	{
		if (RowOffset)
		{
			if (Params.PageRowSize < GetRowSize())
			{
				RowOffset = mm::Math::Min(RowOffset, ((Count - 1) / Params.PageColumnSize) - Params.PageRowSize + 1);
			}
		}

		if (ColumnOffset)
		{
			if (Params.PageColumnSize < Params.ColumnSize)
			{
				ColumnOffset = mm::Math::Min(ColumnOffset, ((Count - 1) / Params.PageRowSize) - Params.PageColumnSize + 1);
			}
		}
	}
	else
	{
		RowOffset = 0;
		ColumnOffset = 0;
	}

	if (Index >= Count)
	{
		SetIndex(Count - 1);
	}
}

void ui::ListInfoBase::SetIndex(uint32 InIndex)
{
	if (not IsValid())
	{
		return;
	}

	if (not Count)
	{
		return;
	}

	uint32 LastIndex = Count - 1;
	uint32 NewIndex = mm::Math::Min(InIndex, LastIndex);

	if (Index == NewIndex)
	{
		return;
	}

	uint32 NewRowOffset = NewIndex / Params.ColumnSize;
	uint32 NewColumnOffset = NewIndex % Params.ColumnSize;

	if (NewRowOffset < RowOffset)
	{
		if (Params.bPageScroll and (Index - NewIndex) >= Params.PageRowSize and (NewIndex != 0 or Index != LastIndex))
		{
			if (NewIndex < Params.PageRowSize)
			{
				RowOffset = 0;
			}
			else
			{
				RowOffset = RowOffset + (NewIndex - Index);
			}
		}
		else
		{
			RowOffset = NewRowOffset;
		}

		bPositionChange = true;
	}
	else if (NewRowOffset > RowOffset + Params.PageRowSize - 1)
	{
		if (Params.bPageScroll and (NewIndex - Index) >= Params.PageRowSize and (Index != 0 or NewIndex != LastIndex))
		{
			if (Count - NewIndex - 1 < Params.PageRowSize)
			{
				RowOffset = Count - Params.PageRowSize;
			}
			else
			{
				RowOffset = RowOffset + (NewIndex - Index);
			}
		}
		else
		{
			RowOffset = NewRowOffset - (Params.PageRowSize - 1);
		}

		bPositionChange = true;
	}

	if (NewColumnOffset < ColumnOffset)
	{
		ColumnOffset = NewColumnOffset;
		bPositionChange = true;
	}
	else if (NewColumnOffset > ColumnOffset + Params.PageColumnSize - 1)
	{
		if (Params.bPageScroll)
		{
			ColumnOffset = (NewRowOffset / Params.PageColumnSize) * Params.PageColumnSize;
		}
		else
		{
			ColumnOffset = NewColumnOffset + 1 - Params.PageColumnSize;
		}

		bPositionChange = true;
	}

	Index = NewIndex;
}

uint32 ui::ListInfoBase::GetSize() const
{
	return Count;
}

uint32 ui::ListInfoBase::GetIndex(bool bInPageRelative) const
{
	if (IsEmpty())
	{
		return 0;
	}

	if (bInPageRelative)
	{
		return Index - ColumnOffset - (RowOffset * Params.PageColumnSize);
	}
	else
	{
		return Index;
	}
}

uint32 ui::ListInfoBase::GetIndexInPage(uint32 InIndex) const
{
	if (not IsValid())
	{
		return 0;
	}

	if (IsEmpty())
	{
		return 0;
	}

	return ColumnOffset + (InIndex % Params.PageColumnSize) + ((RowOffset + (InIndex / Params.PageColumnSize)) * Params.PageColumnSize);
}

uint32 ui::ListInfoBase::GetRowOffset() const
{
	if (not IsValid())
	{
		return 0;
	}

	if (IsEmpty())
	{
		return 0;
	}

	return RowOffset;
}

uint32 ui::ListInfoBase::GetColumnOffset() const
{
	if (not IsValid())
	{
		return 0;
	}

	if (IsEmpty())
	{
		return 0;
	}

	return ColumnOffset;
}

uint32 ui::ListInfoBase::GetRowSize() const
{
	if (IsEmpty())
	{
		return 0;
	}

	if (Count % Params.ColumnSize)
	{
		return (Count / Params.ColumnSize) + 1;
	}
	else
	{
		return Count / Params.ColumnSize;
	}
}

uint32 ui::ListInfoBase::GetColumnSize() const
{
	if (IsEmpty())
	{
		return 0;
	}

	return Params.ColumnSize;
}

uint32 ui::ListInfoBase::GetPageSize() const
{
	if (not IsValid())
	{
		return 0;
	}

	return Params.PageRowSize * Params.PageColumnSize;
}

uint32 ui::ListInfoBase::GetPageRowSize() const
{
	if (not IsValid())
	{
		return 0;
	}

	return Params.PageRowSize;
}

uint32 ui::ListInfoBase::GetPageColumnSize() const
{
	if (not IsValid())
	{
		return 0;
	}

	return Params.PageColumnSize;
}

bool ui::ListInfoBase::IsValid() const
{
	return Params.PageRowSize and Params.PageColumnSize;
}

bool ui::ListInfoBase::IsEmpty() const
{
	return not Count;
}

bool ui::ListInfoBase::IsPositionChange() const
{
	return bPositionChange;
}
