#include "GfSmallComPneumaParts.h"

#include "GfAppendHandles.h"
#include "GfGameParty.h"
#include "GfObjAcc.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComPneumaParts::Create(uint32 InPartyIndex, bool bInEnable, float InFadeDuration)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComPneumaParts>(MM_TAG_ALLOC(GfMem_Program), InPartyIndex, bInEnable, InFadeDuration));
}

GfSmallComPneumaParts::GfSmallComPneumaParts(uint32 InPartyIndex, bool bInEnable, float InFadeDuration)
	: GfSmallCom(GfSmallComType_PneumaParts)
{
	PartyIndex = InPartyIndex;
	bEnable = bInEnable;
	FadeDuration = InFadeDuration;
}

bool GfSmallComPneumaParts::Update(const fw::UpdateInfo& InUpdateInfo)
{
	FadeElapsed += InUpdateInfo.ElapsedGameTime;

	if (FadeElapsed > FadeDuration)
	{
		FadeElapsed = FadeDuration;
	}

	float Alpha;

	if (FadeDuration <= 0.0f)
	{
		Alpha = 1.0f;
	}
	else
	{
		Alpha = FadeElapsed / FadeDuration;
	}

	if (GfAppendHandles* WeaponAppendHandles = GfGameParty::GetWeaponAppendHandles(PartyIndex))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			GfObjAcc WeaponObjAcc(WeaponAppendHandles->GetObjHandle(i));

			if (WeaponObjAcc)
			{
				uint32 MaxModePartIndex = WeaponObjAcc.GetPartIndex("max_mode");

				if (MaxModePartIndex != NO_INDEX)
				{
					WeaponObjAcc.SetPartAlpha(MaxModePartIndex, bEnable ? Alpha : (1.0f - Alpha));
				}

				uint32 MaxEffPartIndex = WeaponObjAcc.GetPartIndex("max_eff");

				if (MaxEffPartIndex != NO_INDEX)
				{
					WeaponObjAcc.SetPartAlpha(MaxEffPartIndex, bEnable ? Alpha : (1.0f - Alpha));
				}

				uint32 NormalModePartIndex = WeaponObjAcc.GetPartIndex("normal_mode");

				if (NormalModePartIndex != NO_INDEX)
				{
					WeaponObjAcc.SetPartAlpha(NormalModePartIndex, bEnable ? (1.0f - Alpha) : Alpha);
				}

				uint32 NormalEffPartIndex = WeaponObjAcc.GetPartIndex("normal_eff");

				if (NormalEffPartIndex != NO_INDEX)
				{
					WeaponObjAcc.SetPartAlpha(NormalEffPartIndex, bEnable ? (1.0f - Alpha) : Alpha);
				}
			}
		}
	}

	return FadeElapsed >= FadeDuration;
}
