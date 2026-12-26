#pragma once

#include "ui.h"

#include "fw/PointerMap.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

struct TextFileInfo
{
	uint32 NameHash = 0;
	uint32 Handle = 0;
	uint32 RefCount = 0;
};

class TextManager : public mm::PtrSingleton<ui::TextManager>
{
public:
	TextManager();
	virtual ~TextManager() override;
	uint32 RegisterTextFile(const bdat::Sheet* InSheet);
	void AddRefTextFile(uint32 InFileHandle);
	void ReleaseTextFile(uint32 InFileHandle);
	const char* GetText(uint32 InFileHandle, uint32 InTextId) const;
	uint16 GetStyle(uint32 InFileHandle, uint32 InTextId) const;
	const bdat::Sheet* GetSheet(uint32 InFileHandle) const;

private:
	fw::PointerMap PointerMap;
	mm::InlineVector<ui::TextFileInfo, 256> TextFileInfos;
};

MM_NAMESPACE_END()
