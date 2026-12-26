#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

class ObjTrigger : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Trigger, gmk::bin::ObjTrigger);
	MM_RTTI_CHILD(gmk::ObjTrigger, gmk::Obj);

	ObjTrigger();
	virtual ~ObjTrigger() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void CreatePhantom();
	void DisposePhantom();
	void ApplyPopCondMatched(bool bInMatched);
	void SeqWaitCreateLists(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);

private:
	gmk::Phantom Phantom;
	mm::MemberFunction<void(gmk::ObjTrigger::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
