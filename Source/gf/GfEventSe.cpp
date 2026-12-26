#include "GfEventSe.h"

#include "fw/SoundManager.h"
#include "fw/SoundResource.h"

GfEventSe::GfEventSe()
{
}

GfEventSe::~GfEventSe()
{
}

void GfEventSe::Cleanup()
{
	DestroySe();

	bCleanup = true;
}

void GfEventSe::CreateSe(const char* InFileName)
{
	if (mm::String::IsNullOrEmpty(InFileName))
	{
		return;
	}

	mm::Str128 ResourcePath = mm::Str128::Format("sound/se/%s.xsp", InFileName);
	fw::SoundResourceParams ResourceParams;

	ResourceParams.Category = fw::SoundCategory_EventSe;

	GfEventSeFile& File = Files.Add();

	File.Resource = fw::SoundResource::Request(fw::Mem_SoundPool, ResourcePath, ResourceParams);
	File.Name = InFileName;
}

void GfEventSe::DestroySe()
{
	for (GfEventSeFile& File : Files)
	{
		mm::SafeRelease(File.Resource);
	}

	Files.Clear();
}

bool GfEventSe::IsLoadedSe()
{
	for (const GfEventSeFile& File : Files)
	{
		if (File.Resource and not File.Resource->IsLoaded())
		{
			return false;
		}
	}

	return true;
}
