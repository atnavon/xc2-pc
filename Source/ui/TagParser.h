#pragma once

#include "ui.h"

#include "layer/TagParserString.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

enum TagParserMode : uint32
{
	TagParserMode_Default,
	TagParserMode_TagProperty,
	TagParserMode_Tag,
};

class TagParser : public layer::TagParserString, public mm::PtrSingleton<ui::TagParser>
{
public:
	TagParser();
	virtual ~TagParser() override;
	virtual bool StartTag(const char* InName, const layer::TagProperty* InProperties, uint32 InPropertyCount) override;
	virtual bool EndTag(const char* InName) override;
	void RegisterConverter(ui::TagConverter* InConverter);
	void ReleaseConverters();
	void SetUserParam(uint16 InParam);
	void Parse(const char* InStr);
	bool ParseTag(const char* InStr, const char* InTagName);
	const char* ParseTagProperty(const char* InStr, const char* InTagName, const char* InPropertyName);
	const char* GetResult() const;

	template <typename TType>
	void CreateConverter()
	{
		RegisterConverter(mm::New<TType>(MM_TAG_ALLOC(ui::Mem_Proc)));
	}

private:
	mm::InlineVector<ui::TagConverter*, 16> Converters;
	char* ResultBuffer = nullptr;
	uint16 UserParam = 0;
	ui::TagParserMode ParseMode = ui::TagParserMode_Default;
	const char* ParseTagName = nullptr;
	const char* ParsePropertyName = nullptr;
	mm::Str128 ParseResult;
};

MM_NAMESPACE_END()
