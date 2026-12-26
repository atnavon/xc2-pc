#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum TextWindowFlag : uint8
{
	TextWindowFlag_Active,
	TextWindowFlag_End,
	TextWindowFlag_COUNT,
};

MM_ENUM_BITMAP(TextWindowFlag, TextWindowFlags);

class TextWindow : public mm::NoCopy
{
public:
	TextWindow();
	~TextWindow();
	void Clear();
	void Update();
	void Write(const char* InText, const char* InTalkerName, const bdat::Sheet* InTextSheet, uint32 InTextId, GfObjHandle InTalkerGameObjHandle);
	void Erase();
	bool IsWriting() const;

private:
	event::TextWindowFlags Flags;
	float EndRemaining = 0.0f;
	GfMenuCallContext* CallContext = nullptr;
	GfObjHandle TalkerGameObjHandle;
	mm::Str256 Text;
	mm::Str256 TalkerName;
};

MM_NAMESPACE_END()
