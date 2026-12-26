#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComStartTutorial : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComStartTutorial, GfPlayCom);

	static GfPlayComStartTutorial* Create(uint32 InTutorialId);
	static bool IsDisp();

	explicit GfPlayComStartTutorial(uint32 InTutorialId);
	virtual ~GfPlayComStartTutorial() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 DispCount = 0;

	uint32 TutorialId = 0;
};

MM_NAMESPACE_END()
