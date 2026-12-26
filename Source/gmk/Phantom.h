#pragma once

#include "gmk.h"

#include "fw/ColiObj.h"
#include "fw/ColiUserData.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

enum PhantomType : uint32
{
	PhantomType_None,
	PhantomType_Sphere,
	PhantomType_Capsule,
	PhantomType_Box,
};

struct PhantomParams
{
	gmk::PhantomType Type = gmk::PhantomType_None;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	mm::Vec3 Size = mm::Vec3::Zero;
	gmk::IPhantomEventListener* EventListener = nullptr;
	bool bParty = false;
};

class Phantom : public fw::ColiUserData
{
public:
	Phantom();
	virtual ~Phantom() override;
	void Create(const gmk::PhantomParams& InParams);
	void Create(gmk::Obj* InObj, gmk::IPhantomEventListener* InEventListener, bool bInParty);
	void Dispose();
	void Update(const fw::ColiQueryResult* InQueryResults);
	bool IsEnter() const;
	bool IsValid() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::Phantom);
	gmk::PhantomParams Params;
	bool bEnter = false;
	mm::Ref<fw::ColiObj> ColiObj;
	const char* Name = nullptr;
};

MM_NAMESPACE_END()
