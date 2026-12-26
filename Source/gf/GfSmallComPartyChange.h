#pragma once

#include "gf.h"

#include "GfObjCommon.h"
#include "GfSmallCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfSmallComPartyChange : public GfSmallCom, public mm::PtrSingleton<GfSmallComPartyChange>
{
public:
	static GfSmallComHandle Create();
	static void AddBlade(uint32 InBladeId, uint32 InDriverId, uint32 InBladeSlot);
	static void RemoveBlade(uint32 InDriverId, uint32 InBladeSlot, bool bInReserve);
	static void RemoveBlade(uint32 InBladeId, bool bInReserve);
	static void AddDriver(uint32 InDriverId);
	static void RemoveDriver(uint32 InDriverId, bool bInReserve);
	static void SetCurrentBlade(uint32 InBladeId);
	static void SetToraBladeFollow();

	GfSmallComPartyChange();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
