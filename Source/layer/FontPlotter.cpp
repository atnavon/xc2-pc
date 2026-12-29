#include "FontPlotter.h"

#include "FontBinary.h"
#include "FontFamily.h"
#include "FontIconSet.h"
#include "FontStyleSet.h"
#include "ObjFont.h"
#include "ObjUtil.h"
#include "SortObj.h"

#include "grlib/Buffer2.h"
#include "grlib/InstanceBuffer1.h"

#include "mm/PackedBufferBuilder.h"

void layer::FontPlotter::FreeDrawData(layer::FontDrawData* InDrawData)
{
	if (not InDrawData)
	{
		return;
	}

	mm::Destruct(InDrawData->SortObj);
	mm::Destruct(InDrawData->ParamsUniformBlock);
	mm::Destruct(InDrawData->InstanceBuffer);
	mm::Free(Mem_Graphics, InDrawData);
}

layer::FontPlotter::FontPlotter(layer::ObjFont* InFontObj)
{
	FontObj = InFontObj;
	Family = InFontObj->GetFamily();
	StyleSet = InFontObj->GetStyleSet();
	IconSet = InFontObj->GetIconSet();
	Direction = InFontObj->GetDirection();
	AlignHor = InFontObj->GetAlignHor();
	AlignVert = InFontObj->GetAlignVert();
	CharAxis = (Direction == layer::FontDirection_HorizontalLeftToRight) ? 0 : 1;
	LineAxis = (Direction == layer::FontDirection_HorizontalLeftToRight) ? 1 : 0;

	const layer::bin::FontStyle* BinStyle = StyleSet->GetBinStyle(InFontObj->GetStyleIndex());

	bMonospace = BinStyle->Flags & layer::bin::FontStyleFlag_Monospace;
	Scale = StyleSet->GetScale(InFontObj->GetStyleIndex());
	LineMax = BinStyle->LineMax;
	LineWidthMax = BinStyle->LineWidthMax;
	LineSpacing = BinStyle->LineSpacing;
	CharacterSpacing = BinStyle->CharacterSpacing;

	const layer::bin::FontInfoData* BinFamilyInfo = Family->GetBinInfoData();

	GlyphPadding = (Family->GetGlyphPadding());
	GlyphWidth = (BinFamilyInfo->GlyphWidth);
	GlyphHeight = (BinFamilyInfo->GlyphHeight);
}

void layer::FontPlotter::Begin()
{
	TextCurPixelPos = mm::Vec2i16::Zero;
	LineIndex = 0;
	RubyLength = 0;
	LastFontCode = 0;
}

void layer::FontPlotter::NoTag(const char* InStr, uint32& InOutCursor)
{
	if (InStr[InOutCursor] == '\n')
	{
		if (InStr[InOutCursor + 1] == '\r')
		{
			InOutCursor += 2;
		}
		else
		{
			InOutCursor += 1;
		}

		if (bMeasuring)
		{
			LineIndex++;
		}
		else
		{
			AddLineBreak();
		}
	}
	else
	{
		if (InStr[InOutCursor] == '\\')
		{
			InOutCursor += 1;
		}

		uint32 Length;
		uint16 FontCode = Utf8ToUtf16(&InStr[InOutCursor], Length);

		InOutCursor += Length;

		if (FontCode > ' ' and not mm::OneOf(FontCode, 0x7F, 0x3000))
		{
			LastFontCode = FontCode;
		}

		if (bMeasuring)
		{
			FontCodeCount++;
		}
		else
		{
			AddFontCode(FontCode);
		}
	}
}

static constexpr const char* ColorTagName = "System:Color";
static constexpr const char* RubyTagName = "System:Ruby";
static constexpr const char* IconTagName = "ML:icon";
static constexpr const char* WideTagName = "ML:wide";
static constexpr const char* ParticleTagName = "KR:Perticle";

static constexpr uint16 HANGUL_START = 0xAC00;
static constexpr uint16 HANGUL_END = 0xD7A3;
static constexpr uint32 HANGUL_FINAL_COUNT = 28;
static constexpr uint32 HANGUL_FINAL_RIEUL = 8;

enum FontParticleType : uint8
{
	FontParticleType_Ha,
	FontParticleType_Wo,
	FontParticleType_Ga,
	FontParticleType_To,
	FontParticleType_Ni,
	FontParticleType_Ya,
	FontParticleType_San,
};

struct FontParticle
{
	const char* Name;
	const char16_t* AfterVowel;
	const char16_t* AfterConsonant;
};

static constexpr FontParticle FontParticles[] =
{
	{ "ha", u"\uB294", u"\uC740" },
	{ "wo", u"\uB97C", u"\uC744" },
	{ "ga", u"\uAC00", u"\uC774" },
	{ "to", u"\uC640", u"\uACFC" },
	{ "ni", u"\uB85C", u"\uC73C\uB85C" },
	{ "ya", u"", u"\uC774" },
	{ "san", u"\uC57C", u"\uC544" },
};

bool layer::FontPlotter::StartTag(const char* InName, const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	if (bMeasuring)
	{
		if (mm::String::Equals(InName, RubyTagName, true))
		{
			RubyFontCodeCount += CalcStringLength(InProperties[0].Value);
		}
		else if (mm::String::Equals(InName, IconTagName, true))
		{
			IconCount++;
		}
		else if (mm::String::Equals(InName, ParticleTagName, true))
		{
			for (const char16_t* Particle = FindParticle(InProperties, InPropertyCount); *Particle; Particle++)
			{
				FontCodeCount++;
			}
		}
	}
	else
	{
		if (mm::String::Equals(InName, ColorTagName, true))
		{
			StartTagColor(InProperties, InPropertyCount);
		}
		else if (mm::String::Equals(InName, RubyTagName, true))
		{
			StartTagRuby(InProperties, InPropertyCount);
		}
		else if (mm::String::Equals(InName, IconTagName, true))
		{
			StartTagIcon(InProperties, InPropertyCount);
		}
		else if (mm::String::Equals(InName, WideTagName, true))
		{
			StartTagWide();
		}
		else if (mm::String::Equals(InName, ParticleTagName, true))
		{
			StartTagParticle(InProperties, InPropertyCount);
		}
	}

	return true;
}

bool layer::FontPlotter::EndTag(const char* InName)
{
	if (not bMeasuring)
	{
		if (mm::String::Equals(InName, ColorTagName, true))
		{
			EndTagColor();
		}
		else if (mm::String::Equals(InName, RubyTagName, true))
		{
			EndTagRuby();
		}
	}

	return true;
}

void layer::FontPlotter::AddFontCode(uint16 InCode)
{
	if (LineIndex >= LineMax)
	{
		return;
	}

	uint16 GlyphIndex = Family->FindGlyph(InCode);
	const layer::bin::FontGlyph* BinGlyph = Family->GetBinGlyph(GlyphIndex);
	const layer::bin::FontInfoData* BinFamilyInfo = Family->GetBinInfoData();
	mm::Vec2 GlyphSize(GlyphWidth, GlyphHeight);

	if (not bMonospace)
	{
		GlyphSize.X = BinGlyph->Width;
	}

	float GlyphSpacingWidth;
	float GlyphSpacingHeight;

	if (Direction == layer::FontDirection_HorizontalLeftToRight)
	{
		GlyphSpacingWidth = GlyphSize.X - GlyphPadding;
		GlyphSpacingHeight = GlyphSize.Y - GlyphPadding;
	}
	else
	{
		GlyphSpacingWidth = GlyphWidth - GlyphPadding;
		GlyphSpacingHeight = GlyphHeight - GlyphPadding;
	}

	mm::Vec2 Size = GlyphSize * Scale;
	mm::Vec2 SpacingSize = mm::Vec2(GlyphSpacingWidth, GlyphSpacingHeight) * Scale;

	if (bWide)
	{
		Size[CharAxis] *= 2.0f;
		SpacingSize[CharAxis] *= 2.0f;

		bWide = false;
	}

	Instance* Instance = &GlyphInstanceDataAddr[GlyphInstanceCount];

	Instance->Size[0] = Size.X;
	Instance->Size[1] = Size.Y;
	Instance->Pos[0] = TextCurPixelPos.X;
	Instance->Pos[1] = TextCurPixelPos.Y;

	uint32 BaseU = (GlyphIndex % BinFamilyInfo->WidthGlyphCount) + BinFamilyInfo->GlyphWidth * (GlyphIndex % BinFamilyInfo->WidthGlyphCount) + 1;
	uint32 BaseV = (GlyphIndex / BinFamilyInfo->WidthGlyphCount) + BinFamilyInfo->GlyphHeight * (GlyphIndex / BinFamilyInfo->WidthGlyphCount) + 1;

	if (bMonospace)
	{
		Instance->UVSize[0] = Family->GetGlyphUVSize().X;
		Instance->UVSize[1] = Family->GetGlyphUVSize().Y;
		Instance->UVPos[0] = mm::Math::FDiv(BaseU, BinFamilyInfo->TextureWidth);
		Instance->UVPos[1] = mm::Math::FDiv(BaseV, BinFamilyInfo->TextureHeight);
	}
	else
	{
		Instance->UVSize[0] = mm::Math::FDiv(BinGlyph->Width, BinFamilyInfo->TextureWidth);
		Instance->UVSize[1] = Family->GetGlyphUVSize().Y;
		Instance->UVPos[0] = mm::Math::FDiv(BaseU + BinGlyph->Offset, BinFamilyInfo->TextureWidth);
		Instance->UVPos[1] = mm::Math::FDiv(BaseV, BinFamilyInfo->TextureHeight);
	}

	Instance->Color = mm::Col4::RGBA(Color);

	if (TextCurPixelPos[CharAxis] + mm::Math::Trunc(SpacingSize[CharAxis]) > (int32)LineWidthMax)
	{
		return;
	}

	TextCurPixelPos[CharAxis] += SpacingSize[CharAxis] + CharacterSpacing;

	TextPixelSize[CharAxis] = mm::Math::Max(TextPixelSize[CharAxis], TextCurPixelPos[CharAxis]);
	TextPixelSize[LineAxis] = mm::Math::Max(TextPixelSize[LineAxis], TextCurPixelPos[LineAxis] + SpacingSize[LineAxis] + LineSpacing);

	layer::FontLineData& Line = DrawData->Lines[LineIndex];

	Line.Size = TextCurPixelPos[CharAxis];

	if (Line.FirstGlyphIndex == NO_INDEX)
	{
		Line.FirstGlyphIndex = GlyphInstanceCount;
	}

	Line.LastGlyphIndex = GlyphInstanceCount;

	GlyphInstanceCount++;
}

void layer::FontPlotter::AddRubyFontCode(uint16 InCode)
{
	uint16 GlyphIndex = Family->FindGlyph(InCode);
	const layer::bin::FontInfoData* BinFamilyInfo = Family->GetBinInfoData();
	mm::Vec2 GlyphSize(GlyphWidth, GlyphHeight);
	float GlyphSpacingWidth = GlyphWidth - GlyphPadding;
	float GlyphSpacingHeight = GlyphHeight - GlyphPadding;

	mm::Vec2 Size = GlyphSize * Scale * StyleSet->GetRubyScale();
	mm::Vec2 SpacingSize = mm::Vec2(GlyphSpacingWidth, GlyphSpacingHeight) * Scale * StyleSet->GetRubyScale();

	Instance* Instance = &GlyphInstanceDataAddr[GlyphInstanceCount];

	Instance->Size[0] = Size.X;
	Instance->Size[1] = Size.Y;

	if (Direction == layer::FontDirection_HorizontalLeftToRight)
	{
		Instance->Pos[0] = RubyCurPixelPos.X;
		Instance->Pos[1] = (RubyCurPixelPos.Y - Size.Y) + (GlyphPadding * Scale.Y);
	}
	else if (Direction == layer::FontDirection_VerticalLeftToRight)
	{
		Instance->Pos[0] = (RubyCurPixelPos.X - Size.X) - (GlyphPadding * Scale.X);
		Instance->Pos[1] = RubyCurPixelPos.Y;
	}
	else
	{
		Instance->Pos[0] = RubyCurPixelPos.X;
		Instance->Pos[1] = RubyCurPixelPos.Y;
	}

	uint32 BaseU = (GlyphIndex % BinFamilyInfo->WidthGlyphCount) + BinFamilyInfo->GlyphWidth * (GlyphIndex % BinFamilyInfo->WidthGlyphCount) + 1;
	uint32 BaseV = (GlyphIndex / BinFamilyInfo->WidthGlyphCount) + BinFamilyInfo->GlyphHeight * (GlyphIndex / BinFamilyInfo->WidthGlyphCount) + 1;

	Instance->UVSize[0] = Family->GetGlyphUVSize().X;
	Instance->UVSize[1] = Family->GetGlyphUVSize().Y;
	Instance->UVPos[0] = mm::Math::FDiv(BaseU, BinFamilyInfo->TextureWidth);
	Instance->UVPos[1] = mm::Math::FDiv(BaseV, BinFamilyInfo->TextureHeight);
	Instance->Color = mm::Col4::RGBA(Color);

	RubyCurPixelPos[CharAxis] += SpacingSize[CharAxis];

	layer::FontLineData& Line = DrawData->Lines[LineIndex];

	if (Line.FirstGlyphIndex == NO_INDEX)
	{
		Line.FirstGlyphIndex = GlyphInstanceCount;
	}

	Line.LastGlyphIndex = GlyphInstanceCount;

	GlyphInstanceCount++;
}

void layer::FontPlotter::AddIcon(uint16 InIndex)
{
	if (not IconSet)
	{
		return;
	}

	if (LineIndex >= LineMax)
	{
		return;
	}

	mm::Vec2 IconSize = IconSet->GetSize(InIndex);
	mm::Vec2 IconUVSize = IconSet->GetUVSize(InIndex);
	mm::Vec2 IconUVPos = IconSet->GetUVPos(InIndex);
	mm::Vec2 Size = IconSize * Scale.Y;
	mm::Vec2 SpacingSize = IconSize * Scale.Y;

	Instance* Instance = &IconInstanceDataAddr[IconInstanceCount];

	Instance->Size[0] = Size.X;
	Instance->Size[1] = Size.Y;

	if (Direction == layer::FontDirection_HorizontalLeftToRight)
	{
		Instance->Pos[0] = TextCurPixelPos.X;
		Instance->Pos[1] = TextCurPixelPos.Y + ((GlyphHeight * Scale.Y) - Size.Y) * 0.5f;
	}
	else
	{
		Instance->Pos[0] = TextCurPixelPos.X + ((GlyphWidth * Scale.X) - Size.X) * 0.5f;
		Instance->Pos[1] = TextCurPixelPos.Y;
	}

	Instance->UVSize[0] = IconUVSize.X;
	Instance->UVSize[1] = IconUVSize.Y;
	Instance->UVPos[0] = IconUVPos.X;
	Instance->UVPos[1] = IconUVPos.Y;

	Instance->Color = mm::Col4::RGBA(Color);

	if (TextCurPixelPos[CharAxis] + mm::Math::Trunc(SpacingSize[CharAxis]) > (int32)LineWidthMax)
	{
		return;
	}

	TextCurPixelPos[CharAxis] += SpacingSize[CharAxis] + CharacterSpacing;

	TextPixelSize[CharAxis] = mm::Math::Max(TextPixelSize[CharAxis], TextCurPixelPos[CharAxis]);
	TextPixelSize[LineAxis] = mm::Math::Max(TextPixelSize[LineAxis], TextCurPixelPos[LineAxis] + SpacingSize[LineAxis] + LineSpacing);

	layer::FontLineData& Line = DrawData->Lines[LineIndex];

	Line.Size = TextCurPixelPos[CharAxis];

	if (Line.FirstIconIndex == NO_INDEX)
	{
		Line.FirstIconIndex = IconInstanceCount;
	}

	Line.LastIconIndex = IconInstanceCount;

	IconInstanceCount++;
}

void layer::FontPlotter::AddLineBreak()
{
	if (Direction == layer::FontDirection_HorizontalLeftToRight)
	{
		TextCurPixelPos.X = 0;
		TextCurPixelPos.Y += mm::Math::Trunc((GlyphHeight - GlyphPadding) * Scale.Y) + LineSpacing;
	}
	else if (Direction == layer::FontDirection_VerticalLeftToRight)
	{
		TextCurPixelPos.X += mm::Math::Trunc((GlyphWidth - GlyphPadding) * Scale.X) + LineSpacing;
		TextCurPixelPos.Y = 0;
	}
	else if (Direction == layer::FontDirection_VerticalRightToLeft)
	{
		TextCurPixelPos.X -= mm::Math::Trunc((GlyphWidth - GlyphPadding) * Scale.X) + LineSpacing;
		TextCurPixelPos.Y = 0;
	}

	LineIndex++;
}

void layer::FontPlotter::Parse(const char* InStr, bool bInMeasure)
{
	bMeasuring = bInMeasure;

	ParseString(InStr);
}

void layer::FontPlotter::StartTagColor(const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	if (not InPropertyCount)
	{
		return;
	}

	mm::Col3 NewColor;

	if (not StyleSet->GetColor(InProperties[0].Value, NewColor))
	{
		return;
	}

	PrevColor = Color;
	Color = mm::Col4(NewColor, 1.0f);
}

void layer::FontPlotter::EndTagColor()
{
	Color = PrevColor;
}

void layer::FontPlotter::StartTagRuby(const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	if (not InPropertyCount)
	{
		return;
	}

	RubyLength = 0;

	uint32 Cursor = 0;

	while (InProperties->Value[Cursor])
	{
		uint32 Length;

		RubyBuffer[RubyLength++] = Utf8ToUtf16(&InProperties->Value[Cursor], Length);
		Cursor += Length;
	}

	if (not RubyLength)
	{
		return;
	}

	RubyCurPixelPos = TextCurPixelPos;

	if (Direction == layer::FontDirection_VerticalRightToLeft)
	{
		RubyCurPixelPos.X += mm::Math::Trunc((GlyphWidth - GlyphPadding) * Scale.X);
	}
}

void layer::FontPlotter::EndTagRuby()
{
	if (not RubyLength)
	{
		return;
	}

	if (TextCurPixelPos[CharAxis] <= RubyCurPixelPos[CharAxis])
	{
		return;
	}

	uint32 RubyPixelPosChar = RubyCurPixelPos[CharAxis];
	uint32 RubyPixelSpaceChar = TextCurPixelPos[CharAxis] - RubyCurPixelPos[CharAxis];

	for (uint32 i = 0; i < RubyLength; ++i)
	{
		AddRubyFontCode(RubyBuffer[i]);
	}

	float RubyAllGlyphsSize = (RubyCurPixelPos[CharAxis] - RubyPixelPosChar);

	if (RubyPixelSpaceChar > RubyAllGlyphsSize)
	{
		float RubyGlyphSpacing = (RubyPixelSpaceChar - RubyAllGlyphsSize) / (RubyLength + 1.0f);

		for (uint32 i = 0; i < RubyLength; ++i)
		{
			Instance* Instance = &GlyphInstanceDataAddr[GlyphInstanceCount - RubyLength + i];

			Instance->Pos[CharAxis] += (RubyGlyphSpacing * (i + 1));
		}
	}

	RubyLength = 0;
}

void layer::FontPlotter::StartTagIcon(const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	if (not InPropertyCount)
	{
		return;
	}

	uint32 IconIndex;

	if (not StyleSet->GetIcon(InProperties[0].Value, IconIndex))
	{
		return;
	}

	AddIcon(IconIndex);
}

void layer::FontPlotter::StartTagWide()
{
	bWide = true;
}

void layer::FontPlotter::StartTagParticle(const layer::TagProperty* InProperties, uint32 InPropertyCount)
{
	for (const char16_t* Particle = FindParticle(InProperties, InPropertyCount); *Particle; Particle++)
	{
		AddFontCode(*Particle);
	}
}

const char16_t* layer::FontPlotter::FindParticle(const layer::TagProperty* InProperties, uint32 InPropertyCount) const
{
	for (uint32 i = 0; i < InPropertyCount; ++i)
	{
		if (not mm::String::Equals(InProperties[i].Name, "char"))
		{
			continue;
		}

		for (uint32 j = 0; j < mm::CountOf(FontParticles); ++j)
		{
			if (not mm::String::Equals(InProperties[i].Value, FontParticles[j].Name))
			{
				continue;
			}

			bool bAfterConsonant = false;

			if (LastFontCode >= HANGUL_START and LastFontCode <= HANGUL_END)
			{
				uint32 Final = (LastFontCode - HANGUL_START) % HANGUL_FINAL_COUNT;

				bAfterConsonant = Final != 0 and (Final != HANGUL_FINAL_RIEUL or j != FontParticleType_Ni);
			}
			else if (j == FontParticleType_Ni)
			{
				bAfterConsonant = mm::OneOf(LastFontCode, '0', '3', '6');
			}
			else
			{
				bAfterConsonant = mm::OneOf(LastFontCode, '0', '1', '3', '6', '7', '8');
			}

			return bAfterConsonant ? FontParticles[j].AfterConsonant : FontParticles[j].AfterVowel;
		}
	}

	return u"";
}

layer::FontDrawData* layer::FontPlotter::Plot(const char* InText)
{
	Parse(InText, true);

	if (not (FontCodeCount + RubyFontCodeCount + IconCount))
	{
		return nullptr;
	}

	CreateWork();
	Parse(InText, false);
	SetupWork();

	return DrawData;
}

void layer::FontPlotter::CreateWork()
{
	mm::PackedBufferBuilder Builder;

	Builder.Reserve<layer::SortObj>();
	Builder.Reserve<layer::FontDrawData>();
	Builder.Reserve<grlib::InstanceBuffer1>();
	Builder.Reserve<grlib::Buffer2>();
	Builder.Reserve<layer::FontLineData>(LineIndex + 1);

	Builder.Allocate(MM_TAG_ALLOC(Mem_Graphics));

	DrawData = Builder.Add<layer::FontDrawData>();
	DrawData->FontFamily = Family;
	DrawData->SortObj = Builder.Add<layer::SortObj>(FontObj);
	DrawData->InstanceBuffer = Builder.Add<grlib::InstanceBuffer1>();
	DrawData->ParamsUniformBlock = Builder.Add<grlib::Buffer2>();
	DrawData->IconCount = IconCount;
	DrawData->Lines = Builder.AddMany<layer::FontLineData>(LineIndex + 1);
	DrawData->LineCount = LineIndex + 1;
	DrawData->GlyphCount = FontCodeCount + RubyFontCodeCount;
	DrawData->InstanceDataStride = sizeof(Instance);
	DrawData->InstanceDataSize = (FontCodeCount + RubyFontCodeCount + IconCount) * sizeof(Instance);
	DrawData->IconInstanceDataOffset = (FontCodeCount + RubyFontCodeCount) * sizeof(Instance);

	DrawData->ParamsUniformBlock->Initialize(layer::ObjUtil::GetUniformBlockSize(5), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	DrawData->InstanceBuffer->Initialize(DrawData->InstanceDataSize, grlib::BufferAccessFlag_Write | grlib::BufferAccessFlag_Read);

	void* InstanceDataAddr = DrawData->InstanceBuffer->BeginWrite();

	GlyphInstanceDataAddr = mm::Cast<Instance>(InstanceDataAddr);
	IconInstanceDataAddr = mm::Mem::Offset<Instance>(InstanceDataAddr, DrawData->IconInstanceDataOffset);
}

void layer::FontPlotter::SetupWork()
{
	uint32 NonEmptyLineCount = 0;

	for (uint32 i = 0; i <= LineIndex; ++i)
	{
		if (DrawData->Lines[i].Size)
		{
			NonEmptyLineCount++;
		}
	}

	float LineGlyphSize;

	if (Direction == layer::FontDirection_HorizontalLeftToRight)
	{
		LineGlyphSize = GlyphHeight;
	}
	else
	{
		LineGlyphSize = GlyphWidth;
	}

	float LineSize = (LineGlyphSize - GlyphPadding);

	if (Direction == layer::FontDirection_HorizontalLeftToRight)
	{
		LineSize *= Scale.Y;
	}
	else
	{
		LineSize *= Scale.X;
	}

	mm::Vec2 TextSize;

	TextSize[CharAxis] = LineWidthMax;
	TextSize[LineAxis] = (LineSize * LineMax) + (LineSpacing * (LineMax - 1));

	mm::Vec2i16 TextPixelPos = mm::Vec2i16::Zero;

	if (AlignHor != layer::FontAlignHor_Left or AlignVert != layer::FontAlignVert_Bottom)
	{
		mm::Vec2 AlignOffset = mm::Vec2::Zero;

		if (AlignVert != layer::FontAlignVert_Bottom)
		{
			float LineArea = (LineSize * NonEmptyLineCount) + (LineSpacing * (NonEmptyLineCount - 1));

			if (AlignVert == layer::FontAlignVert_Top)
			{
				AlignOffset[LineAxis] = TextSize[LineAxis] - LineArea;
			}
			else if (AlignVert == layer::FontAlignVert_Center)
			{
				AlignOffset[LineAxis] = (TextSize[LineAxis] - LineArea) * 0.5f;
			}
		}

		TextPixelPos[LineAxis] = mm::Math::Trunc(AlignOffset[LineAxis]);

		bool bFirstAlignedLine = true;

		for (uint32 i = 0; i <= LineIndex; ++i)
		{
			const layer::FontLineData& Line = DrawData->Lines[i];

			if (not Line.Size)
			{
				continue;
			}

			if (AlignHor == layer::FontAlignHor_Right)
			{
				AlignOffset[CharAxis] = TextSize[CharAxis] - Line.Size;
			}
			else if (AlignHor == layer::FontAlignHor_Center)
			{
				AlignOffset[CharAxis] = (TextSize[CharAxis] - Line.Size) * 0.5f;
			}

			if (AlignOffset[CharAxis] <= 0.0f and AlignOffset[LineAxis] <= 0.0f)
			{
				bFirstAlignedLine = false;

				continue;
			}

			if (bFirstAlignedLine)
			{
				TextPixelPos[CharAxis] = mm::Math::Trunc(AlignOffset[CharAxis]);
			}
			else
			{
				TextPixelPos[CharAxis] = mm::Math::Min(TextPixelPos[CharAxis], mm::Math::Trunc(AlignOffset[CharAxis]));
			}

			if (Line.FirstGlyphIndex != NO_INDEX)
			{
				for (uint32 j = Line.FirstGlyphIndex; j <= Line.LastGlyphIndex; ++j)
				{
					Instance* Instance = &GlyphInstanceDataAddr[j];

					Instance->Pos[0] += AlignOffset.X;
					Instance->Pos[1] += AlignOffset.Y;
				}
			}

			if (Line.FirstIconIndex != NO_INDEX)
			{
				for (uint32 j = Line.FirstIconIndex; j <= Line.LastIconIndex; ++j)
				{
					Instance* Instance = &IconInstanceDataAddr[j];

					Instance->Pos[0] += AlignOffset.X;
					Instance->Pos[1] += AlignOffset.Y;
				}
			}

			bFirstAlignedLine = false;
		}
	}

	mm::Vec2 RescaleFactor = mm::Vec2::One / TextSize;

	for (uint32 i = 0; i < GlyphInstanceCount; ++i)
	{
		Instance* Instance = &GlyphInstanceDataAddr[i];

		Instance->Pos[0] *= RescaleFactor.X;
		Instance->Pos[1] *= RescaleFactor.Y;
		Instance->Size[0] *= RescaleFactor.X;
		Instance->Size[1] *= RescaleFactor.Y;
	}

	for (uint32 i = 0; i < IconInstanceCount; ++i)
	{
		Instance* Instance = &IconInstanceDataAddr[i];

		Instance->Pos[0] *= RescaleFactor.X;
		Instance->Pos[1] *= RescaleFactor.Y;
		Instance->Size[0] *= RescaleFactor.X;
		Instance->Size[1] *= RescaleFactor.Y;
	}

	DrawData->InstanceBuffer->EndWrite((GlyphInstanceCount + IconInstanceCount) * sizeof(Instance));
	DrawData->InstanceBuffer->Flush();

	DrawData->GlyphCount = GlyphInstanceCount;
	DrawData->IconCount = IconInstanceCount;

	FontObj->SetTextPixelPosition(TextPixelPos);
	FontObj->SetTextPixelSize(TextPixelSize);

	FontObj->SetPixelSize(mm::Vec2i16(TextSize.X, TextSize.Y));
}
