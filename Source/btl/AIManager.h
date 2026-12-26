#pragma once

#include "btl.h"

#include "AIScriptManager.h"

#include "gf/GfSingleton.h"
#include "gf/IGfObjListener.h"

#include "mm/InlineList.h"

MM_NAMESPACE(btl)

class AIManager : public GfSingleton<btl::AIManager>, public IGfObjListener
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Register(GfObjHandle InObjHandle, uint32 InId);
	static void Unregister(GfObjHandle InObjHandle);
	static btl::AIData* GetDataByObjHandle(GfObjHandle InObjHandle);
	static btl::AIData* GetDataById(uint32 InId, uint32 InIndex);
	static uint32 GetCountById(uint32 InId);

	AIManager();
	virtual ~AIManager() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;

private:
	mm::InlineList<btl::AIData*, 128> Items;
	btl::AIScriptManager ScriptManager;
};

MM_NAMESPACE_END()
