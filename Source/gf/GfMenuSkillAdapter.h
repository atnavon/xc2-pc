#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuSkillAdapterMode : uint32
{
	GfMenuSkillAdapterMode_Text_Name,
	GfMenuSkillAdapterMode_Text_Caption,
	GfMenuSkillAdapterMode_Num_SkillPoint,
	GfMenuSkillAdapterMode_Img_ReleaseFlagIcon,
	GfMenuSkillAdapterMode_Img_ReleaseFlagColorIcon,
	GfMenuSkillAdapterMode_Img_LevelLockIcon,
	GfMenuSkillAdapterMode_Num_Learn,
	GfMenuSkillAdapterMode_Num_LearnMax,
	GfMenuSkillAdapterMode_Num_LevelUnlock,
};

class IGfMenuSkillConverter
{
public:
	MM_RTTI(IGfMenuSkillConverter);

	virtual ~IGfMenuSkillConverter() = default;
	virtual uint32 GetDriverId() = 0;
	virtual uint32 GetLine() = 0;
	virtual uint32 GetLevel() = 0;
	virtual uint32 GetRound() = 0;
};

class GfMenuSkillAdapter : public GfMenuAdapter
{
public:
	static GfMenuSkillAdapter* Create(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound, bool bInAutoUpdate);
	static GfMenuSkillAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, IGfMenuSkillConverter* InConverter, bool bInAutoUpdate);
	static GfMenuSkillAdapter* CreateFromReferenceDriver(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, uint32 InDriverRefIndex, uint32 InLne, uint32 InLevel, uint32 InRoundRefIndex, bool bInAutoUpdate);
	static GfMenuSkillAdapter* CreateFromReferenceDriverLineLevel(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, uint32 InDriverRefIndex, uint32 InLineRefIndex, uint32 InLevelRefIndex, uint32 InRoundRefIndex, bool bInAutoUpdate);

	explicit GfMenuSkillAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuSkillAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Text_Caption();
	bool Update_Num_SkillPoint();
	bool Update_Img_ReleaseFlagIcon();
	bool Update_Img_ReleaseFlagColorIcon();
	bool Update_Img_LevelLock();
	bool Update_Num_Learn();
	bool Update_Num_LearnMax();
	bool Update_Num_LevelUnlock();

private:
	uint32 DriverId = 0;
	uint32 Line = 0;
	uint32 Level = 0;
	uint32 Round = 0;
	IGfMenuSkillConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
