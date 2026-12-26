#include "TagParserString.h"

void layer::TagParserString::Begin()
{
	Length = 0;
}

void layer::TagParserString::End()
{
	Buffer[Length] = '\0';
}

void layer::TagParserString::NoTag(const char* InStr, uint32& InOutCursor)
{
	Buffer[Length++] = InStr[InOutCursor];

	InOutCursor++;
}

void layer::TagParserString::IgnoreTag(const char* InStr)
{
	AddString(InStr);
}

void layer::TagParserString::SetBuffer(char* InBuffer, uint32 InSize)
{
	Buffer = InBuffer;
	BufferSize = InSize;
}

void layer::TagParserString::AddString(const char* InStr)
{
	while (char Char = *InStr++)
	{
		Buffer[Length++] = Char;
	}
}
