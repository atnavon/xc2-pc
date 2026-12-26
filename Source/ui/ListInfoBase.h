#pragma once

#include "ui.h"

#include "mm/RefObj.h"

MM_NAMESPACE(ui)

struct ListInfoParams
{
	uint32 StartIndex = 0;
	uint32 ColumnSize = 0;
	uint32 PageRowSize = 1;
	uint32 PageColumnSize = 1;
	bool bPageScroll = false;
};

class ListInfoBase : public mm::RefObj
{
public:
	explicit ListInfoBase(mm::MemHandle InMemHandle);
	virtual void Clear();
	virtual void Update();
	void Initialize(const ui::ListInfoParams& InParams);
	void AddSize(uint32 InSize);
	void SubSize(uint32 InSize);
	void SetIndex(uint32 InIndex);
	uint32 GetSize() const;
	uint32 GetIndex(bool bInPageRelative = false) const;
	uint32 GetIndexInPage(uint32 InIndex) const;
	uint32 GetRowOffset() const;
	uint32 GetColumnOffset() const;
	uint32 GetRowSize() const;
	uint32 GetColumnSize() const;
	uint32 GetPageSize() const;
	uint32 GetPageRowSize() const;
	uint32 GetPageColumnSize() const;
	bool IsValid() const;
	bool IsEmpty() const;
	bool IsPositionChange() const;

protected:
	uint32 Index = 0;
	uint32 Count = 0;
	uint32 RowOffset = 0;
	uint32 ColumnOffset = 0;
	bool bPositionChange = false;
	ui::ListInfoParams Params;
};

MM_NAMESPACE_END()
