#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfMenuDriverArtsList.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuDriverArtsAdapterMode : uint32
{
	GfMenuDriverArtsAdapterMode_Text_Name,
	GfMenuDriverArtsAdapterMode_Text_Description,
	GfMenuDriverArtsAdapterMode_Img_Type,
	GfMenuDriverArtsAdapterMode_Img_Enhance,
	GfMenuDriverArtsAdapterMode_Img_React,
	GfMenuDriverArtsAdapterMode_Img_Range,
	GfMenuDriverArtsAdapterMode_Num_WeaponPoint,
	GfMenuDriverArtsAdapterMode_Img_Level,
	GfMenuDriverArtsAdapterMode_Num_Level,
	GfMenuDriverArtsAdapterMode_Num_ReleaseLevel,
	GfMenuDriverArtsAdapterMode_Text_Type,
	GfMenuDriverArtsAdapterMode_Text_Range,
	GfMenuDriverArtsAdapterMode_Text_React,
	GfMenuDriverArtsAdapterMode_Num_Damage,
	GfMenuDriverArtsAdapterMode_Num_Recast,
	GfMenuDriverArtsAdapterMode_Text_EnhanceDescription,
	GfMenuDriverArtsAdapterMode_Img_ReleaseLevel,
	GfMenuDriverArtsAdapterMode_Num_DamageNextLevel,
	GfMenuDriverArtsAdapterMode_Num_RecastNextLevel,
	GfMenuDriverArtsAdapterMode_Text_EnhanceDescriptionNextLevel,
	GfMenuDriverArtsAdapterMode_Disp_LevelMax,
	GfMenuDriverArtsAdapterMode_Text_Index,
};

class IGfMenuDriverArtsConverter
{
public:
	MM_RTTI(IGfMenuDriverArtsConverter);

	virtual ~IGfMenuDriverArtsConverter() = default;
	virtual uint32 GetDriverId() = 0;
	virtual GfMenuDriverArtsInfo GetArtsInfo() = 0;
};

class GfMenuDriverArtsAdapter : public GfMenuAdapter
{
public:
	static GfMenuDriverArtsAdapter* Create(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, const GfMenuDriverArtsInfo& InArtsInfo, uint32 InDriverId, bool bInAutoUpdate);
	static GfMenuDriverArtsAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, IGfMenuDriverArtsConverter* InConverter, bool bInAutoUpdate);
	static GfMenuDriverArtsAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, GfMenuDriverArtsList* InList, uint32 InIndex, uint32 InDriverId, bool bInAutoUpdate);
	static GfMenuDriverArtsAdapter* CreateFromListReferenceDriver(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, GfMenuDriverArtsList* InList, uint32 InIndex, uint32 InDriverRefIndex, bool bInAutoUpdate);
	static GfMenuDriverArtsAdapter* CreateFromListReferenceIndexReferenceDriver(ui::ObjHandle InObjHandle, GfMenuDriverArtsAdapterMode InMode, GfMenuDriverArtsList* InList, GfMenuReferenceNumber* InIndexRef, uint32 InDriverRefIndex, bool bInAutoUpdate);

	explicit GfMenuDriverArtsAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuDriverArtsAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetReleaseLevel(uint32 InLevel);
	bool Update_Text_Name();
	bool Update_Text_Description();
	bool Update_Img_Type();
	bool Update_Img_Enhance();
	bool Update_Img_React();
	bool Update_Img_Range();
	bool Update_Num_Wp();
	bool Update_Img_Level();
	bool Update_Num_Level();
	bool Update_Num_ReleaseLevel();
	bool Update_Text_Type();
	bool Update_Text_Range();
	bool Update_Text_React();
	bool Update_Num_Damage();
	bool Update_Num_Recast();
	bool Update_Text_EnhanceDescription();
	bool Update_Img_ReleaseLevel();
	bool Update_Num_DamageNextLevel();
	bool Update_Num_RecastNextLevel();
	bool Update_Text_EnhanceDescriptionNextLevel();
	bool Update_Disp_LevelMax();
	bool Update_Text_Index();

private:
	GfMenuDriverArtsInfo ArtsInfo;
	uint32 DriverId = 0;
	uint32 ReleaseLevel = 0;
	IGfMenuDriverArtsConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
