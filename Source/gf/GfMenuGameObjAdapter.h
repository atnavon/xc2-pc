#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "IGfMenuGameObjAdapter.h"
#include "IGfMenuPartyBladeAdapter.h"
#include "IGfMenuPartyDriverAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuGameObjAdapterMode : uint32
{
	GfMenuGameObjAdapterMode_Num_Hp,
	GfMenuGameObjAdapterMode_Disp_Battle,
	GfMenuGameObjAdapterMode_Disp_InfoBody,
	GfMenuGameObjAdapterMode_Disp_Info,
	GfMenuGameObjAdapterMode_Img_InfoIcon,
	GfMenuGameObjAdapterMode_Disp_Target,
	GfMenuGameObjAdapterMode_Disp_Access,
	GfMenuGameObjAdapterMode_Num_EnemyLevel,
	GfMenuGameObjAdapterMode_Text_EnemyArtsName,
	GfMenuGameObjAdapterMode_Num_EnemyArtsId,
	GfMenuGameObjAdapterMode_Text_EnemyElemComboName,
	GfMenuGameObjAdapterMode_Disp_EnemyAggressive,
	GfMenuGameObjAdapterMode_Disp_EnemyLink,
	GfMenuGameObjAdapterMode_Disp_EnemyArts,
	GfMenuGameObjAdapterMode_Img_EnemyFightComboIcon,
	GfMenuGameObjAdapterMode_Text_EnemyFightComboName,
	GfMenuGameObjAdapterMode_Num_EnemyFightComboTime,
	GfMenuGameObjAdapterMode_Disp_EnemyFightComboSuspend,
	GfMenuGameObjAdapterMode_Num_EnemyElemComboLevel,
	GfMenuGameObjAdapterMode_Num_EnemyElemComboTime,
	GfMenuGameObjAdapterMode_Disp_EnemyElemComboState,
	GfMenuGameObjAdapterMode_Img_EnemyElemComboAttrIcon,
	GfMenuGameObjAdapterMode_Col_EnemyElemComboAttrColor,
	GfMenuGameObjAdapterMode_Disp_EnemyElemComboSuspend,
	GfMenuGameObjAdapterMode_Img_EnemyWeakAttrIcon,
	GfMenuGameObjAdapterMode_Disp_EnemyResAttrOn,
	GfMenuGameObjAdapterMode_Disp_EnemyResAttrTarget,
	GfMenuGameObjAdapterMode_Disp_EnemyResAttrBurst,
	GfMenuGameObjAdapterMode_Img_EnemyResAttrHp,
	GfMenuGameObjAdapterMode_Num_EnemyElementalEffectType,
	GfMenuGameObjAdapterMode_Img_EnemyTypeIcon,
	GfMenuGameObjAdapterMode_Img_EnemyScout,
	GfMenuGameObjAdapterMode_Disp_EnemyAngry,
	GfMenuGameObjAdapterMode_Disp_EnemyAwake,
	GfMenuGameObjAdapterMode_Num_BladeKizuna,
	GfMenuGameObjAdapterMode_Num_BladeArts,
	GfMenuGameObjAdapterMode_Num_BladeArtsLevel,
	GfMenuGameObjAdapterMode_Num_BladeChangeRecast,
	GfMenuGameObjAdapterMode_Num_BladeAwakeningRemaining,
	GfMenuGameObjAdapterMode_Disp_BladeCurrent,
	GfMenuGameObjAdapterMode_Disp_BladeComboReady,
};

class IGfMenuGameObjConverter
{
public:
	MM_RTTI(IGfMenuGameObjConverter);

	virtual ~IGfMenuGameObjConverter() = default;
	virtual GfObjHandle GetGameObjHandle() = 0;
};

class GfMenuGameObjAdapter : public GfMenuAdapter, public IGfMenuGameObjAdapter, public IGfMenuPartyDriverAdapter, public IGfMenuPartyBladeAdapter
{
public:
	static GfMenuGameObjAdapter* Create(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, GfObjHandle InGameObjHandle, bool bInAutoUpdate);
	static GfMenuGameObjAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, IGfMenuGameObjConverter* InConverter, bool bInAutoUpdate);
	static GfMenuGameObjAdapter* CreateFromPartyDriver(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, uint32 InPartyIndex, bool bInAutoUpdate);
	static GfMenuGameObjAdapter* CreateFromPartyBlade(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, uint32 InPartyIndex, uint32 InBladeSlot, bool bInAutoUpdate, bool bInBeforeBattle);
	static GfMenuGameObjAdapter* CreateFromTargetEnemy(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, bool bInAutoUpdate);

	explicit GfMenuGameObjAdapter(ui::ObjPlugin* InPlugin, bool bInAlwaysActive, bool bInAutoUpdate);
	virtual ~GfMenuGameObjAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void ChangeGameObj(GfObjHandle InObjHandle) override;
	virtual void ChangePartyDriver(uint32 InPartyIndex) override;
	virtual void ChangePartyBlade(uint32 InPartyIndex, uint32 InBladeSlot) override;
	void SetIndex(int32 InIndex);
	bool Update_Num_Hp();
	bool Update_Disp_Battle();
	bool Update_Disp_InfoBody();
	bool Update_Disp_Info();
	bool Update_Img_InfoIcon();
	bool Update_Disp_Target();
	bool Update_Disp_Access();
	bool Update_Num_EnemyLevel();
	bool Update_Text_EnemyArtsName();
	bool Update_Num_EnemyArtsId();
	bool Update_Text_EnemyElemComboName();
	bool Update_Disp_EnemyAggressive();
	bool Update_Disp_EnemyLink();
	bool Update_Disp_EnemyArts();
	bool Update_Img_EnemyFightComboIcon();
	bool Update_Text_EnemyFightComboName();
	bool Update_Num_EnemyFightComboTime();
	bool Update_Disp_EnemyFightComboSuspend();
	bool Update_Num_EnemyElemComboLevel();
	bool Update_Num_EnemyElemComboTime();
	bool Update_Disp_EnemyElemComboState();
	bool Update_Img_EnemyElemComboAttrIcon();
	bool Update_Col_EnemyElemComboAttrColor();
	bool Update_Disp_EnemyElemComboSuspend();
	bool Update_Img_EnemyWeakAttrIcon();
	bool Update_Disp_EnemyResAttrOn();
	bool Update_Disp_EnemyResAttrTarget();
	bool Update_Disp_EnemyResAttrBurst();
	bool Update_Img_EnemyResAttrHp();
	bool Update_Num_EnemyElementalEffectType();
	bool Update_Img_EnemyTypeIcon();
	bool Update_Img_EnemyScout();
	bool Update_Disp_EnemyAngry();
	bool Update_Disp_EnemyAwake();
	bool Update_Num_BladeKizuna();
	bool Update_Num_BladeArts();
	bool Update_Num_BladeArtsLevel();
	bool Update_Num_BladeChangeRecast();
	bool Update_Num_AwakeningRemaining();
	bool Update_Disp_BladeDispCurrent();
	bool Update_Disp_BladeComboReady();

private:
	GfObjHandle ObjHandle;
	int32 Index = 0;
	IGfMenuGameObjConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
