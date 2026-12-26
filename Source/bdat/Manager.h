#pragma once

#include "bdat.h"

MM_NAMESPACE(bdat)

class IListener
{
public:
	virtual ~IListener() = default;
	virtual void IListener_Load() = 0;
	virtual void IListener_Unload() = 0;

	bdat::IListener* Prev = nullptr;
	bdat::IListener* Next = nullptr;
};

class Manager : public mm::NoInstance
{
public:
	static void RegisterArchive(uint32 InArchiveIndex, void* InBinData);
	static void UnregisterArchive(uint32 InArchiveIndex);
	static void RegisterListener(uint32 InArchiveIndex, bdat::IListener* InListener);
	static void UnregisterListener(uint32 InArchiveIndex, bdat::IListener* InListener);
	static void DecodeScramble(bdat::Archive* InArchive);
	static const bdat::Archive* GetArchive(uint32 InArchiveIndex);
	static const bdat::Sheet* GetSheet(uint32 InArchiveIndex, uint32 InSheetIndex);
	static const bdat::Sheet* GetSheet(uint32 InArchiveIndex, const char* InName);
	static const bdat::Sheet* GetSheet(const char* InName);
	static uint32 GetSheetCount(uint32 InArchiveIndex);
	static const char* GetSheetName(uint32 InArchiveIndex, uint32 InSheetIndex);

private:

};

MM_NAMESPACE_END()
