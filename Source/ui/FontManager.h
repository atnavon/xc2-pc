#pragma once

#include "ui.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct FontFamily
{
	uint16 FileId = 0;
	uint32 NameHash = 0;
	layer::Base* LayerFamily = nullptr;
};

struct FontFacePattern
{
	uint32 NameHash = 0;
	uint32 Index = 0;
};

class FontManager : public mm::PtrSingleton<ui::FontManager>
{
public:
	FontManager();
	virtual ~FontManager() override;
	void Update();
	void LoadFontSet(const char* InSheetName, mm::MemHandle InMemHandle);
	void LoadMSBP(const void* InBinData, uint32 InSize);
	bool IsLoading() const;
	layer::Base* GetStyleSet() const;
	layer::Base* GetIconSet() const;
	layer::Base* GetColorMap() const;
	layer::Base* GetFontFamilyFromStyle(uint16 InStyleIndex) const;
	bool GetFontStyleScale(uint16 InStyleIndex, mm::Vec2& OutScale) const;
	bool GetFacePatternIndex(const char* InName, uint32& OutIndex) const;

private:
	mm::Ref<ui::ResourcePack> ResourcePack;
	bool bInitialized = false;
	layer::Base* LayerStyleSet = nullptr;
	layer::Base* LayerIconSet = nullptr;
	layer::Base* LayerColorMap = nullptr;
	mm::InlineVector<ui::FontFamily, 4> FontFamilies;
	mm::Vector<ui::FontFacePattern> FacePatterns;
};

MM_NAMESPACE_END()
