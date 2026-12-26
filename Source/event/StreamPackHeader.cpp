#include "StreamPackHeader.h"

#include "StreamBinary.h"

#include "fw/CommonResource.h"
#include "fw/RenderResource.h"

event::StreamPackHeader::StreamPackHeader()
{
}

event::StreamPackHeader::~StreamPackHeader()
{
	Unload();
}

void event::StreamPackHeader::Load(const char* InPath)
{
	mm::SafeRelease(Resource);

	Resource <<= fw::RenderResource::Request(event::Mem_Resource, InPath, ml::FILE_PRIO_MIN);
}

void event::StreamPackHeader::Unload()
{
	mm::SafeRelease(Resource);
}

uint32 event::StreamPackHeader::GetFileCount() const
{
	event::bin::StreamPackHeader* BinHeader = mm::Cast<event::bin::StreamPackHeader>(Resource->GetAssetData());

	if (not BinHeader)
	{
		return 0;
	}

	MM_ASSERT(BinHeader->Magic == event::bin::STM_PACK_HEADER_MAGIC);

	return BinHeader->FileCount;
}

uint32 event::StreamPackHeader::GetDataOffset(uint32 InFileIndex) const
{
	event::bin::StreamPackHeader* BinHeader = mm::Cast<event::bin::StreamPackHeader>(Resource->GetAssetData());

	if (not BinHeader)
	{
		return 0;
	}

	MM_ASSERT(BinHeader->Magic == event::bin::STM_PACK_HEADER_MAGIC);

	event::bin::StreamPackFile* BinFile = mm::Mem::Offset<event::bin::StreamPackFile>(BinHeader, sizeof(event::bin::StreamPackHeader), InFileIndex);

	return BinFile->Offset;
}

uint32 event::StreamPackHeader::GetDataSize(uint32 InFileIndex) const
{
	event::bin::StreamPackHeader* BinHeader = mm::Cast<event::bin::StreamPackHeader>(Resource->GetAssetData());

	if (not BinHeader)
	{
		return 0;
	}

	MM_ASSERT(BinHeader->Magic == event::bin::STM_PACK_HEADER_MAGIC);

	event::bin::StreamPackFile* BinFile = mm::Mem::Offset<event::bin::StreamPackFile>(BinHeader, sizeof(event::bin::StreamPackHeader), InFileIndex);

	return BinFile->Size;
}

uint32 event::StreamPackHeader::GetCutFrame(uint32 InFileIndex) const
{
	event::bin::StreamPackHeader* BinHeader = mm::Cast<event::bin::StreamPackHeader>(Resource->GetAssetData());

	if (not BinHeader)
	{
		return 0;
	}

	MM_ASSERT(BinHeader->Magic == event::bin::STM_PACK_HEADER_MAGIC);

	event::bin::StreamPackFile* BinFile = mm::Mem::Offset<event::bin::StreamPackFile>(BinHeader, sizeof(event::bin::StreamPackHeader), InFileIndex);

	return BinFile->Frame;
}

const char* event::StreamPackHeader::GetPath(uint32 InFileIndex) const
{
	event::bin::StreamPackHeader* BinHeader = mm::Cast<event::bin::StreamPackHeader>(Resource->GetAssetData());

	if (not BinHeader)
	{
		return "";
	}

	event::bin::StreamPackFile* BinFile = mm::Mem::Offset<event::bin::StreamPackFile>(BinHeader, sizeof(event::bin::StreamPackHeader), InFileIndex);

	return BinFile->Path;
}

bool event::StreamPackHeader::IsLoading() const
{
	return not Resource->IsLoaded();
}
