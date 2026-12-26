#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

enum BinarySerialize : uint32
{
};

class BinaryImporter : public mm::NoInstance
{
public:
	static void* Resolve(const void* InBinData);
	static void* Import(const void* InBinData, uint32 InMagic, uint32 InVersion);

	template <typename TClass>
	static TClass* Import(const void* InBinData, uint32 InMagic, uint32 InVersion)
	{
		void* Data = Import(InBinData, InMagic, InVersion);

		if (not Data)
		{
			return nullptr;
		}

		return new (Data) TClass(mm::BinarySerialize());
	}
};

MM_NAMESPACE_END()
