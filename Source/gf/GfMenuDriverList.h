#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuDriverInfo
{
	uint32 Id = 0;
};

enum GfMenuDriverListPartyType : uint32
{
	GfMenuDriverListPartyType_Active,
	GfMenuDriverListPartyType_Reserve,
	GfMenuDriverListPartyType_All,
	GfMenuDriverListPartyType_ActivateUnuse,
};

struct GfMenuDriverListPartyParams : ui::ListInfoParams
{
	GfMenuDriverListPartyType Type = GfMenuDriverListPartyType_Active;
};

class GfMenuDriverList : public ui::ListInfo<GfMenuDriverInfo>
{
public:
	static GfMenuDriverList* Create(const mm::CallInfo& InCallInfo);

	GfMenuDriverList();
	virtual ~GfMenuDriverList() override;
	void SetupFromParty(const GfMenuDriverListPartyParams& InParams);
	uint32 GetSelectId() const;
	uint32 GetId(uint32 InIndex, bool bInPageRelative = false) const;
	uint32 FindId(uint32 InId) const;
};

MM_NAMESPACE_END()
