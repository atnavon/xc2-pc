#include "GfMemManager.h"

#include "GfManager.h"

#include "mm/MemManager.h"

void GfMemManager::Create(const GfCreateParams& InParams)
{
	GfMem_Program = mm::CreateMemSection(InParams.MemHandle, 0x2400000, "GfProg", mm::MemSectionFlag_None);
	GfMem_Initial = mm::CreateMemSection(InParams.MemHandle, 0xE00000, "GfInitial", mm::MemSectionFlag_None);
	GfMem_Script = mm::CreateMemSection(InParams.MemHandle, 0x200000, "GfScript", mm::MemSectionFlag_BlockAllocator);
	GfMem_Bdat = mm::CreateMemSection(InParams.MemHandle, 0x100000, "GfBdat", mm::MemSectionFlag_BlockAllocator);
	GfMem_Font = mm::CreateMemSection(InParams.MemHandle, 0x3000000, "GfFontRsc", mm::MemSectionFlag_BlockAllocator | mm::MemSectionFlag_Multithread);
#ifdef SWITCH2_EDITION
	GfMem_Menu = mm::CreateMemSection(InParams.MemHandle, 0x1F900000, "GfMenu", mm::MemSectionFlag_BlockAllocator);
#else
	GfMem_Menu = mm::CreateMemSection(InParams.MemHandle, 0x15900000, "GfMenu", mm::MemSectionFlag_BlockAllocator);
#endif
	GfMem_Anim = mm::CreateMemSection(InParams.MemHandle, 0xE00000, "GfAnim", mm::MemSectionFlag_None);
	GfMem_Gmk = mm::CreateMemSection(InParams.MemHandle, 0x400000, "GfGmk", mm::MemSectionFlag_Multithread);
	GfMem_GmkBdat = mm::CreateMemSection(InParams.MemHandle, 0x200000, "GfGmkBdat", mm::MemSectionFlag_Multithread);
	GfMem_Debug = ml::Mem_Debug;
	GfMem_Asset = mm::CreateMemSection(InParams.MemHandle, 0x265B0000, "AssetMain", mm::MemSectionFlag_BlockAllocator);
	GfMem_ProgramLarge = &LargeAllocator;
}

void GfMemManager::Destroy()
{
	mm::SafeDeleteMemSection(GfMem_Program);
	mm::SafeDeleteMemSection(GfMem_Initial);
	mm::SafeDeleteMemSection(GfMem_Script);
	mm::SafeDeleteMemSection(GfMem_Bdat);
	mm::SafeDeleteMemSection(GfMem_Font);
	mm::SafeDeleteMemSection(GfMem_Menu);
	mm::SafeDeleteMemSection(GfMem_Anim);
	mm::SafeDeleteMemSection(GfMem_Gmk);
	mm::SafeDeleteMemSection(GfMem_GmkBdat);
	mm::SafeDeleteMemSection(GfMem_Asset);
}
