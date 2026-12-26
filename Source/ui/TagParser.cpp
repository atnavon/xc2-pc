#include "TagParser.h"

#include "TagConverter.h"

ui::TagParser::TagParser()
{
	ResultBuffer = mm::MallocN<char>(MM_TAG_ALLOC(ui::Mem_Proc), 1024);

	SetBuffer(ResultBuffer, 1024);
}

ui::TagParser::~TagParser()
{
	ReleaseConverters();

	mm::Free(ui::Mem_Proc, ResultBuffer);
}

bool ui::TagParser::StartTag(const char* InName, const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	if (ParseMode == ui::TagParserMode_Default)
	{
		for (ui::TagConverter* Converter : Converters)
		{
			if (mm::String::Equals(InName, Converter->GetTag()))
			{
				mm::InlineVector<mm::Pair<const char*, const char*>, 8> Properties;

				for (uint32 i = 0; i < InPropertyCount; ++i)
				{
					Properties.Add(mm::Pair(InProperties[i].Name, InProperties[i].Value));
				}

				if (const char* Result = Converter->Begin(Properties, UserParam))
				{
					AddString(Result);

					return true;
				}
				else
				{
					return false;
				}
			}
		}
	}
	else if (ParseMode == ui::TagParserMode_TagProperty)
	{
		if (mm::String::Equals(InName, ParseTagName))
		{
			for (uint32 i = 0; i < InPropertyCount; ++i)
			{
				if (mm::String::Equals(InProperties[i].Name, ParsePropertyName))
				{
					ParseResult = InProperties[i].Value;

					return true;
				}
			}
		}
	}
	else if (ParseMode == ui::TagParserMode_Tag)
	{
		if (mm::String::Equals(ParseTagName, InName))
		{
			ParseResult = InName;

			return true;
		}
	}

	return false;
}

bool ui::TagParser::EndTag(const char* InName)
{
	if (ParseMode == ui::TagParserMode_Default)
	{
		for (ui::TagConverter* Converter : Converters)
		{
			if (mm::String::Equals(Converter->GetTag(), InName))
			{
				if (const char* Result = Converter->End())
				{
					AddString(Result);

					return true;
				}
				else
				{
					return false;
				}
			}
		}
	}

	return false;
}

void ui::TagParser::RegisterConverter(ui::TagConverter* InConverter)
{
	if (Converters.IsFull())
	{
		return;
	}

	for (uint32 i = 0; i < Converters.GetSize(); ++i)
	{
		if (mm::String::Equals(Converters[i]->GetTag(), InConverter->GetTag()))
		{
			Converters[i] = InConverter;

			return;
		}
	}

	Converters.Add(InConverter);
}

void ui::TagParser::ReleaseConverters()
{
	for (ui::TagConverter* Converter : Converters)
	{
		mm::Delete(ui::Mem_Proc, Converter);
	}

	Converters.Clear();
}

void ui::TagParser::SetUserParam(uint16 InParam)
{
	UserParam = InParam;
}

void ui::TagParser::Parse(const char* InStr)
{
	if (not InStr)
	{
		return;
	}

	ParseMode = ui::TagParserMode_Default;

	ParseString(InStr);
}

bool ui::TagParser::ParseTag(const char* InStr, const char* InTagName)
{
	if (not InStr)
	{
		return false;
	}

	if (not InTagName)
	{
		return false;
	}

	ParseMode = ui::TagParserMode_Tag;
	ParseTagName = InTagName;
	ParseResult.Clear();

	ParseString(InStr);

	return not ParseResult.IsEmpty();
}

const char* ui::TagParser::ParseTagProperty(const char* InStr, const char* InTagName, const char* InPropertyName)
{
	if (not InStr)
	{
		return nullptr;
	}

	if (not InTagName)
	{
		return nullptr;
	}

	if (not InPropertyName)
	{
		return nullptr;
	}

	ParseMode = ui::TagParserMode_TagProperty;
	ParseTagName = InTagName;
	ParsePropertyName = InPropertyName;
	ParseResult.Clear();

	ParseString(InStr);

	return ParseResult;
}

const char* ui::TagParser::GetResult() const
{
	return ResultBuffer;
}
