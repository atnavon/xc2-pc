#pragma once

#include "mm.h"

#include "InlineString.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Path)

inline uint32 FindFileNameIndex(const char* InPath)
{
	int32 Index1 = mm::String::FindBack(InPath, '/');
	int32 Index2 = mm::String::FindBack(InPath, '\\');
	uint32 Index = mm::Math::Max(Index1, Index2);

	if (Index == NO_INDEX)
	{
		return 0;
	}

	return Index + 1;
}

inline uint32 FindExtensionIndex(const char* InPath)
{
	uint32 Index = mm::String::FindBack(InPath, '.');

	if (Index == NO_INDEX)
	{
		return NO_INDEX;
	}

	uint32 FileNameIndex = FindFileNameIndex(InPath);

	if (FileNameIndex != NO_INDEX and Index < FileNameIndex)
	{
		return NO_INDEX;
	}

	return Index;
}

inline const char* FindFileName(const char* InPath)
{
	uint32 FileNameIndex = FindFileNameIndex(InPath);

	return &InPath[FileNameIndex];
}

inline const char* FindExtension(const char* InPath)
{
	uint32 ExtensionIndex = FindExtensionIndex(InPath);

	if (ExtensionIndex == NO_INDEX)
	{
		return nullptr;
	}

	return &InPath[ExtensionIndex];
}

template <uint32 TSize>
void RemovePath(mm::InlineString<TSize>& InOutPath)
{
	uint32 FileNameIndex = FindFileNameIndex(InOutPath);

	if (FileNameIndex != NO_INDEX and FileNameIndex > 0)
	{
		InOutPath.Remove(0, FileNameIndex);
	}
}

template <uint32 TSize>
void RemoveFileName(mm::InlineString<TSize>& InOutPath)
{
	uint32 FileNameIndex = FindFileNameIndex(InOutPath);

	if (FileNameIndex != NO_INDEX)
	{
		InOutPath.Truncate(FileNameIndex - 1);
	}
}

template <uint32 TSize>
void RemoveExtension(mm::InlineString<TSize>& InOutPath)
{
	uint32 ExtensionIndex = FindExtensionIndex(InOutPath);

	if (ExtensionIndex != NO_INDEX)
	{
		InOutPath.Truncate(ExtensionIndex);
	}
}

template <uint32 TSize = 256>
mm::InlineString<TSize> GetPathWithoutFileName(const char* InPath)
{
	mm::InlineString<TSize> Path = InPath;

	RemoveFileName(Path);

	return Path;
}

template <uint32 TSize = 256>
mm::InlineString<TSize> GetPathWithoutExtension(const char* InPath)
{
	mm::InlineString<TSize> Path = InPath;

	RemoveExtension(Path);

	return Path;
}

template <uint32 TSize = 64>
mm::InlineString<TSize> GetFileNameWithoutExtension(const char* InPath)
{
	mm::InlineString<TSize> FileName = FindFileName(InPath);

	RemoveExtension(FileName);

	return FileName;
}

template <uint32 TSize>
void Normalize(mm::InlineString<TSize>& InOutPath)
{
	InOutPath.Replace('\\', '/');

	if (not InOutPath.StartsWith('/'))
	{
		InOutPath.Insert(0, '/');
	}
}

MM_NAMESPACE_END()
MM_NAMESPACE_END()
