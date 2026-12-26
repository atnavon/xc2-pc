#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfReqCommand : public mm::NoInstance
{
public:
	static GfReqHandle ReqMapJump(const GfMapJumpParams& InParams);
	static GfReqHandle ReqWaitEvent(float InDuration);
	static GfReqHandle ReqChangeParty(const GfPartySetupParams& InParams);
	static GfReqHandle ReqChangeBladeSlot(uint32 InPartyIndex, uint32 InBladeSlot, bool bInImmediate);
	static GfReqHandle ReqRebuildPartyWeapon(uint32 InBladeId);
	static GfReqHandle ReqSave(uint32 InSlotIndex = GF_SAVE_SLOT_AUTO);
	static GfReqHandle ReqSaveForLastGame(uint32 InSlotIndex = GF_SAVE_SLOT_AUTO);
	static GfReqHandle ReqSaveOptions();
	static GfReqHandle ReqStartScript(GfScriptSlot InSlot, const char* InName, bool bInStart);
	static void ReqDestroyGame();

private:
};

MM_NAMESPACE_END()
