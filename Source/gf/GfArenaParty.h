#pragma once

#include "gf.h"

#include "GfArenaCommon.h"

MM_NAMESPACE(gf)

class GfArenaParty : mm::NoCopy
{
public:
	GfArenaParty();
	~GfArenaParty();
	bool SetupParty(const GfArenaStartInfo& InStartInfo);
	bool CheckCondition(const GfArenaStartInfo& InStartInfo);
	bool CheckPartyCount(const GfArenaStartInfo& InStartInfo);
	bool CheckDriver(const GfArenaStartInfo& InStartInfo);
	void ChangeParty(const GfArenaStartInfo& InStartInfo);
	void SetupDriverLimit(const GfArenaStartInfo& InStartInfo);
	void RestoreDriverLimit();
	void SetupBladeLimit(const GfArenaStartInfo& InStartInfo);
	void AddFieldBlade();
	void RemoveFieldBlade();
	uint32 GetWeaponDamage(const GfArenaStartInfo& InStartInfo, GfObjHandle InObjHandle) const;

private:
	GfPartyInfo PartyInfo;
	GfArenaLimitInfo LimitInfo;
};

MM_NAMESPACE_END()
