#include "Manager.h"

#include "Archive.h"
#include "Sheet.h"

constexpr uint32 ARCHIVE_MAX = 16;

static bdat::Archive* Archives[ARCHIVE_MAX];
static bdat::IListener* Listeners[ARCHIVE_MAX];

static void DecodeScrambleData(void* InBinData, uint16 InKey, uint32 InOffset, uint32 InSize)
{
	uint8* Bytes = mm::Mem::Offset<uint8>(InBinData, InOffset);
	uint8 KeyA = (~InKey >> 8) & 0xFF;
	uint8 KeyB = (~InKey) & 0xFF;

	for (uint32 i = 0; i < InSize; i += 2)
	{
		uint8 DataA = Bytes[i];
		uint8 DataB = Bytes[i + 1];

		Bytes[i] ^= KeyA;
		Bytes[i + 1] ^= KeyB;

		KeyA += DataA;
		KeyB += DataB;
	}
}

void bdat::Manager::RegisterArchive(uint32 InArchiveIndex, void* InBinData)
{
	MM_ASSERT(InArchiveIndex < ARCHIVE_MAX);

	bdat::Archive* Archive = mm::Cast<bdat::Archive>(InBinData);

	Archives[InArchiveIndex] = Archive;

	DecodeScramble(Archive);

	bdat::IListener* IterListener = Listeners[InArchiveIndex];

	while (IterListener)
	{
		IterListener->IListener_Load();

		IterListener = IterListener->Next;
	}
}

void bdat::Manager::UnregisterArchive(uint32 InArchiveIndex)
{
	MM_ASSERT(InArchiveIndex < ARCHIVE_MAX);

	bdat::IListener* IterListener = Listeners[InArchiveIndex];

	while (IterListener)
	{
		IterListener->IListener_Unload();

		IterListener = IterListener->Next;
	}

	Archives[InArchiveIndex] = nullptr;
}

void bdat::Manager::RegisterListener(uint32 InArchiveIndex, bdat::IListener* InListener)
{
	InListener->Next = Listeners[InArchiveIndex];
	InListener->Prev = nullptr;

	if (Listeners[InArchiveIndex])
	{
		Listeners[InArchiveIndex]->Prev = InListener;
	}

	Listeners[InArchiveIndex] = InListener;
}

void bdat::Manager::UnregisterListener(uint32 InArchiveIndex, bdat::IListener* InListener)
{
#if MM_DEBUG
	bdat::IListener* IterListener = Listeners[InArchiveIndex];

	while (IterListener and IterListener != InListener)
	{
		IterListener = IterListener->Next;
	}

	MM_ASSERT(IterListener);
#endif

	if (InListener->Next)
	{
		InListener->Next->Prev = InListener->Prev;
	}

	if (InListener->Prev)
	{
		InListener->Prev->Next = InListener->Next;
	}
	else
	{
		Listeners[InArchiveIndex] = InListener->Next;
	}
}

void bdat::Manager::DecodeScramble(bdat::Archive* InArchive)
{
	for (uint32 i = 0; i < InArchive->SheetCount; ++i)
	{
		bdat::Sheet* Sheet = mm::Mem::Offset<bdat::Sheet>(InArchive, InArchive->SheetOffsets[i]);

		MM_ASSERT(Sheet->Magic == bdat::SHEET_MAGIC);

		if (not (Sheet->Flags & bdat::SheetFlag_Scramble))
		{
			continue;
		}

		DecodeScrambleData(Sheet, Sheet->ScrambleKey, Sheet->NameOffset, Sheet->PropertiesHashTableOffset - Sheet->NameOffset);
		DecodeScrambleData(Sheet, Sheet->ScrambleKey, Sheet->StringDataOffset, Sheet->StringDataSize);

		Sheet->Flags &= ~bdat::SheetFlag_Scramble;
	}
}

const bdat::Archive* bdat::Manager::GetArchive(uint32 InArchiveIndex)
{
	MM_ASSERT(InArchiveIndex < ARCHIVE_MAX);

	bdat::Archive* Archive = Archives[InArchiveIndex];

	MM_ASSERT(Archive);

	return Archive;
}

const bdat::Sheet* bdat::Manager::GetSheet(uint32 InArchiveIndex, uint32 InSheetIndex)
{
	const bdat::Archive* Archive = GetArchive(InArchiveIndex);

	MM_ASSERT(Archive);
	MM_ASSERT(InSheetIndex < Archive->SheetCount);

	return mm::Mem::Offset<bdat::Sheet>(Archive, Archive->SheetOffsets[InSheetIndex]);
}

const bdat::Sheet* bdat::Manager::GetSheet(uint32 InArchiveIndex, const char* InName)
{
	bdat::Archive* Archive = Archives[InArchiveIndex];

	MM_ASSERT(Archive);

	int32 Start = 0;
	int32 End = Archive->SheetCount - 1;

	while (Start <= End)
	{
		int32 Middle = (Start + End) / 2;
		bdat::Sheet* Sheet = mm::Mem::Offset<bdat::Sheet>(Archive, Archive->SheetOffsets[Middle]);
		int32 Cmp = mm::String::Compare(mm::Mem::Offset<const char>(Sheet, Sheet->NameOffset), InName);

		if (Cmp < 0)
		{
			Start = Middle + 1;
		}
		else if (Cmp > 0)
		{
			End = Middle - 1;
		}
		else
		{
			return Sheet;
		}
	}

	return nullptr;
}

const bdat::Sheet* bdat::Manager::GetSheet(const char* InName)
{
	for (uint32 i = 0; i < ARCHIVE_MAX; ++i)
	{
		if (Archives[i])
		{
			if (const bdat::Sheet* Sheet = GetSheet(i, InName))
			{
				return Sheet;
			}
		}
	}

	return nullptr;
}

uint32 bdat::Manager::GetSheetCount(uint32 InArchiveIndex)
{
	const bdat::Archive* Archive = GetArchive(InArchiveIndex);

	return Archive->SheetCount;
}

const char* bdat::Manager::GetSheetName(uint32 InArchiveIndex, uint32 InSheetIndex)
{
	const bdat::Sheet* Sheet = GetSheet(InArchiveIndex, InSheetIndex);

	return mm::Mem::Offset<const char>(Sheet, Sheet->NameOffset);
}
