#pragma once

#include "gmk.h"

#include "IPhantomEventListener.h"
#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

enum LandmarkCategory : uint8
{
	LandmarkCategory_Landmark,
	LandmarkCategory_Secret,
	LandmarkCategory_Area,
};

class ObjLandmark : public gmk::Obj, public gmk::IPhantomEventListener
{
public:
	GMK_CHILD(gmk::Type_Landmark, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjLandmark, gmk::Obj);

	ObjLandmark();
	virtual ~ObjLandmark() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo) override;
	virtual void IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo) override;
	void CreatePhantom();
	void DisposePhantom();
	void BeginEvent();
	void EndEvent();
	bool IsPopCondMatched() const;
	bool IsFound() const;
	gmk::LandmarkCategory GetCategory() const;
	uint32 GetNameTextId() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::ObjLandmark);
	const char* Name = nullptr;
	gmk::GameCond PopCondition;
	uint16 NameTextId = 0;
	gmk::LandmarkCategory Category = {};
	bool bNoTelop = false;
	bool bEvent = false;
	bool bActive = false;
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
