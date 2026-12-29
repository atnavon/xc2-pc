#include "GfDataSound.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

mm::Str128 GfDataSound::GetFullPath(const char* InFileName)
{
	return mm::Str128::Format("sound/se/%s%s", InFileName, ".xsp");
}

bool GfDataSound::GetFootstepSePackFiles(mm::InlineVector<const char*, 2>& OutPackFileNames, GfFootstepType InFootstepType)
{
	switch (InFootstepType)
	{
		case GfFootstepType_Normal:
		{
			OutPackFileNames.Add("se_mov_pc_default");

			break;
		}
		case GfFootstepType_Nopon:
		{
			OutPackFileNames.Add("se_fld_move_nopon");

			break;
		}
		case GfFootstepType_Large:
		{
			OutPackFileNames.Add("se_fld_move_large");

			break;
		}
		case GfFootstepType_Hana:
		{
			OutPackFileNames.Add("se_fld_mov_hana");

			break;
		}
		case GfFootstepType_Animal:
		{
			OutPackFileNames.Add("se_fld_move_beast");

			break;
		}
		case GfFootstepType_Float:
		{
			OutPackFileNames.Add("se_fld_move_float");

			break;
		}
		case GfFootstepType_Hanabuster:
		{
			OutPackFileNames.Add("dlc_fld_hanabuster");
			OutPackFileNames.Add("se_fld_move_large");

			break;
		}
		case GfFootstepType_Hibana:
		{
			OutPackFileNames.Add("dlc_fld_bl400301");

			break;
		}
		case GfFootstepType_Kamuya:
		{
			OutPackFileNames.Add("dlc_fld_bl400201");

			break;
		}
	}

	return not OutPackFileNames.IsEmpty();
}

const char* GfDataSound::GetWeaponSePackFile(uint32 InWeaponTypeId)
{
	if (not InWeaponTypeId)
	{
		return nullptr;
	}

	static constexpr const char* WeaponTypeSoundPacks[] =
	{
		"se_btl_dr_sworda",
		"se_btl_dr_lsword",
		"se_btl_dr_wring",
		"se_btl_dr_toraa",
		"se_btl_dr_torab",
		"se_btl_dr_torac",
		"se_btl_dr_wsword",
		"se_btl_dr_gsword",
		"se_btl_dr_wsickle",
		"se_btl_dr_tomahawk",
		"se_btl_dr_lance",
		"se_btl_dr_ecannon",
		"se_btl_dr_shammer",
		"se_btl_dr_katana",
		"se_btl_dr_bitball",
		"se_btl_dr_kcrow",
		"se_btl_dr_swordd",
		"se_btl_dr_lkatana",
		"se_btl_dr_tonfa",
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
	};

	static_assert(mm::CountOf(WeaponTypeSoundPacks) == GF_WEAPON_TYPE_MAX);

	return WeaponTypeSoundPacks[InWeaponTypeId - 1];
}
