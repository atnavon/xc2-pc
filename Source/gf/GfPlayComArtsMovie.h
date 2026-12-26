#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfPlayComArtsMovie : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComArtsMovie, GfPlayCom);

	static GfPlayComArtsMovie* Create(const char* InFileName);

	explicit GfPlayComArtsMovie(const char* InFileName);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	mm::Str64 FileName;
};

MM_NAMESPACE_END()
