#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

struct TagProperty
{
	const char* Name;
	const char* Value;
};

class TagParser : public mm::NoCopy
{
public:
	TagParser();
	virtual ~TagParser();
	virtual void Begin();
	virtual void End();
	virtual void NoTag(const char* InStr, uint32& InOutCursor);
	virtual bool StartTag(const char* InName, const layer::TagProperty* InProperties, uint32 InPropertyCount);
	virtual bool EndTag(const char* InName);
	virtual void IgnoreTag(const char* InStr);
	void ParseString(const char* InStr);
	uint32 CalcStringLength(const char* InStr) const;
	uint16 Utf8ToUtf16(const char* InStr, uint32& OutLength) const;
	void InternalParseString(const char* InStr);
	void InternalParseTag(const char* InStr, char* OutFullTag, uint32& OutLength, const char*& OutTagName, bool& bOutTagEnd, char* PropertyBuffer, layer::TagProperty* OutProperties, uint32& OutPropertyCount);
};

MM_NAMESPACE_END()
