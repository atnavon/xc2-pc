#pragma once

#include "gf.h"

#include "ui/ObjText.h"

MM_NAMESPACE(gf)

struct GfCreditColumn
{
	bool bBold = false;
	int32 Size = 0;
	ui::TextAlignHor Align = ui::TextAlignHor_Left;
	const char* Text = nullptr;
};

struct GfCreditRowInfo
{
	float Size = 0.0f;
	bool bSpacer = false;
	uint32 ImageIndex = 0;
	GfCreditColumn Columns[3];
};

class GfCreditReader
{
public:
	GfCreditReader();
	~GfCreditReader();
	void Setup(const void* InData, uint32 InSize);
	void Cleanup();
	uint32 GetRowCount() const;
	bool GetRow(uint32 InIndex, GfCreditRowInfo& OutRow) const;

private:
	uint32 RowCount = 0;
	const bin::GfCreditRow* BinRows = nullptr;
	const char* Text = nullptr;
};

MM_NAMESPACE_END()
