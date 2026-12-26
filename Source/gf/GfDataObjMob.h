#pragma once

#include "gf.h"

#include "IGfDataObj.h"

MM_NAMESPACE(gf)

class GfDataObjMob : public IGfDataObj
{
public:
	explicit GfDataObjMob(GfObjHandle InObjHandle);
	explicit GfDataObjMob(uint32 InObjId);
	virtual bool IsValid() const override;
	virtual uint32 GetId() const override;
	virtual GfObjType GetType() const override;
	virtual ui::Str GetName() const override;
	virtual const char* GetModelResourceName() const override;
	virtual const char* GetMotionResourceName() const override;
	virtual bool IsDispInitialExtraPart(uint32 InIndex) const override;
	virtual GfFootstepType GetFootstepType() const override;
	virtual uint32 GetFootstepEffectId() const override;
	virtual uint32 GetMenuOffsetId() const override;

private:
	uint32 MobId = 0;
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
