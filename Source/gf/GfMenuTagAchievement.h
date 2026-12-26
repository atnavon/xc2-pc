#pragma once

#include "gf.h"

#include "ui/TagConverter.h"

MM_NAMESPACE(gf)

class GfMenuTagAchievement : public ui::TagConverter
{
public:
	virtual const char* GetTag() const override;
	virtual const char* Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam) override;
};

MM_NAMESPACE_END()
