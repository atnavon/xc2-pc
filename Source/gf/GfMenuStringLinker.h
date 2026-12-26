#pragma once

#include "gf.h"

#include "mm/InlinePool.h"
#include "mm/InlineVector.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

class GfMenuStringLinker
{
public:
	GfMenuStringLinker();
	~GfMenuStringLinker();
	GfMenuStrHandle RegisterString(const ui::Str& InStr);
	void ReleaseString(GfMenuStrHandle InHandle);
	void AddSelectString(const ui::Str& InStr);
	void ClearSelectStrings();
	const ui::Str& GetString(GfMenuStrHandle InHandle) const;
	const ui::Str& GetSelectString(uint32 InIndex) const;
	uint32 GetSelectStringCount() const;
	bool IsFull() const;

private:
	mm::InlinePool<ui::Str, INT8_MAX, 0> StringPool;
	mm::InlineVector<ui::Str, 8> SelectStrings;
};

MM_NAMESPACE_END()
