#pragma once

#include "layer.h"

#include "TagParser.h"

MM_NAMESPACE(layer)

struct FontDrawData
{
	const layer::FontFamily* FontFamily;
	uint32 GlyphCount;
	uint32 IconCount;
	layer::FontLineData* Lines;
	uint32 LineCount;
	const char* TextBuffer;
	uint32 TextBufferSize;
	uint32 InstanceDataStride;
	uint32 InstanceDataSize;
	uint32 IconInstanceDataOffset;
	grlib::InstanceBuffer1* InstanceBuffer;
	grlib::Buffer2* ParamsUniformBlock;
	layer::SortObj* SortObj;
};

struct FontLineData
{
	uint32 Size = 0;
	uint16 FirstGlyphIndex = NO_INDEX;
	uint16 LastGlyphIndex = 0;
	uint16 FirstIconIndex = NO_INDEX;
	uint16 LastIconIndex = 0;
};

class FontPlotter : public layer::TagParser
{
public:
	static void FreeDrawData(layer::FontDrawData* InDrawData);

	explicit FontPlotter(layer::ObjFont* InFontObj);
	virtual void Begin() override;
	virtual void NoTag(const char* InStr, uint32& InOutCursor) override;
	virtual bool StartTag(const char* InName, const layer::TagProperty* InProperties, uint32 InPropertyCount) override;
	virtual bool EndTag(const char* InName) override;
	void AddFontCode(uint16 InCode);
	void AddRubyFontCode(uint16 InCode);
	void AddIcon(uint16 InIndex);
	void AddLineBreak();
	void Parse(const char* InStr, bool bInMeasure);
	void StartTagColor(const layer::TagProperty* InProperties, uint32 InPropertyCount);
	void EndTagColor();
	void StartTagRuby(const layer::TagProperty* InProperties, uint32 InPropertyCount);
	void EndTagRuby();
	void StartTagIcon(const layer::TagProperty* InProperties, uint32 InPropertyCount);
	void StartTagWide();
	void StartTagParticle(const layer::TagProperty* InProperties, uint32 InPropertyCount);
	const char16_t* FindParticle(const layer::TagProperty* InProperties, uint32 InPropertyCount) const;
	layer::FontDrawData* Plot(const char* InText);
	void CreateWork();
	void SetupWork();

private:
	struct Instance
	{
		float Size[2];
		float Pos[2];
		float UVSize[2];
		float UVPos[2];
		uint32 Color;
	};

	layer::ObjFont* FontObj = nullptr;
	layer::FontDrawData* DrawData = nullptr;
	const layer::FontFamily* Family = nullptr;
	const layer::FontStyleSet* StyleSet = nullptr;
	const layer::FontIconSet* IconSet = nullptr;
	layer::FontDirection Direction;
	layer::FontAlignHor AlignHor;
	layer::FontAlignVert AlignVert;
	mm::Vec2i16 TextPixelSize = mm::Vec2i16::Zero;
	bool bMeasuring = false;
	bool bWide = false;
	bool bMonospace = false;
	mm::Vec2 Scale = mm::Vec2::Zero;
	uint32 LineMax = 0;
	uint32 LineWidthMax = 0;
	uint32 LineSpacing = 0;
	uint32 CharacterSpacing = 0;
	uint32 GlyphWidth = 0;
	uint32 GlyphHeight = 0;
	uint32 GlyphPadding = 0;
	uint32 FontCodeCount = 0;
	uint32 RubyFontCodeCount = 0;
	uint32 IconCount = 0;
	uint8 CharAxis = 0;
	uint8 LineAxis = 0;
	uint32 LineIndex = 0;
	mm::Vec2i16 TextCurPixelPos = mm::Vec2i16::Zero;
	mm::Col4 Color = mm::Col4(1.0f, 1.0f, 1.0f, 0.0f);
	mm::Col4 PrevColor = mm::Col4(1.0f, 1.0f, 1.0f, 0.0f);
	Instance* GlyphInstanceDataAddr = nullptr;
	Instance* IconInstanceDataAddr = nullptr;
	uint32 GlyphInstanceCount = 0;
	uint32 IconInstanceCount = 0;
	uint16 RubyBuffer[512] = {};
	uint32 RubyLength = 0;
	uint16 LastFontCode = 0;
	mm::Vec2i16 RubyCurPixelPos = mm::Vec2i16::Zero;
};

MM_NAMESPACE_END()
