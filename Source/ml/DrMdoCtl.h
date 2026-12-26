#pragma once

#include "ml.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoCtlType : uint8
{
	DrMdoCtlType_Nom,
	DrMdoCtlType_Pos,
	DrMdoCtlType_Mpf,
	DrMdoCtlType_Seam,
	DrMdoCtlType_Cld,
	DrMdoCtlType_Grp,
	DrMdoCtlType_Dummy,
	DrMdoCtlType_INVALID = UINT8_MAX,
};

enum DrMdoCtlFlag : uint8
{
	DrMdoCtlFlag_Disp,
	DrMdoCtlFlag_Clip,
	DrMdoCtlFlag_Group,
	DrMdoCtlFlag_PendingReleaseEven,
	DrMdoCtlFlag_PendingReleaseOdd,
	DrMdoCtlFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoCtlFlag, DrMdoCtlFlags);

class DrMdoCtl : public mm::NoCopy
{
public:
	explicit DrMdoCtl(uint8 InViewIndex);
	virtual ~DrMdoCtl() = default;
	virtual void Release();
	virtual void SetDisp(bool bInEnable);
	virtual void InitResource();
	virtual void Update();
	virtual void UpdateDispOff();
	virtual void UpdateOffScreen();
	virtual void UpdateShadowCache(uint64 InDirtyTileBitmap);
	virtual void RenderShadow(ml::DrPixelShadowObj* InShadowObj);
	virtual void RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj);
	virtual void RenderShadowCacheAdd(uint32 InTableIndex);
	virtual void RenderShadowCacheOnly();
	virtual void RenderOcclusion();
	void SetGroup(uint8 InGroupIndex);
	void SetName(const char* InName);
	void SetClip(bool bInEnable);
	ml::DrMdoCtlType GetType() const;
	const char* GetName() const;
	uint8 GetViewIndex() const;
	uint8 GetGroupIndex() const;
	uint8 GetDisplayGroup() const;
	bool IsDisp() const;
	bool IsPendingRelease() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoCtl);
	ml::DrManager* DrawManager = nullptr;
	ml::DrMdoCtlType Type = ml::DrMdoCtlType_INVALID;
	uint8 ViewIndex = 0;
	uint8 GroupIndex = 0;
	uint8 DisplayGroup = 0;
	ml::DrMdoCtlFlags Flags;
	mm::Str128 Name;
};

MM_NAMESPACE_END()
