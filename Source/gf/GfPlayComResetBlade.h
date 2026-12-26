#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfPlayComResetBlade : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComResetBlade, GfPlayCom);

	static GfPlayComResetBlade* Create(uint32 InPartyIndex, uint32 InBladeSlot);
	static bool IsPlaying(uint32 InPartyIndex);

	explicit GfPlayComResetBlade(uint32 InPartyIndex, uint32 InBladeSlot);
	virtual ~GfPlayComResetBlade() override;
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	uint32 GetPartyIndex() const;

private:
	static inline mm::InlineVector<uint8, GF_PARTY_ACTIVE_MAX> ActivePartyIndices;

	GfReqHandle ReqHandle;
	uint32 PartyIndex = NO_INDEX;
	uint32 BladeSlot = NO_INDEX;
	int32 DelayFrameCounter = 0;
	bool bReqDispatched = false;
};

MM_NAMESPACE_END()
