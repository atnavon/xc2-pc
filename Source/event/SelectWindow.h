#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum SelectWindowFlag : uint8
{
	SelectWindowFlag_Active,
	SelectWindowFlag_COUNT,
};

MM_ENUM_BITMAP(SelectWindowFlag, SelectWindowFlags);

class SelectWindow : public mm::NoCopy
{
public:
	SelectWindow();
	~SelectWindow();
	void Clear();
	void Update();
	void Close();
	int32 GetResult() const;
	void Open(event::SelectType InType, uint32 InTextId, const uint32* InItemTextIds, uint32 InItemCount, const bdat::Sheet* InTextSheet, GfObjHandle InTalkerGameObjHandle);

private:
	event::SelectWindowFlags Flags;
	GfMenuCallContext* CallContext = nullptr;
	int32 Result = 0;
};

MM_NAMESPACE_END()
