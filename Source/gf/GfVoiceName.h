#pragma once

#include "gf.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfVoiceName : public mm::NoCopy
{
public:
	explicit GfVoiceName(const char* InName);
	GfVoiceName(const GfVoiceName& InOther);
	const char* GetName() const;
	uint32 GetCharId() const;
	bool GetCharPath(mm::Str16& OutPath) const;
	bool IsValid() const;

private:
	mm::Str16 Name;
	uint32 NameLength = 0;
	uint32 CharLength = 0;
};

MM_NAMESPACE_END()
