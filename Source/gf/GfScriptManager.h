#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

enum GfScriptSlot : uint32
{
	GfScriptSlot_Field = 0,
	GfScriptSlot_Zone = 1,
	GfScriptSlot_Event = 2,
	GfScriptSlot_EventAfter = 3,
	GfScriptSlot_Menu_First = 4,
	GfScriptSlot_Menu_Last = 35,
	GfScriptSlot_Ai_First = 36,
	GfScriptSlot_Ai_Last = 67,
	GfScriptSlot_GimmickTutorial = 68,
	GfScriptSlot_Theater = 69,
	GfScriptSlot_Boot = 70,
};

class GfScriptManager : public GfSingleton<GfScriptManager>
{
public:
	static void LoadScript(GfScriptSlot InSlot, const char* InName);
	static void StartScript(GfScriptSlot InSlot);
	static void DestroyScript(GfScriptSlot InSlot);
	static bool IsScriptActive(GfScriptSlot InSlot);
	static bool IsScriptLoaded(GfScriptSlot InSlot);
	static bool IsScriptFinish(GfScriptSlot InSlot);
	static bool IsScriptLoadError(GfScriptSlot InSlot);

	GfScriptManager();
	virtual ~GfScriptManager() override;
};

MM_NAMESPACE_END()
