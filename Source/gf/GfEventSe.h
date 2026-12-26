#pragma once

#include "gf.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfEventSeFile
{
	fw::SoundResource* Resource = nullptr;
	fw::SoundPack* Pack = nullptr;
	mm::Str32 Name;
};

class GfEventSe : public mm::NoCopy
{
public:
	GfEventSe();
	~GfEventSe();
	void Cleanup();
	void CreateSe(const char* InFileName);
	void DestroySe();
	bool IsLoadedSe();

private:
	mm::InlineVector<GfEventSeFile, 8> Files;
	bool bCleanup = false;
};

MM_NAMESPACE_END()
