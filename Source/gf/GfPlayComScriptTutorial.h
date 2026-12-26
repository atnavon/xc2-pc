#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfPlayComScriptTutorial : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComScriptTutorial, GfPlayCom);

	static GfPlayComScriptTutorial* Create(const char* InScriptName, uint32 InStartId);
	static bool IsActive();

	explicit GfPlayComScriptTutorial(const char* InScriptName, uint32 InStartId);
	virtual ~GfPlayComScriptTutorial() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;

	mm::Str64 ScriptName;
	uint32 StartId = 0;
	GfSmallComHandle CommandHandle;
};

MM_NAMESPACE_END()
