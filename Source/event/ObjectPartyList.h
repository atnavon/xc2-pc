#pragma once

#include "event.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

class ObjectPartyList : public mm::Singleton<event::ObjectPartyList>
{
public:
	ObjectPartyList();
	virtual ~ObjectPartyList() override;
	void Init();
	GfObjHandle GetDriverByWalkId(uint32 InWalkId);
	GfObjHandle GetDriverByBladeId(uint32 InBladeId);
	GfObjHandle GetBladeByWalkId(uint32 InWalkId);
	GfObjHandle GetBladeByDriverId(uint32 InDriverId);
	uint32 GetLeaderDriverId() const;
	bool IsInvalidChara(GfObjHandle InGameObjHandle) const;
	bool IsTemporaryChara(GfObjHandle InGameObjHandle) const;

private:
	mm::InlineVector<GfObjHandle, GF_PARTY_ACTIVE_MAX> DriverGameObjHandles;
	mm::InlineVector<GfObjHandle, GF_PARTY_ACTIVE_MAX> BladeGameObjHandles;
};

MM_NAMESPACE_END()
