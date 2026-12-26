#include "GfMenuStringLinker.h"

GfMenuStringLinker::GfMenuStringLinker()
{
}

GfMenuStringLinker::~GfMenuStringLinker()
{
}

GfMenuStrHandle GfMenuStringLinker::RegisterString(const ui::Str& InStr)
{
	MM_ASSERT(not StringPool.IsFull());

	ui::Str* Str = StringPool.Allocate(InStr);

	GfMenuStrHandle Handle;

	Handle.Index = StringPool.GetIndex(Str);

	return Handle;
}

void GfMenuStringLinker::ReleaseString(GfMenuStrHandle InHandle)
{
	if (not InHandle)
	{
		return;
	}

	MM_ASSERT(StringPool.IsValidIndex(InHandle.Index));

	StringPool.Free(StringPool.GetItem(InHandle.Index));
}

void GfMenuStringLinker::AddSelectString(const ui::Str& InStr)
{
	if (not SelectStrings.IsFull())
	{
		SelectStrings.Add(InStr);
	}
}

void GfMenuStringLinker::ClearSelectStrings()
{
	SelectStrings.Clear();
}

const ui::Str& GfMenuStringLinker::GetString(GfMenuStrHandle InHandle) const
{
	if (not InHandle)
	{
		return ui::Str::Null();
	}

	return *StringPool.GetItem(InHandle.Index);
}

const ui::Str& GfMenuStringLinker::GetSelectString(uint32 InIndex) const
{
	return SelectStrings[InIndex];
}

uint32 GfMenuStringLinker::GetSelectStringCount() const
{
	return SelectStrings.GetSize();
}

bool GfMenuStringLinker::IsFull() const
{
	return StringPool.IsFull();
}
