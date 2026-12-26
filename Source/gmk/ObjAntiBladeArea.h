#pragma once

#include "gmk.h"

#include "IPhantomEventListener.h"
#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

class ObjAntiBladeArea : public gmk::Obj, public gmk::IPhantomEventListener
{
public:
	GMK_CHILD(gmk::Type_AntiBladeArea, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjAntiBladeArea, gmk::Obj);

	ObjAntiBladeArea();
	virtual ~ObjAntiBladeArea() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo) override;
	virtual void IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo) override;
	void CreatePhantom();
	uint32 GetMapRevId() const;

private:
	uint16 MapRevId = 0;
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
