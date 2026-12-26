#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMenuChapterEnd : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuChapterEnd, GfPlayCom);

	static GfPlayComMenuChapterEnd* Create(uint32 InChapter);

	explicit GfPlayComMenuChapterEnd(uint32 InChapter);
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	uint32 Chapter = 0;
};

MM_NAMESPACE_END()
