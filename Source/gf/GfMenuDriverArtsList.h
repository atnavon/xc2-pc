#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuDriverArtsInfo
{
	uint16 Id = 0;
	uint16 Level = 0;
};

class GfMenuDriverArtsList : public ui::ListInfo<GfMenuDriverArtsInfo>
{
public:
	static GfMenuDriverArtsList* Create(const mm::CallInfo& InCallInfo);

	GfMenuDriverArtsList();
	virtual ~GfMenuDriverArtsList() override;
};

MM_NAMESPACE_END()
