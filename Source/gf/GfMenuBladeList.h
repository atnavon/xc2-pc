#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuBladeInfo
{
	uint16 Id = 0;
	uint16 DriverId = 0;
	uint32 UserData = 0;
};

enum GfMenuBladeListDriverType : uint32
{
	GfMenuBladeListDriverType_All,
	GfMenuBladeListDriverType_Driver,
	GfMenuBladeListDriverType_Reserve,
	GfMenuBladeListDriverType_Party,
};

struct GfMenuBladeListDriverParams : ui::ListInfoParams
{
	GfMenuBladeListDriverType Type = GfMenuBladeListDriverType_All;
	uint32 DriverId = 0;
	bool bKeepInvalid = false;
	bool bBladeSetFilter = false;
	bool bExcludeHana = false;
};

enum GfMenuBladeListTeamType : uint32
{
	GfMenuBladeListTeamType_MercTeam,
	GfMenuBladeListTeamType_Party,
	GfMenuBladeListTeamType_MercAll,
	GfMenuBladeListTeamType_MercReserve,
};

struct GfMenuBladeListTeamParams : ui::ListInfoParams
{
	GfMenuBladeListTeamType Type = GfMenuBladeListTeamType_MercTeam;
	uint32 MercTeamId = 0;
	bool bEmptySpots = false;
};

struct GfMenuBladeListReleasableParams : ui::ListInfoParams
{
};

struct GfMenuBladeListBookParams : ui::ListInfoParams
{
};

class GfMenuBladeList : public ui::ListInfo<GfMenuBladeInfo>
{
public:
	static GfMenuBladeList* Create(const mm::CallInfo& InCallInfo);

	GfMenuBladeList();
	virtual ~GfMenuBladeList() override;
	void SetupFromDriver(const GfMenuBladeListDriverParams& InParams);
	void SetupFromTeam(const GfMenuBladeListTeamParams& InParams);
	void SetupFromReleasable(const GfMenuBladeListReleasableParams& InParams);
	void SetupFromBook(const GfMenuBladeListBookParams& InParams);
	void Sort(uint32 InSortId, bool bInReverse);
	void SortByTime(bool bInDescending);
	void SortByName(bool bInDescending);
	void SortByRarity(bool bInDescending);
	void SortByWeaponType(bool bInDescending);
	void SortByAttribute(bool bInDescending);
	void SortByCreator(bool bInDescending);
	void SortByGender(bool bInDescending);
	void SortByFavorite(bool bInDescending);
	void SortByTrust(bool bInDescending);
	void SortByFieldSkill(uint32 InFieldSkillId);
	void UpdateOwner();
	uint32 GetSelectId() const;
	uint32 GetId(uint32 InIndex, bool bInPageRelative = false) const;
	uint32 FindId(uint32 InId) const;
};

MM_NAMESPACE_END()
