#include "GfDataSave.h"

mm::Str256 GfDataSave::GetGamePath(uint32 InSlotIndex)
{
	mm::Str256 FileName;

	if (InSlotIndex == GF_SAVE_SLOT_AUTO)
	{
		FileName.Append(GetPath());
		FileName.Append(GetGameFileName());
		FileName.Append(GetFileExtension());
	}
	else if (InSlotIndex != NO_INDEX)
	{
		FileName.Append(GetPath());
		FileName.Append(GetGameFileName());
		FileName.AppendFormat("%d", InSlotIndex);
		FileName.Append(GetFileExtension());
	}

	return FileName;
}

mm::Str256 GfDataSave::GetOptionsPath()
{
	mm::Str256 FileName;

	FileName.Append(GetPath());
	FileName.Append(GetOptionsFileName());
	FileName.Append(GetFileExtension());

	return FileName;
}

const char* GfDataSave::GetPath()
{
	return "save:/";
}

const char* GfDataSave::GetGameFileName()
{
	return "bf2savefile";
}

const char* GfDataSave::GetOptionsFileName()
{
	return "bf2option";
}

const char* GfDataSave::GetChapterFileName()
{
	return "bf2chapter";
}

const char* GfDataSave::GetFileExtension()
{
	return ".sav";
}
