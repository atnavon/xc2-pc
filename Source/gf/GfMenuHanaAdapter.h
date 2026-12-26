#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuHanaAdapterMode : uint32
{
	GfMenuHanaAdapterMode_Num_Crystal,
	GfMenuHanaAdapterMode_Num_EquipPower,
	GfMenuHanaAdapterMode_Num_MaxPower,
	GfMenuHanaAdapterMode_Text_Role,
	GfMenuHanaAdapterMode_Text_Attribute,
	GfMenuHanaAdapterMode_Img_Attribute,
	GfMenuHanaAdapterMode_Img_Bustup,
	GfMenuHanaAdapterMode_Img_Equip,
	GfMenuHanaAdapterMode_Num_PowerRank,
	GfMenuHanaAdapterMode_Num_MaxPowerRank,
	GfMenuHanaAdapterMode_Img_PartsExpand,
	GfMenuHanaAdapterMode_Col_Equip,
};

class IGfMenuHanaConverter
{
public:
	MM_RTTI(IGfMenuHanaConverter);

	virtual ~IGfMenuHanaConverter() = default;
	virtual uint32 GetBladeId() = 0;
};

class GfMenuHanaAdapter : public GfMenuAdapter
{
public:
	static GfMenuHanaAdapter* Create(ui::ObjHandle InObjHandle, GfMenuHanaAdapterMode InMode, uint32 InBladeId, bool bInAutoUpdate);
	static GfMenuHanaAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuHanaAdapterMode InMode, IGfMenuHanaConverter* InConverter, bool bInAutoUpdate);
	static GfMenuHanaAdapter* CreateFromReferenceIndex(ui::ObjHandle InObjHandle, GfMenuHanaAdapterMode InMode, uint32 InBladeRefIndex, bool bInAutoUpdate);

	explicit GfMenuHanaAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuHanaAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetPartsId(uint32 InPartsId);
	bool Update_Num_Crystal();
	bool Update_Num_EquipPower();
	bool Update_Num_MaxPower();
	bool Update_Text_Role();
	bool Update_Text_Attribute();
	bool Update_Img_Attribute();
	bool Update_Img_Bustup();
	bool Update_Img_Equip();
	bool Update_Num_PowerRank();
	bool Update_Num_MaxPowerRank();
	bool Update_Img_PartsExpand();
	bool Update_Col_Equip();

private:
	uint32 BladeId = 0;
	uint32 PartsId = 0;
	IGfMenuHanaConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
