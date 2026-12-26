#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfQuestCommon.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuQuestAdapterMode : uint32
{
	GfMenuQuestAdapterMode_Text_Title,
	GfMenuQuestAdapterMode_Text_Summary,
	GfMenuQuestAdapterMode_Text_Result,
	GfMenuQuestAdapterMode_Img_NeedCharacter,
	GfMenuQuestAdapterMode_Text_FieldSkill,
	GfMenuQuestAdapterMode_Text_TaskInfo,
	GfMenuQuestAdapterMode_Num_TaskCount,
	GfMenuQuestAdapterMode_Num_TaskMax,
	GfMenuQuestAdapterMode_Num_RewardMoney,
	GfMenuQuestAdapterMode_Num_RewardExp,
	GfMenuQuestAdapterMode_Num_RewardSp,
	GfMenuQuestAdapterMode_Num_RewardCoin,
	GfMenuQuestAdapterMode_Num_RewardMercPoint,
	GfMenuQuestAdapterMode_Img_TaskWeather,
	GfMenuQuestAdapterMode_Img_TaskTime1,
	GfMenuQuestAdapterMode_Img_TaskTime2,
	GfMenuQuestAdapterMode_Img_TaskTime3,
	GfMenuQuestAdapterMode_Disp_TaskHasConditions,
	GfMenuQuestAdapterMode_Disp_TaskComplete,
	GfMenuQuestAdapterMode_Disp_Clear,
	GfMenuQuestAdapterMode_Disp_Active,
	GfMenuQuestAdapterMode_Img_Icon,
	GfMenuQuestAdapterMode_Num_ClearChildQuestCount,
};

class IGfMenuQuestConverter
{
public:
	MM_RTTI(IGfMenuQuestConverter);

	virtual ~IGfMenuQuestConverter() = default;
	virtual void GetQuestHandle(GfQuestHandle& OutQuestHandle) = 0;
};

class GfMenuQuestAdapter : public GfMenuAdapter
{
public:
	static GfMenuQuestAdapter* Create(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, GfQuestHandle InQuestHandle, bool bInAutoUpdate);
	static GfMenuQuestAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, IGfMenuQuestConverter* InConverter, bool bInAutoUpdate);
	static GfMenuQuestAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, GfMenuQuestList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuQuestAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, GfMenuReferenceQuest* InQuestRef, bool bInAutoUpdate);

	explicit GfMenuQuestAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuQuestAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetIndex(uint32 InIndex);
	void SetIndexReference(GfMenuReferenceNumber* InIndexRef);
	bool Update_Text_Title();
	bool Update_Text_Summary();
	bool Update_Text_Result();
	bool Update_Img_NeedCharacter();
	bool Update_Text_FieldSkill();
	bool Update_Text_TaskInfo();
	bool Update_Num_TaskCount();
	bool Update_Num_TaskMax();
	bool Update_Num_RewardMoney();
	bool Update_Num_RewardExp();
	bool Update_Num_RewardSp();
	bool Update_Num_RewardCoin();
	bool Update_Num_RewardMercPoint();
	bool Update_Img_TaskWeather();
	bool Update_Img_TaskTime1();
	bool Update_Img_TaskTime2();
	bool Update_Img_TaskTime3();
	bool Update_Disp_TaskHasConditions();
	bool Update_Disp_TaskComplete();
	bool Update_Disp_Clear();
	bool Update_Disp_Active();
	bool Update_Img_Icon();
	bool Update_Num_ClearChildQuestCount();

private:
	GfQuestHandle QuestHandle;
	uint32 Index = NO_INDEX;
	IGfMenuQuestConverter* Converter = nullptr;
	mm::Ref<GfMenuReferenceNumber> IndexRef;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
