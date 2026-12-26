#include "GfMenuBattleAdapter.h"

#include "GfBdat_BTL_Arts_Dr.h"
#include "GfDataDriverArts.h"
#include "GfDataMenu.h"
#include "GfGameArena.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfMenuManager.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"

#include "btl/ArtsData.h"
#include "btl/Utility.h"

#include "ui/ObjPluginTime.h"

class GfMenuBattleReferenceIndexConverter : public IGfMenuBattleConverter
{
public:
	MM_RTTI_CHILD(GfMenuBattleReferenceIndexConverter, IGfMenuBattleConverter);

	virtual void GetIndex(int32& OutIndex) override
	{
		if (IndexRef)
		{
			OutIndex = IndexRef->GetValue();
		}
	}

	mm::Ref<GfMenuReferenceNumber> IndexRef;
};

GfMenuBattleAdapter* GfMenuBattleAdapter::Create(ui::ObjHandle InObjHandle, GfMenuBattleAdapterMode InMode)
{
	bool (GfMenuBattleAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuBattleAdapterMode_Num_ArtsSlotRecast:
			Callback = &GfMenuBattleAdapter::Update_Num_ArtsSlotRecast;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Img_ArtsSlotIconType:
			Callback = &GfMenuBattleAdapter::Update_Img_ArtsSlotIconType;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuBattleAdapterMode_Img_ArtsSlotIconEnhance:
			Callback = &GfMenuBattleAdapter::Update_Img_ArtsSlotIconEnhance;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuBattleAdapterMode_Img_ArtsSlotIconReaction:
			Callback = &GfMenuBattleAdapter::Update_Img_ArtsSlotIconReaction;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuBattleAdapterMode_Img_ArtsSlotIconRange:
			Callback = &GfMenuBattleAdapter::Update_Img_ArtsSlotIconRange;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuBattleAdapterMode_Text_ArtsSlotName:
			Callback = &GfMenuBattleAdapter::Update_Text_ArtsSlotName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuBattleAdapterMode_Text_ArtsSlotInfo:
			Callback = &GfMenuBattleAdapter::Update_Text_ArtsSlotInfo;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuBattleAdapterMode_Img_ArtsFightComboIcon:
			Callback = &GfMenuBattleAdapter::Update_Img_ArtsFightComboIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuBattleAdapterMode_Disp_ArtsSlotEnable:
			Callback = &GfMenuBattleAdapter::Update_Disp_ArtsSlotEnable;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuBattleAdapterMode_Num_PartyGauge:
			Callback = &GfMenuBattleAdapter::Update_Num_PartyGauge;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Num_PartyGaugeAll:
			Callback = &GfMenuBattleAdapter::Update_Num_PartyGaugeAll;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Num_ChainAttackDamageRate:
			Callback = &GfMenuBattleAdapter::Update_Num_ChainAttackDamageRate;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuBattleAdapterMode_Num_ChainAttackOverkillBonus:
			Callback = &GfMenuBattleAdapter::Update_Num_ChainAttackOverkillBonus;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuBattleAdapterMode_Num_ChainAttackTotalDamage:
			Callback = &GfMenuBattleAdapter::Update_Num_ChainAttackTotalDamage;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999999;
			break;
		case GfMenuBattleAdapterMode_Num_ChainAttackBurstCount:
			Callback = &GfMenuBattleAdapter::Update_Num_ChainAttackBurstCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuBattleAdapterMode_Num_ElemComboEffTime:
			Callback = &GfMenuBattleAdapter::Update_Num_ElemComboEffTime;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Disp_ArtsRange:
			Callback = &GfMenuBattleAdapter::Update_Disp_ArtsRange;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuBattleAdapterMode_Col_ReverseIconCol:
			Callback = &GfMenuBattleAdapter::Update_Col_ReverseIconCol;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		case GfMenuBattleAdapterMode_Time_BattleTime:
			Callback = &GfMenuBattleAdapter::Update_Time_BattleTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_MinuteSecond;
			break;
		case GfMenuBattleAdapterMode_Num_BattleChallengeEtherCube:
			Callback = &GfMenuBattleAdapter::Update_Num_BattleChallengeEtherCube;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ETHER_CUBE_MAX;
			break;
		case GfMenuBattleAdapterMode_Num_BattleChallengeScore:
			Callback = &GfMenuBattleAdapter::Update_Num_BattleChallengeScore;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ARENA_SCORE_MAX;
			break;
		case GfMenuBattleAdapterMode_Num_BattleChallengeScoreNeed:
			Callback = &GfMenuBattleAdapter::Update_Num_BattleChallengeScoreNeed;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ARENA_SCORE_MAX;
			break;
		case GfMenuBattleAdapterMode_Num_BattleChallengeBoxRate:
			Callback = &GfMenuBattleAdapter::Update_Num_BattleChallengeBoxRate;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Num_VisionTimeRatio:
			Callback = &GfMenuBattleAdapter::Update_Num_VisionTimeRatio;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Num_OCGGearCount:
			Callback = &GfMenuBattleAdapter::Update_Num_OCGGearCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = btl::OCG_COUNT_MAX;
			break;
		case GfMenuBattleAdapterMode_Num_OCGTimeRatio:
			Callback = &GfMenuBattleAdapter::Update_Num_OCGTimeRatio;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuBattleAdapterMode_Num_OCGBonus:
			Callback = &GfMenuBattleAdapter::Update_Num_OCGBonus;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = btl::OCG_BONUS_MAX;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuBattleAdapter* Adapter = mm::New<GfMenuBattleAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuBattleAdapter* GfMenuBattleAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuBattleAdapterMode InMode, IGfMenuBattleConverter* InConverter)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(InObjHandle, InMode);

	if (Adapter)
	{
		Adapter->Converter = InConverter;
	}
	else
	{
		mm::Delete(GfMem_Program, InConverter);
	}

	return Adapter;
}

GfMenuBattleAdapter* GfMenuBattleAdapter::CreateFromReferenceIndex(ui::ObjHandle InObjHandle, GfMenuBattleAdapterMode InMode, GfMenuReferenceNumber* InIndexRef)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuBattleReferenceIndexConverter* Converter = mm::New<GfMenuBattleReferenceIndexConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->IndexRef = InIndexRef;

	return CreateFromConverter(InObjHandle, InMode, Converter);
}

GfMenuBattleAdapter::GfMenuBattleAdapter(ui::ObjPlugin* InPlugin)
	: GfMenuAdapter(InPlugin, true, true)
{
}

GfMenuBattleAdapter::~GfMenuBattleAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuBattleAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		int32 NewIndex = 0;

		Converter->GetIndex(NewIndex);

		if (Index != NewIndex)
		{
			Index = NewIndex;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		if (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle) or GfMenuManager::IsBattleState(GfMenuBattleState_Battle))
		{
			bool bDisp = false;

			if (Index != NO_INDEX)
			{
				bDisp = Callback();
			}

			SetDisp(bDisp);

			GfMenuAdapter::Update(InUpdateInfo);
		}
	}
}

void GfMenuBattleAdapter::SetIndex(int32 InIndex)
{
	Index = InIndex;
}

bool GfMenuBattleAdapter::Update_Num_ArtsSlotRecast()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	SetNumber(mm::Math::Trunc(SlotInfo.RecastRate * 100.0f));

	return SlotInfo.RecastRate > 0.0f;
}

bool GfMenuBattleAdapter::Update_Img_ArtsSlotIconType()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	const GfMenuArtsIconInfo& IconInfo = GfMenuReference::GetArtsPaletteIconInfo(Index);

	SetNumber(IconInfo.Type);

	return true;
}

bool GfMenuBattleAdapter::Update_Img_ArtsSlotIconEnhance()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	const GfMenuArtsIconInfo& IconInfo = GfMenuReference::GetArtsPaletteIconInfo(Index);

	SetNumber(IconInfo.Enhance);

	return true;
}

bool GfMenuBattleAdapter::Update_Img_ArtsSlotIconReaction()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	const GfMenuArtsIconInfo& IconInfo = GfMenuReference::GetArtsPaletteIconInfo(Index);

	SetNumber(IconInfo.Reaction);

	return true;
}

bool GfMenuBattleAdapter::Update_Img_ArtsSlotIconRange()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	const GfMenuArtsIconInfo& IconInfo = GfMenuReference::GetArtsPaletteIconInfo(Index);

	SetNumber(IconInfo.Range);

	return true;
}

bool GfMenuBattleAdapter::Update_Text_ArtsSlotName()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	SetText(GfDataDriverArts::GetName(SlotInfo.Id));

	return true;
}

bool GfMenuBattleAdapter::Update_Text_ArtsSlotInfo()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	SetText(GfDataDriverArts::GetCaption(SlotInfo.Id));

	return true;
}

bool GfMenuBattleAdapter::Update_Img_ArtsFightComboIcon()
{
	const GfMenuArtsSlotInfo& SlotInfo = GfMenuReference::GetArtsPaletteSlotInfo(Index);

	if (not SlotInfo.Id)
	{
		return false;
	}

	const btl::ArtsData& ArtsData = btl::Utility::GetArtsData(btl::ArtsDataType_Driver, SlotInfo.Id);
	btl::FightComboType FightComboType = ArtsData.GetFightCombo();

	if (FightComboType == btl::FightComboType_None)
	{
		return false;
	}

	SetNumber(FightComboType - 1);

	return true;
}

bool GfMenuBattleAdapter::Update_Disp_ArtsSlotEnable()
{
	if (GfMenuReference::IsArtsPaletteEnable(Index))
	{
		return true;
	}

	GfMenuArtsPaletteDisableFlags DisableFlags = GfMenuReference::GetArtsPaletteDisableFlags(Index);

	if (DisableFlags == GfMenuArtsPaletteDisableFlag_Reaction)
	{
		return true;
	}

	return false;
}

bool GfMenuBattleAdapter::Update_Num_PartyGauge()
{
	uint32 GaugeValue = mm::Math::Clamp((int32)GfGameParty::GetPartyGauge() - (int32)(Index * btl::PARTY_GAUGE_SEGMENT_MAX), 0, btl::PARTY_GAUGE_SEGMENT_MAX);

	SetNumber(GaugeValue);

	return true;
}

bool GfMenuBattleAdapter::Update_Num_PartyGaugeAll()
{
	uint32 GaugeValue = mm::Math::FDiv(GfGameParty::GetPartyGauge(), btl::PARTY_GAUGE_MAX) * 100.0f;

	if (GaugeValue == 0)
	{
		SetNumber(0);

		return false;
	}

	SetNumber(GaugeValue);

	return true;
}

bool GfMenuBattleAdapter::Update_Num_ChainAttackDamageRate()
{
	SetNumber(mm::Math::Trunc(GfMenuReference::GetChainAttackDamageRate() * 100.0f));

	return true;
}

bool GfMenuBattleAdapter::Update_Num_ChainAttackOverkillBonus()
{
	SetNumber(GfMenuReference::GetChainAttackOverkillBonus());

	return true;
}

bool GfMenuBattleAdapter::Update_Num_ChainAttackTotalDamage()
{
	SetNumber(GfMenuReference::GetChainAttackTotalDamage());

	return true;
}

bool GfMenuBattleAdapter::Update_Num_ChainAttackBurstCount()
{
	SetNumber(GfMenuReference::GetChainAttackBurstCount());

	return true;
}

bool GfMenuBattleAdapter::Update_Num_ElemComboEffTime()
{
	if (GfMenuReference::GetElementalEffectType() == btl::ElementalEffectType_None)
	{
		return false;
	}

	SetNumber(mm::Math::Trunc(GfMenuReference::GetElementalEffectRemainingTimeRatio() * 100.0f));

	return true;
}

bool GfMenuBattleAdapter::Update_Disp_ArtsRange()
{
	return GfMenuReference::IsWeaponJustRange();
}

bool GfMenuBattleAdapter::Update_Col_ReverseIconCol()
{
	if (not GfMenuReference::IsShiftPaletteDisp(Index))
	{
		return false;
	}

	if (GfMenuReference::IsShiftPaletteEnable(Index))
	{
		SetColor("white");
	}
	else
	{
		SetColor("gray");
	}

	return true;
}

bool GfMenuBattleAdapter::Update_Time_BattleTime()
{
	uint32 BattleTime = mm::Math::Trunc(GfMenuReference::GetBattleTime());
	mm::DateTime Time;

	Time.Minute = mm::Math::Min(BattleTime / 60, 99);
	Time.Second = BattleTime % 60;

	SetTime(Time);

	return true;
}

bool GfMenuBattleAdapter::Update_Num_BattleChallengeEtherCube()
{
	if (not GfGameManager::IsBattleChallengeActive())
	{
		return false;
	}

	SetNumber(GfGameArena::GetMenuInfo().EtherCube);

	return true;
}

bool GfMenuBattleAdapter::Update_Num_BattleChallengeScore()
{
	if (not GfGameManager::IsBattleChallengeActive())
	{
		return false;
	}

	SetNumber(GfGameArena::GetMenuInfo().Score);

	return true;
}

bool GfMenuBattleAdapter::Update_Num_BattleChallengeScoreNeed()
{
	if (not GfGameManager::IsBattleChallengeActive())
	{
		return false;
	}

	SetNumber(GfGameArena::GetMenuInfo().NeedDefeat);

	return true;
}

bool GfMenuBattleAdapter::Update_Num_BattleChallengeBoxRate()
{
	if (not GfGameManager::IsBattleChallengeActive())
	{
		return false;
	}

	SetNumber(mm::Math::Trunc(GfGameArena::GetMenuInfo().BoxRates[Index] * 100.0f));

	return true;
}

bool GfMenuBattleAdapter::Update_Num_VisionTimeRatio()
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return false;
	}

	SetNumber(mm::Math::Trunc(GfMenuReference::GetVisionTimeRatio() * 100.0f));

	return true;
}

bool GfMenuBattleAdapter::Update_Num_OCGGearCount()
{
	SetNumber(GfMenuReference::GetOCGCount());

	return true;
}

bool GfMenuBattleAdapter::Update_Num_OCGTimeRatio()
{
	SetNumber(mm::Math::Trunc(GfMenuReference::GetOCGTimeRatio() * 100.0f));

	return true;
}

bool GfMenuBattleAdapter::Update_Num_OCGBonus()
{
	uint32 Bonus;

	switch (Index)
	{
		case 0:
			Bonus = GfMenuReference::GetOCGDamageBonus();
			break;
		case 1:
			Bonus = GfMenuReference::GetOCGResistBonus();
			break;
		case 2:
			Bonus = GfMenuReference::GetOCGRecastBonus();
			break;
		default:
			return false;
	}

	SetNumber(Bonus);

	return true;
}
