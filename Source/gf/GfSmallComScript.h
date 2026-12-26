#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

enum GfSmallComScriptState : uint8
{
	GfSmallComScriptState_None,
	GfSmallComScriptState_Loading,
	GfSmallComScriptState_Wait,
};

class GfSmallComScript : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfScriptSlot InSlot, const char* InName, bool bInWaitComplete);

	explicit GfSmallComScript(GfScriptSlot InSlot, const char* InName, bool bInWaitComplete);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfScriptSlot Slot = GfScriptSlot(-1);
	mm::Str32 ScriptName;
	bool bWaitComplete = false;
	GfSmallComScriptState State = GfSmallComScriptState_None;
};

MM_NAMESPACE_END()
