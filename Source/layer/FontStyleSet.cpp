#include "FontStyleSet.h"

#include "FontBinary.h"
#include "FontManager.h"
#include "Manager.h"

#include "mm/Vector.h"

layer::FontStyleSet::FontStyleSet(const void* InBinData)
{
	Type = layer::Type_FontStyleSet;

	BinData = mm::Cast<layer::bin::FontStyleSet>(InBinData);
	BinStyles = mm::Mem::Offset<layer::bin::FontStyle>(BinData, BinData->StylesOffset);
	StyleCount = BinData->StyleCount;
}

layer::FontStyleSet::~FontStyleSet()
{
	mm::Delete(Mem_Work, Colors);
	mm::Delete(Mem_Work, Icons);
}

void layer::FontStyleSet::Release()
{
	layer::Manager::Get().GetFontManager().ReleaseStyleSet(this);
}

mm::Vector<layer::FontStyleColor>& layer::FontStyleSet::CreateColors(uint32 InColorCount)
{
	mm::Delete(Mem_Work, Colors);

	Colors = mm::New<mm::Vector<layer::FontStyleColor>>(MM_TAG_ALLOC(Mem_Work));
	Colors->Initialize(Mem_Work, InColorCount);

	return *Colors;
}

mm::Vector<layer::FontStyleIcon>& layer::FontStyleSet::CreateIcons(uint32 InIconCount)
{
	mm::Delete(Mem_Work, Icons);

	Icons = mm::New<mm::Vector<layer::FontStyleIcon>>(MM_TAG_ALLOC(Mem_Work));
	Icons->Initialize(Mem_Work, InIconCount);

	return *Icons;
}

const layer::bin::FontStyle* layer::FontStyleSet::GetBinStyle(uint32 InIndex) const
{
	if (InIndex < StyleCount)
	{
		return &BinStyles[InIndex];
	}
	else
	{
		return &BinStyles[0];
	}
}

const char* layer::FontStyleSet::GetFamilyName(uint32 InIndex) const
{
	MM_ASSERT(InIndex < StyleCount);

	return mm::Mem::Offset<char>(BinData, BinStyles[InIndex].FamilyNameOffset);
}

mm::Vec2 layer::FontStyleSet::GetScale(uint32 InIndex) const
{
	MM_ASSERT(InIndex < StyleCount);

#ifdef SWITCH2_EDITION
	return mm::Vec2(BinStyles[InIndex].Scale) * (1.0f / 1.444f);
#else
	return BinStyles[InIndex].Scale;
#endif
}

bool layer::FontStyleSet::GetColor(const char* InName, mm::Col3& OutColor) const
{
	if (not Colors)
	{
		return false;
	}

	for (const layer::FontStyleColor& Color : *Colors)
	{
		if (Color.Name.Equals(InName))
		{
			OutColor = Color.Value;

			return true;
		}
	}

	return false;
}

bool layer::FontStyleSet::GetIcon(const char* InName, uint32& OutIndex) const
{
	if (not Icons)
	{
		return false;
	}

	for (const layer::FontStyleIcon& Icon : *Icons)
	{
		if (Icon.Name.Equals(InName))
		{
			OutIndex = Icon.Index;

			return true;
		}
	}

	return false;
}

float layer::FontStyleSet::GetRubyScale() const
{
	return RubyScale;
}

uint32 layer::FontStyleSet::GetStyleCount() const
{
	return StyleCount;
}
