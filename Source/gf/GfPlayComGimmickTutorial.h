#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfPlayComGimmickTutorial : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComGimmickTutorial, GfPlayCom);

	static GfPlayComGimmickTutorial* Create(const char* InScriptName, uint32 InId);
	static bool IsActive();

	explicit GfPlayComGimmickTutorial(const char* InScriptName, uint32 InId);
	virtual ~GfPlayComGimmickTutorial() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;

	mm::Str64 ScriptName;
	uint32 Id = 0;
	uint32 PlayerPauseHandle = NO_INDEX;
};

MM_NAMESPACE_END()
