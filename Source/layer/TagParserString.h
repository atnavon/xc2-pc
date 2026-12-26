#pragma once

#include "layer.h"

#include "TagParser.h"

MM_NAMESPACE(layer)

class TagParserString : public layer::TagParser
{
public:
	virtual void Begin() override;
	virtual void End() override;
	virtual void NoTag(const char* InStr, uint32& InOutCursor) override;
	virtual void IgnoreTag(const char* InStr) override;
	void SetBuffer(char* InBuffer, uint32 InSize);
	void AddString(const char* InStr);

protected:
	char* Buffer = nullptr;
	uint32 BufferSize = 0;
	uint32 Length = 0;
};

MM_NAMESPACE_END()
