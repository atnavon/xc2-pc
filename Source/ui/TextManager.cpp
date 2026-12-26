#include "TextManager.h"

#include "TextFile.h"

#include "bdat/Sheet.h"

ui::TextManager::TextManager()
{
	PointerMap.Initialize(ui::Mem_Proc, 256);
}

ui::TextManager::~TextManager()
{
	for (ui::TextFileInfo& TextFileInfo : TextFileInfos)
	{
		mm::Delete(ui::Mem_Proc, PointerMap.GetValue<ui::TextFile>(TextFileInfo.Handle));
	}
}

uint32 ui::TextManager::RegisterTextFile(const bdat::Sheet* InSheet)
{
	uint32 NameHash = mm::String::Hash(InSheet->GetName());

	for (ui::TextFileInfo& TextFileInfo : TextFileInfos)
	{
		if (TextFileInfo.NameHash == NameHash)
		{
			TextFileInfo.RefCount++;

			return TextFileInfo.Handle;
		}
	}

	ui::TextFile* TextFile = mm::New<ui::TextFile>(MM_TAG_ALLOC(ui::Mem_Proc), InSheet);
	uint32 Handle = PointerMap.Add(TextFile);

	if (not Handle)
	{
		return 0;
	}

	ui::TextFileInfo& TextFileInfo = TextFileInfos.Add();

	TextFileInfo.NameHash = NameHash;
	TextFileInfo.Handle = Handle;
	TextFileInfo.RefCount = 1;

	return Handle;
}

void ui::TextManager::AddRefTextFile(uint32 InFileHandle)
{
	for (auto Iter = TextFileInfos.Iter(); Iter; ++Iter)
	{
		ui::TextFileInfo& TextFileInfo = *Iter;

		if (TextFileInfo.Handle == InFileHandle)
		{
			TextFileInfo.RefCount++;

			break;
		}
	}
}

void ui::TextManager::ReleaseTextFile(uint32 InFileHandle)
{
	for (auto Iter = TextFileInfos.Iter(); Iter; ++Iter)
	{
		ui::TextFileInfo& TextFileInfo = *Iter;

		if (TextFileInfo.Handle == InFileHandle)
		{
			--TextFileInfo.RefCount;

			if (not TextFileInfo.RefCount)
			{
				mm::Delete(ui::Mem_Proc, PointerMap.GetValue<ui::TextFile>(TextFileInfo.Handle));

				PointerMap.Remove(TextFileInfo.Handle);

				Iter.RemoveCurrent();
			}

			break;
		}
	}
}

const char* ui::TextManager::GetText(uint32 InFileHandle, uint32 InTextId) const
{
	const ui::TextFile* TextFile = PointerMap.GetValue<ui::TextFile>(InFileHandle);

	if (not TextFile)
	{
		return 0;
	}

	return TextFile->GetText(InTextId);
}

uint16 ui::TextManager::GetStyle(uint32 InFileHandle, uint32 InTextId) const
{
	const ui::TextFile* TextFile = PointerMap.GetValue<ui::TextFile>(InFileHandle);

	if (not TextFile)
	{
		return 0;
	}

	return TextFile->GetStyle(InTextId);
}

const bdat::Sheet* ui::TextManager::GetSheet(uint32 InFileHandle) const
{
	const ui::TextFile* TextFile = PointerMap.GetValue<ui::TextFile>(InFileHandle);

	if (not TextFile)
	{
		return nullptr;
	}

	return TextFile->GetSheet();
}
