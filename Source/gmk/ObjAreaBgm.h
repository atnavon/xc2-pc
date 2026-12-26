#pragma once

#include "gmk.h"

#include "BgmManager.h"
#include "IPhantomEventListener.h"
#include "Obj.h"
#include "Phantom.h"

#include "gf/GfBdat_RSC_BgmCondition.h"

MM_NAMESPACE(gmk)

class ObjAreaBgm : public gmk::Obj, public gmk::IPhantomEventListener
{
public:
	GMK_CHILD(gmk::Type_AreaBgm, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjAreaBgm, gmk::Obj);

	ObjAreaBgm();
	virtual ~ObjAreaBgm() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo) override;
	virtual void IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo) override;
	void CreateBgmInfos();
	void DisposeBgmInfos();
	void CreatePhantom();
	gmk::BgmInfo* FindBgmInfoCondMatched();
	uint32 GetBgmConditionId() const;

private:
	uint16 BgmConditionId = 0;
	gmk::Phantom Phantom;
	gmk::BgmInfo BgmInfos[RSC_BgmCondition_Condition_COUNT];
	gmk::BgmInfo* ActiveBgmInfo = nullptr;
};

MM_NAMESPACE_END()
