#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjKizunaTalk : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_KizunaTalk, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjKizunaTalk, gmk::Obj);

	ObjKizunaTalk();
	virtual ~ObjKizunaTalk() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj();
	void DisposeGameObj();
	bool IsPopCondMatchedExceptDist() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::GameCond EventCondition;
	gmk::DistCond PopDistance;
	uint16 TitleTextId = 0;
	uint16 EventId = 0;
	bool bDisp = false;
};

MM_NAMESPACE_END()
