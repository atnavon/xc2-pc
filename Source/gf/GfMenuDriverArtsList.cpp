#include "GfMenuDriverArtsList.h"

GfMenuDriverArtsList* GfMenuDriverArtsList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuDriverArtsList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuDriverArtsList::GfMenuDriverArtsList()
	: ui::ListInfo<GfMenuDriverArtsInfo>(GfMem_Program)
{
}

GfMenuDriverArtsList::~GfMenuDriverArtsList()
{
}
