#pragma once

#include "ui.h"

#include "mm/Pair.h"

MM_NAMESPACE(ui)

class TagConverter : public mm::NoCopy
{
public:
	TagConverter();
	virtual ~TagConverter();
	virtual const char* GetTag() const = 0;
	virtual const char* Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam);
	virtual const char* End();

private:
};

MM_NAMESPACE_END()
