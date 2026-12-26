#include "GfMenuObjCommonStatus.h"

#include "GfBdat_MSG_menu_ideacollar_ms.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDiffAdapter.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuWeaponAdapter.h"
#include "UIO_mnu083_cmn_status.h"

#include "ui/ControlRadarGraph.h"
#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

void GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign InAlign, int32 InPageIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status_dr], GfMenuObjEvent_CommonStatusOpen(InAlign, InPageIndex));

	bOpenDriver = true;
}

void GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign InAlign, int32 InPageIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status_bl], GfMenuObjEvent_CommonStatusOpen(InAlign, InPageIndex));

	bOpenBlade = true;
}

void GfMenuObjCommonStatus::CloseDriver()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status_dr], GfMenuObjEvent_Close());

	bOpenDriver = false;
}

void GfMenuObjCommonStatus::CloseBlade()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status_bl], GfMenuObjEvent_Close());

	bOpenBlade = false;
}

void GfMenuObjCommonStatus::ToggleDriver()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status_dr], GfMenuObjEvent_CommonStatusToggle());

	bOpenDriver = not bOpenDriver;
}

void GfMenuObjCommonStatus::ToggleBlade()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status_bl], GfMenuObjEvent_CommonStatusToggle());

	bOpenBlade = not bOpenBlade;
}

bool GfMenuObjCommonStatus::IsOpenDriver()
{
	return bOpenDriver;
}

bool GfMenuObjCommonStatus::IsOpenBlade()
{
	return bOpenBlade;
}

void GfMenuObjCommonStatus::SetInputEnable()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	EnableInput(MainLayAcc);
}

void GfMenuObjCommonStatus::SetInputDisable()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	DisableInput(MainLayAcc);
}

GfMenuObjCommonStatus::GfMenuObjCommonStatus(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	DriverPageObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BladePageObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
}

GfMenuObjCommonStatus::~GfMenuObjCommonStatus()
{
}

void GfMenuObjCommonStatus::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_CommonStatus, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	CreateListener<CharStatusListener>(this, RootAcc[LAY_status_dr]);
	CreateListener<CharStatusListener>(this, RootAcc[LAY_status_bl]);

	GfMenuObj::Initialize();
}

void GfMenuObjCommonStatus::Finalize()
{
	GfMenuReference::ResetDriverVirtual();
	GfMenuReference::ResetBladeVirtual();

	GfMenuObj::Finalize();
}

void GfMenuObjCommonStatus::SetupDriverPages(ui::ObjAcc InCharStatusLayAcc)
{
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_hp], GfMenuCharDataAdapterMode_Num_MaxHp, 0, true);

	GfMenuCharDataAdapter* HpAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_r_hp], GfMenuCharDataAdapterMode_Num_MaxHp, 0, true);
	GfMenuCharDataAdapter* HpAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_hp], GfMenuCharDataAdapterMode_Num_MaxHp, 0, true);

	HpAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_hp], GfMenuDiffAdapterMode_Disp_SameOn, HpAdapter1, HpAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_dif_hp], GfMenuDiffAdapterMode_Disp_SameOff, HpAdapter1, HpAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_dr_param_l_hp], GfMenuDiffAdapterMode_Col_Color, HpAdapter1, HpAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_str], GfMenuCharDataAdapterMode_Num_Strength, 0, true);

	GfMenuCharDataAdapter* StrengthAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_r_str], GfMenuCharDataAdapterMode_Num_Strength, 0, true);
	GfMenuCharDataAdapter* StrengthAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_str], GfMenuCharDataAdapterMode_Num_Strength, 0, true);

	StrengthAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_str], GfMenuDiffAdapterMode_Disp_SameOn, StrengthAdapter1, StrengthAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_dif_str], GfMenuDiffAdapterMode_Disp_SameOff, StrengthAdapter1, StrengthAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_dr_param_l_str], GfMenuDiffAdapterMode_Col_Color, StrengthAdapter1, StrengthAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_eth], GfMenuCharDataAdapterMode_Num_Ether, 0, true);

	GfMenuCharDataAdapter* EtherAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_r_eth], GfMenuCharDataAdapterMode_Num_Ether, 0, true);
	GfMenuCharDataAdapter* EthrAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_eth], GfMenuCharDataAdapterMode_Num_Ether, 0, true);

	EthrAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_eth], GfMenuDiffAdapterMode_Disp_SameOn, EtherAdapter1, EthrAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_dif_eth], GfMenuDiffAdapterMode_Disp_SameOff, EtherAdapter1, EthrAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_dr_param_l_eth], GfMenuDiffAdapterMode_Col_Color, EtherAdapter1, EthrAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_dex], GfMenuCharDataAdapterMode_Num_Dexterity, 0, true);

	GfMenuCharDataAdapter* DexterityAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_r_dex], GfMenuCharDataAdapterMode_Num_Dexterity, 0, true);
	GfMenuCharDataAdapter* DexterityAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_dex], GfMenuCharDataAdapterMode_Num_Dexterity, 0, true);

	DexterityAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_dex], GfMenuDiffAdapterMode_Disp_SameOn, DexterityAdapter1, DexterityAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_dif_dex], GfMenuDiffAdapterMode_Disp_SameOff, DexterityAdapter1, DexterityAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_dr_param_l_dex], GfMenuDiffAdapterMode_Col_Color, DexterityAdapter1, DexterityAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_agl], GfMenuCharDataAdapterMode_Num_Agility, 0, true);

	GfMenuCharDataAdapter* AglilityAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_r_agl], GfMenuCharDataAdapterMode_Num_Agility, 0, true);
	GfMenuCharDataAdapter* AgilityAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_agl], GfMenuCharDataAdapterMode_Num_Agility, 0, true);

	AgilityAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_agl], GfMenuDiffAdapterMode_Disp_SameOn, AglilityAdapter1, AgilityAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_dif_agl], GfMenuDiffAdapterMode_Disp_SameOff, AglilityAdapter1, AgilityAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_dr_param_l_agl], GfMenuDiffAdapterMode_Col_Color, AglilityAdapter1, AgilityAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_lck], GfMenuCharDataAdapterMode_Num_Luck, 0, true);

	GfMenuCharDataAdapter* LuckAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_r_lck], GfMenuCharDataAdapterMode_Num_Luck, 0, true);
	GfMenuCharDataAdapter* LuckAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_lck], GfMenuCharDataAdapterMode_Num_Luck, 0, true);

	LuckAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_lck], GfMenuDiffAdapterMode_Disp_SameOn, LuckAdapter1, LuckAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_dif_lck], GfMenuDiffAdapterMode_Disp_SameOff, LuckAdapter1, LuckAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_dr_param_l_lck], GfMenuDiffAdapterMode_Col_Color, LuckAdapter1, LuckAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_exp], GfMenuCharDataAdapterMode_Num_DriverExp, 0, true);

	GfMenuCharDataAdapter* ExpAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_exp_n], GfMenuCharDataAdapterMode_Num_DriverExpNext, 0, true);
	GfMenuCharDataAdapter* ExpAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_param_l_exp_n], GfMenuCharDataAdapterMode_Num_DriverExpNextVirtual, 0, true);

	ExpAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_now_exp_n], GfMenuDiffAdapterMode_Disp_SameOn, ExpAdapter1, ExpAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_dr_param_diff_exp_n], GfMenuDiffAdapterMode_Disp_SameOff, ExpAdapter1, ExpAdapter2, true);

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InCharStatusLayAcc[TXT_status_dr_param_bl_name$(i)], GfMenuCharDataAdapterMode_Text_Name, 0, i, true))
		{
			Adapter->SetLinkDispObjHandle(InCharStatusLayAcc[LAY_status_dr_param_bl$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InCharStatusLayAcc[TXT_status_dr_param_bl_comp$(i)], GfMenuCharDataAdapterMode_Text_BladeTrust, 0, i, true);
		GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InCharStatusLayAcc[TXT_status_dr_param_bl_role$(i)], GfMenuCharDataAdapterMode_Text_BladeRoleName, 0, i, true);
	}

	IdeaRadarGraph <<= ui::ControlRadarGraph::Create(InCharStatusLayAcc[POL_status_dr_idea_graph]);

	for (uint32 i = 0; i < GfIdea_COUNT; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InCharStatusLayAcc[TXT_status_dr_idea_lv$(i)], GfMenuCharDataAdapterMode_Num_DriverIdeaLevel, 0, true))
		{
			Adapter->SetIndex(i);
		}

		IdeaRadarGraph->SetNumberPlugin(i, InCharStatusLayAcc[TXT_status_dr_idea_lv$(i)]);

		InCharStatusLayAcc[TXT_status_dr_idea_lv_index$(i)].SetText(ui::Str(menu_ideacollar_ms, i + 1));
	}
}

void GfMenuObjCommonStatus::SetupBladePages(ui::ObjAcc InCharStatusLayAcc)
{
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_name_role], GfMenuCharDataAdapterMode_Text_BladeRoleName, 0, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_atk], GfMenuCharDataAdapterMode_Num_AutoAttackDmg, 0, true);

	GfMenuCharDataAdapter* AttackAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_atk], GfMenuCharDataAdapterMode_Num_AutoAttackDmg, 0, true);
	GfMenuCharDataAdapter* AttackAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_atk], GfMenuCharDataAdapterMode_Num_AutoAttackDmg, 0, true);

	AttackAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_atk], GfMenuDiffAdapterMode_Disp_SameOn, AttackAdapter1, AttackAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_atk], GfMenuDiffAdapterMode_Disp_SameOff, AttackAdapter1, AttackAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_atk], GfMenuDiffAdapterMode_Col_Color, AttackAdapter1, AttackAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_pdef], GfMenuCharDataAdapterMode_Num_PhysDef, 0, true);

	GfMenuCharDataAdapter* PhysicalDefenseAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_pdef], GfMenuCharDataAdapterMode_Num_PhysDef, 0, true);
	GfMenuCharDataAdapter* PhysicalDefenseAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_pdef], GfMenuCharDataAdapterMode_Num_PhysDef, 0, true);

	PhysicalDefenseAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_pdef], GfMenuDiffAdapterMode_Disp_SameOn, PhysicalDefenseAdapter1, PhysicalDefenseAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_pdef], GfMenuDiffAdapterMode_Disp_SameOff, PhysicalDefenseAdapter1, PhysicalDefenseAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_pdef], GfMenuDiffAdapterMode_Col_Color, PhysicalDefenseAdapter1, PhysicalDefenseAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_edef], GfMenuCharDataAdapterMode_Num_EtherDef, 0, true);

	GfMenuCharDataAdapter* EtherDefenseAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_edef], GfMenuCharDataAdapterMode_Num_EtherDef, 0, true);
	GfMenuCharDataAdapter* EtherDefenseAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_edef], GfMenuCharDataAdapterMode_Num_EtherDef, 0, true);

	EtherDefenseAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_edef], GfMenuDiffAdapterMode_Disp_SameOn, EtherDefenseAdapter1, EtherDefenseAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_edef], GfMenuDiffAdapterMode_Disp_SameOff, EtherDefenseAdapter1, EtherDefenseAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_edef], GfMenuDiffAdapterMode_Col_Color, EtherDefenseAdapter1, EtherDefenseAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_cri], GfMenuCharDataAdapterMode_Num_Critical, 0, true);

	GfMenuCharDataAdapter* CriticalAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_cri], GfMenuCharDataAdapterMode_Num_Critical, 0, true);
	GfMenuCharDataAdapter* CriticalAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_cri], GfMenuCharDataAdapterMode_Num_Critical, 0, true);

	CriticalAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_cri], GfMenuDiffAdapterMode_Disp_SameOn, CriticalAdapter1, CriticalAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_cri], GfMenuDiffAdapterMode_Disp_SameOff, CriticalAdapter1, CriticalAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_cri], GfMenuDiffAdapterMode_Col_Color, CriticalAdapter1, CriticalAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_grd], GfMenuCharDataAdapterMode_Num_Guard, 0, true);

	GfMenuCharDataAdapter* GuardAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_grd], GfMenuCharDataAdapterMode_Num_Guard, 0, true);
	GfMenuCharDataAdapter* GuardAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_grd], GfMenuCharDataAdapterMode_Num_Guard, 0, true);

	GuardAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_grd], GfMenuDiffAdapterMode_Disp_SameOn, GuardAdapter1, GuardAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_grd], GfMenuDiffAdapterMode_Disp_SameOff, GuardAdapter1, GuardAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_grd], GfMenuDiffAdapterMode_Col_Color, GuardAdapter1, GuardAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_power], GfMenuCharDataAdapterMode_Num_BladePower, 0, true);

	GfMenuCharDataAdapter* PowerAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_power], GfMenuCharDataAdapterMode_Num_BladePower, 0, true);
	GfMenuCharDataAdapter* PowerAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_power], GfMenuCharDataAdapterMode_Num_BladePower, 0, true);

	PowerAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_power], GfMenuDiffAdapterMode_Disp_SameOn, PowerAdapter1, PowerAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_power], GfMenuDiffAdapterMode_Disp_SameOff, PowerAdapter1, PowerAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_power], GfMenuDiffAdapterMode_Col_Color, PowerAdapter1, PowerAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[IMG_status_bl_param_rank], GfMenuCharDataAdapterMode_Img_BladeRank, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[IMG_status_bl_param_rarity], GfMenuCharDataAdapterMode_Img_BladeRarity, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_name_owner], GfMenuCharDataAdapterMode_Text_BladeDriverName, 0, true);
	GfMenuWeaponAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_name_wpn], GfMenuWeaponAdapterMode_Text_Name, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_txt_kzn_l], GfMenuCharDataAdapterMode_Num_BladeKizunaRingOpen, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_txt_kzn_r], GfMenuCharDataAdapterMode_Num_BladeKizunaRingMax, 0, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_ct], GfMenuCharDataAdapterMode_Num_BladeRecastLevel, 0, true);

	GfMenuCharDataAdapter* RecastAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_r_ct], GfMenuCharDataAdapterMode_Num_BladeRecastLevel, 0, true);
	GfMenuCharDataAdapter* RecastAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_l_ct], GfMenuCharDataAdapterMode_Num_BladeRecastLevel, 0, true);

	RecastAdapter2->SetVirtual(true);

	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_now_ct], GfMenuDiffAdapterMode_Disp_SameOn, RecastAdapter1, RecastAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[LAY_status_bl_param_dif_ct], GfMenuDiffAdapterMode_Disp_SameOff, RecastAdapter1, RecastAdapter2, true);
	GfMenuDiffAdapter::Create(InCharStatusLayAcc[TXT_status_bl_param_l_ct], GfMenuDiffAdapterMode_Col_Color, RecastAdapter1, RecastAdapter2, true);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_name_aff], GfMenuCharDataAdapterMode_Text_BladeTrust, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_idx_buff], GfMenuCharDataAdapterMode_Text_BladeCorrectiveTypeName, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_buff], GfMenuCharDataAdapterMode_Num_BladeCorrectiveValue, 0, true);

	for (uint32 i = 0; i < GF_BLADE_ARTS_MAX + 1; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_sp_name$(i)], GfMenuCharDataAdapterMode_Text_BladeArtsName, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(InCharStatusLayAcc[LAY_status_bl_param_sp$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_sp_cap$(i)], GfMenuCharDataAdapterMode_Text_BladeArtsDesc, 0, true))
		{
			Adapter->SetIndex(i);
		}

		InCharStatusLayAcc[IMG_status_bl_param_sp_icon$(i)].SetImageIndex(i + 1);
	}

	for (uint32 i = 0; i < GF_BLADE_SUPPORT_ARTS_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_bs_name$(i)], GfMenuCharDataAdapterMode_Text_BladeSupportArtsName, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(InCharStatusLayAcc[LAY_status_bl_param_bs$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_bs_cap$(i)], GfMenuCharDataAdapterMode_Text_BladeSupportArtsDesc, 0, true))
		{
			Adapter->SetIndex(i);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_btl_name$(i)], GfMenuCharDataAdapterMode_Text_BladeSkillName, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(InCharStatusLayAcc[LAY_status_bl_param_btl$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_btl_cap$(i)], GfMenuCharDataAdapterMode_Text_BladeSkillDesc, 0, true))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_btl_lv$(i)], GfMenuCharDataAdapterMode_Num_BladeSkillLevel, 0, true))
		{
			Adapter->SetIndex(i);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_fs_name$(i)], GfMenuCharDataAdapterMode_Text_BladeFieldSkillName, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(InCharStatusLayAcc[LAY_status_bl_param_fs$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_fs_cap$(i)], GfMenuCharDataAdapterMode_Text_BladeFieldSkillDesc, 0, true))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InCharStatusLayAcc[TXT_status_bl_param_fs_lv$(i)], GfMenuCharDataAdapterMode_Num_BladeFieldSkillLevel, 0, true))
		{
			Adapter->SetIndex(i);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_ORB_MAX; ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReferenceBladeEquip(InCharStatusLayAcc[TXT_status_bl_param_asc_name$(i)], GfMenuItemAdapterMode_Text_Name, 0, i, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(InCharStatusLayAcc[LAY_status_bl_param_asc$(i)]);
		}

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReferenceBladeEquip(InCharStatusLayAcc[TXT_status_bl_param_asc_cap$(i)], GfMenuItemAdapterMode_Text_Caption, 0, i, true))
		{
			Adapter->SetIndex(i);
		}
	}
}

void GfMenuObjCommonStatus::UpdateBladePage(ui::ObjAcc InCharStatusLayAcc, uint32 InPageIndex)
{
	InCharStatusLayAcc[LAY_status_bl_index].SetDisp(InPageIndex < 2);
	InCharStatusLayAcc[LAY_status_bl_index_sk].SetDisp(InPageIndex >= 2);
	InCharStatusLayAcc[IMG_status_bl_base].SetDisp(InPageIndex < 2);
	InCharStatusLayAcc[IMG_status_bl_base_sk].SetDisp(InPageIndex >= 2);
}

void GfMenuObjCommonStatus::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(MainLayAcc);

			break;
		}
		case GfMenuObjEvent_CommonStatusSetupInput::EventType:
		{
			const GfMenuObjEvent_CommonStatusSetupInput& Event = InEvent.As<GfMenuObjEvent_CommonStatusSetupInput>();

			if (Event.InputObjHandle)
			{
				EnableInput(MainLayAcc);

				if (Event.InputCount != -1)
				{
					SetupInputSelect(MainLayAcc, 0, Event.InputCount);
				}
			}
			else
			{
				DisableInput(MainLayAcc);
			}

			MigrateInput(MainLayAcc, Event.InputObjHandle);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonStatus::CharStatusListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CharStatusLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			if (CharStatusLayAcc.GetNameHash() == LAY_status_dr.NameHash)
			{
				GfMenuCharDataAdapter::CreateFromReferenceDriver(CharStatusLayAcc[TXT_status_dr_index_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);

				GfMenuCharDataAdapter* LevelAdapter1 = GfMenuCharDataAdapter::CreateFromReferenceDriver(CharStatusLayAcc[TXT_status_dr_index_lv], GfMenuCharDataAdapterMode_Num_Level, 0, true);
				GfMenuCharDataAdapter* LevelAdapter2 = GfMenuCharDataAdapter::CreateFromReferenceDriver(CharStatusLayAcc[TXT_status_dr_index_lv_dif], GfMenuCharDataAdapterMode_Num_Level, 0, true);

				LevelAdapter2->SetVirtual(true);

				GfMenuDiffAdapter::Create(CharStatusLayAcc[LAY_status_dr_index_lv], GfMenuDiffAdapterMode_Disp_SameOn, LevelAdapter1, LevelAdapter2, true);
				GfMenuDiffAdapter::Create(CharStatusLayAcc[LAY_status_dr_index_lv_dif], GfMenuDiffAdapterMode_Disp_SameOff, LevelAdapter1, LevelAdapter2, true);

				if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(CharStatusLayAcc[TXT_status_dr_index_class], GfMenuCharDataAdapterMode_Text_DriverClassName, 0, false))
				{
					Adapter->SetVirtual(true);
				}

				This->SetupDriverPages(CharStatusLayAcc);
				This->DriverPageObjList->PickupObj(CharStatusLayAcc, LAY_status_dr_param$);

				bBlade = false;
			}
			else
			{
				GfMenuCharDataAdapter::CreateFromReferenceBlade(CharStatusLayAcc[TXT_status_bl_index_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);
				GfMenuCharDataAdapter::CreateFromReferenceBlade(CharStatusLayAcc[TXT_status_bl_index_name_sk], GfMenuCharDataAdapterMode_Text_Name, 0, false);
				GfMenuCharDataAdapter::CreateFromReferenceBlade(CharStatusLayAcc[IMG_status_bl_index_wpn_icon], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, 0, false);
				GfMenuCharDataAdapter::CreateFromReferenceBlade(CharStatusLayAcc[IMG_status_bl_index_wpn_icon_sk], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, 0, false);
				GfMenuCharDataAdapter::CreateFromReferenceBlade(CharStatusLayAcc[IMG_status_bl_index_elm_icon], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, 0, true);
				GfMenuCharDataAdapter::CreateFromReferenceBlade(CharStatusLayAcc[IMG_status_bl_index_elm_icon_sk], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, 0, true);

				This->SetupBladePages(CharStatusLayAcc);
				This->BladePageObjList->PickupObj(CharStatusLayAcc, LAY_status_bl_param$);

				bBlade = true;
			}

			bOpen = false;
			Align = (GfMenuCommonStatusAlign)-1;
			bFixedPage = false;

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();
			ui::SelectObjList* PageObjList = bBlade ? This->BladePageObjList : This->DriverPageObjList;

			if (Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					ui::ObjAcc PrevPageObjAcc(PageObjList->GetObj(Event.PrevIndex));

					StartControl(PrevPageObjAcc, GfMenuControlBuilder()
						.Motion("cmn_fade_motion_lr", Align == GfMenuCommonStatusAlign_Left ? "fade_out_l" : "fade_out_r")
						.StartDefault()
						.EndDefault()
						.EndHide());
				}

				ui::ObjAcc CurPageObjAcc(PageObjList->GetObj(Event.Index));

				CurPageObjAcc.SetDisp(true);

				StartControl(CurPageObjAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", Align == GfMenuCommonStatusAlign_Left ? "fade_in_l" : "fade_in_r")
					.StartDefault()
					.EndDefault());

				if (bBlade)
				{
					This->UpdateBladePage(CharStatusLayAcc, Event.Index);
				}

				PageObjList->SetIndex(Event.Index);

				if (not bFixedPage)
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuMove);
				}
			}

			break;
		}
		case GfMenuObjEvent_CommonStatusOpen::EventType:
		{
			const GfMenuObjEvent_CommonStatusOpen& Event = InEvent.As<GfMenuObjEvent_CommonStatusOpen>();
			ui::SelectObjList* PageObjList = bBlade ? This->BladePageObjList : This->DriverPageObjList;
			uint32 PageIndex = 0;

			if (Event.PageIndex != NO_INDEX)
			{
				PageIndex = Event.PageIndex;
			}

			if (not bOpen or Align != Event.Align)
			{
				StopControl(CharStatusLayAcc);

				const char* SlotName;

				switch (Event.Align)
				{
					case GfMenuCommonStatusAlign_Left:
						SlotName = "lay_status_L";
						break;
					case GfMenuCommonStatusAlign_Right:
						SlotName = "lay_status_R";
						break;
					case GfMenuCommonStatusAlign_Center:
						SlotName = "lay_status_C";
						break;
					default:
						return;
				}

				mm::Recti16 LayoutRect;

				CharStatusLayAcc.GetLayoutRect(SlotName, LayoutRect);
				CharStatusLayAcc.SetPosition(LayoutRect.Pos);
				CharStatusLayAcc.SetDisp(true);

				StartControl(CharStatusLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", Event.Align == GfMenuCommonStatusAlign_Left ? "fade_in_l" : "fade_in_r")
					.StartDefault()
					.EndDefault());

				for (uint32 i = 0; i < PageObjList->GetSize(); ++i)
				{
					ui::ObjAcc PageLayAcc(PageObjList->GetObj(i));

					if (i == PageIndex)
					{
						PageLayAcc.SetDisp(true);

						PageObjList->SetIndex(i);
					}
					else
					{
						PageLayAcc.SetDisp(false);
					}
				}
			}
			else if (PageIndex != PageObjList->GetIndex())
			{
				StartControl(PageObjList->GetSelectObj(), GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", Align == GfMenuCommonStatusAlign_Left ? "fade_out_l" : "fade_out_r")
					.StartDefault()
					.EndDefault()
					.EndHide());

				PageObjList->SetIndex(PageIndex);

				ui::ObjAcc PageLayAcc(PageObjList->GetSelectObj());

				PageLayAcc.SetDisp(true);

				StartControl(PageLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", Align == GfMenuCommonStatusAlign_Left ? "fade_in_l" : "fade_in_r")
					.StartDefault()
					.EndDefault());
			}

			ui::ObjAcc InputObjAcc;

			if (bBlade)
			{
				This->UpdateBladePage(CharStatusLayAcc, PageIndex);

				InputObjAcc = CharStatusLayAcc[LAY_status_bl_input];
			}
			else
			{
				InputObjAcc = CharStatusLayAcc[LAY_status_dr_input];
			}

			if (Event.PageIndex != NO_INDEX)
			{
				InputObjAcc.SetDisp(false);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_CommonStatusSetupInput());
			}
			else
			{
				InputObjAcc.SetDisp(PageObjList->GetSize() > 1);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_CommonStatusSetupInput(CharStatusLayAcc, PageObjList->GetSize()));
			}

			bOpen = true;
			Align = Event.Align;
			bFixedPage = Event.PageIndex != NO_INDEX;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_CommonStatusSetupInput());

				StartControl(CharStatusLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", Align == GfMenuCommonStatusAlign_Left ? "fade_out_l" : "fade_out_r")
					.StartDefault()
					.EndDefault()
					.EndHide());

				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_CommonStatusToggle::EventType:
		{
			if (bOpen)
			{
				SendEvent(CharStatusLayAcc, GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuClose);
			}
			else
			{
				CharStatusLayAcc.SetDisp(true);

				StartControl(CharStatusLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", Align == GfMenuCommonStatusAlign_Left ? "fade_in_l" : "fade_in_r")
					.StartDefault()
					.EndDefault());

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);

				if (not bFixedPage)
				{
					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_CommonStatusSetupInput(CharStatusLayAcc, -1));
				}

				bOpen = true;
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
