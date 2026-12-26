#include "TagParser.h"

layer::TagParser::TagParser()
{
}

layer::TagParser::~TagParser()
{
}

void layer::TagParser::Begin()
{
}

void layer::TagParser::End()
{
}

void layer::TagParser::NoTag(const char* InStr, uint32& InOutCursor)
{
}

bool layer::TagParser::StartTag(const char* InName, const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	return false;
}

bool layer::TagParser::EndTag(const char* InName)
{
	return false;
}

void layer::TagParser::IgnoreTag(const char* InStr)
{
}

void layer::TagParser::ParseString(const char* InStr)
{
	Begin();
	InternalParseString(InStr);
	End();
}

uint32 layer::TagParser::CalcStringLength(const char* InStr) const
{
	uint32 Cursor = 0;
	uint32 Length = 0;

	while (uint8 Char = InStr[Cursor])
	{
		if ((Char & 0x80) == 0x0)
		{
			Cursor += 1;
		}
		else if ((Char & 0xE0) == 0xC0)
		{
			Cursor += 2;
		}
		else if ((Char & 0xF0) == 0xE0)
		{
			Cursor += 3;
		}
		else if ((Char & 0xF8) == 0xF0)
		{
			Cursor += 4;
		}
		else
		{
			Cursor += 1;
		}

		Length++;
	}

	return Length;
}

uint16 layer::TagParser::Utf8ToUtf16(const char* InStr, uint32& OutLength) const
{
	if ((InStr[0] & 0x80) == 0x0)
	{
		OutLength = 1;

		return InStr[0];
	}

	if ((InStr[0] & 0xE0) == 0xC0)
	{
		OutLength = 2;

		return ((InStr[0] & 0x1F) << 6) | (InStr[1] & 0x3F);
	}

	if ((InStr[0] & 0xF0) == 0xE0)
	{
		OutLength = 3;

		return ((InStr[0] & 0xF) << 12) | ((InStr[1] & 0x3F) << 6) | (InStr[2] & 0x3F);
	}

	if ((InStr[0] & 0xF8) == 0xF0)
	{
		OutLength = 4;

		return ' ';
	}

	OutLength = 1;

	return ' ';
}

void layer::TagParser::InternalParseString(const char* InStr)
{
	uint32 Cursor = 0;
	bool bEscape = false;
	layer::TagProperty Properties[16];
	uint32 PropertyCount = 0;

	while (char Char = InStr[Cursor])
	{
		if (bEscape)
		{
			bEscape = false;
			NoTag(InStr, Cursor);
		}
		else if (Char == '\\')
		{
			bEscape = true;
			NoTag(InStr, Cursor);
		}
		else if (Char == '[')
		{
			char FullTag[1024];
			char PropertyBuffer[1024];
			const char* TagName;
			uint32 Length;
			bool bTagEnd;

			FullTag[0] = Char;

			InternalParseTag(&InStr[Cursor + 1], &FullTag[1], Length, TagName, bTagEnd, PropertyBuffer, Properties, PropertyCount);

			Cursor += Length;

			if (TagName)
			{
				if (bTagEnd)
				{
					if (not EndTag(TagName))
					{
						IgnoreTag(FullTag);
					}
				}
				else
				{
					if (not StartTag(TagName, Properties, PropertyCount))
					{
						IgnoreTag(FullTag);
					}
				}
			}
			else
			{
				IgnoreTag(FullTag);
			}
		}
		else
		{
			NoTag(InStr, Cursor);
		}
	}
}

void layer::TagParser::InternalParseTag(const char* InStr, char* OutFullTag, uint32& OutLength, const char*& OutTagName, bool& bOutTagEnd, char* PropertyBuffer, layer::TagProperty* OutProperties, uint32& OutPropertyCount)
{
	OutLength = 0;
	OutTagName = nullptr;
	bOutTagEnd = false;
	OutPropertyCount = 0;

	uint32 Cursor = 0;
	uint32 TableBufferCursor = 0;
	uint32 PropertyStartIndex = 0;
	uint32 TagState = 0;

	while (InStr[Cursor])
	{
		char Char = InStr[Cursor++];

		OutFullTag[OutLength++] = Char;

		if (Cursor == 1 and Char == '/')
		{
			bOutTagEnd = true;
		}
		else if (mm::OneOf(Char, '=', ' '))
		{
			if (PropertyStartIndex != TableBufferCursor)
			{
				PropertyBuffer[TableBufferCursor++] = '\0';

				if (TagState == 2)
				{
					OutProperties[OutPropertyCount++].Value = &PropertyBuffer[PropertyStartIndex];
					TagState = 1;
				}
				else if (TagState == 1)
				{
					OutProperties[OutPropertyCount].Name = &PropertyBuffer[PropertyStartIndex];
					TagState = 2;
				}
				else if (TagState == 0)
				{
					OutTagName = &PropertyBuffer[PropertyStartIndex];
					TagState = 1;
				}

				PropertyStartIndex = TableBufferCursor;
			}
		}
		else if (Char == ']')
		{
			break;
		}
		else
		{
			PropertyBuffer[TableBufferCursor++] = Char;
		}
	}

	if (PropertyStartIndex != TableBufferCursor)
	{
		PropertyBuffer[TableBufferCursor] = '\0';

		if (TagState == 2)
		{
			OutProperties[OutPropertyCount++].Value = &PropertyBuffer[PropertyStartIndex];
		}
		else if (TagState == 0)
		{
			OutTagName = &PropertyBuffer[PropertyStartIndex];
		}
	}

	OutFullTag[OutLength++] = '\0';
}
