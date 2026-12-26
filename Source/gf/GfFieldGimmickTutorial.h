#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfFieldGimmickTutorial : public GfSingleton<GfFieldGimmickTutorial>
{
public:
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void Create(const char* InScriptName, uint32 InId);
	static void Dispose();
	static void SetTimedOut(bool bInTimedOut);
	static bool IsTimeOut();
	static bool IsEnd();
	static uint32 GetId();

	GfFieldGimmickTutorial();
	virtual ~GfFieldGimmickTutorial() override;

private:
	mm::Str64 ScriptName;
	uint32 Id = 0;
	bool bTimeOut = false;
};

MM_NAMESPACE_END()
