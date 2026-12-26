#pragma once

#include "gmk.h"

#include "fw/ColiObj.h"

MM_NAMESPACE(gmk)

struct PhantomSimpleParams
{
	gmk::PhantomType Type = {};
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	mm::Vec3 Size = mm::Vec3::Zero;
};

class PhantomSimple
{
public:
	PhantomSimple();
	~PhantomSimple();
	void Create(const gmk::PhantomSimpleParams& InParams);
	void Create(gmk::Obj* InObj);
	void Dispose();
	void SetUserData(fw::ColiUserData* InUserData);
	bool IsValid() const;

private:
	gmk::PhantomSimpleParams Params;
	mm::Ref<fw::ColiObj> ColiObj;
};

MM_NAMESPACE_END()
