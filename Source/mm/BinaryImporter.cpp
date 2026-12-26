#include "BinaryImporter.h"

#include "BinaryImporterBinary.h"

void* mm::BinaryImporter::Resolve(const void* InBinData)
{
	if (not InBinData)
	{
		return nullptr;
	}

	mm::bin::BinaryResourceHeader* BinResolver = mm::Cast<mm::bin::BinaryResourceHeader>(const_cast<void*>(InBinData));

	if (BinResolver->Magic != mm::bin::BC_MAGIC)
	{
		return nullptr;
	}

	if (BinResolver->Version != 0x10000)
	{
		return nullptr;
	}

	if (not (BinResolver->Flags & mm::bin::BinaryResourceFlag_Resolved))
	{
		for (uint32 i = 0; i < BinResolver->ItemCount; ++i)
		{
			uint64 Offset = *mm::Mem::Offset<uint64>(BinResolver, BinResolver->ItemsOffset, i);

			*mm::Mem::Offset<uint64>(BinResolver, Offset) += mm::BitCast<uint64>(InBinData);
		}

		BinResolver->Flags |= mm::bin::BinaryResourceFlag_Resolved;
	}

	return mm::Mem::Offset(BinResolver, BinResolver->DataOffset);
}

void* mm::BinaryImporter::Import(const void* InBinData, uint32 InMagic, uint32 InVersion)
{
	const void* BinResolvedData = Resolve(InBinData);

	if (not BinResolvedData)
	{
		return nullptr;
	}

	const mm::bin::BinaryResource* BinResource = mm::Cast<mm::bin::BinaryResource>(BinResolvedData);

	if (BinResource->Magic != InMagic)
	{
		return nullptr;
	}

	if (BinResource->Version != InVersion)
	{
		return nullptr;
	}

	return BinResource->Data;
}
