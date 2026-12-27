#include "GfGameLookAt.h"

#include "GfBdat_FLD_LookSet.h"
#include "GfBdat_FLD_LookType.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

const GfLookAtCharaInfo* GfGameLookAt::GetCharaInfo(GfObjType InObjType, uint32 InObjId)
{
	const GfLookAtCharaTable& CharaTable = This->CharaTables[InObjType];

	if (CharaTable.bValid)
	{
		if (InObjId >= CharaTable.FirstId)
		{
			uint32 Index = InObjId - CharaTable.FirstId;

			if (Index < CharaTable.Infos.GetSize())
			{
				return &CharaTable.Infos[Index];
			}
		}
	}

	static GfLookAtCharaInfo DefaultCharaInfo;

	return &DefaultCharaInfo;
}

const GfLookAtLookInfo* GfGameLookAt::GetLookInfo(GfObjType InObjType, uint32 InObjId, GfObjType InTargetObjType, uint32 InTargetObjId)
{
	if (InTargetObjType != GfObjType_Gimmick)
	{
		const GfLookAtCharaInfo* CharaInfo = GetCharaInfo(InObjType, InObjId);
		const GfLookAtCharaInfo* TargetCharaInfo = GetCharaInfo(InTargetObjType, InTargetObjId);

		if (CharaInfo->LookType < GF_LOOK_TYPE_COUNT and TargetCharaInfo->CharaType < GF_LOOK_CHARA_TYPE_COUNT)
		{
			return &This->LookInfos[CharaInfo->LookType][TargetCharaInfo->CharaType];
		}
	}

	static GfLookAtLookInfo DefaultLookInfo;

	return &DefaultLookInfo;
}

float GfGameLookAt::GetMaxRadius()
{
	return This->MaxRadius;
}

float GfGameLookAt::GetMaxUpper()
{
	return This->MaxUpper;
}

float GfGameLookAt::GetMaxLower()
{
	return This->MaxLower;
}

GfGameLookAt::GfGameLookAt()
{
	fw::BdatManager::LoadArchive(GF_BDAT_LAYER_LOOKAT, GfMem_Bdat, "lookat.bdat");

	while (not fw::BdatManager::IsArchiveLoaded(GF_BDAT_LAYER_LOOKAT))
	{
		GfSleepTicks();
	}

	const bdat::Sheet* LookSetSheets[GfObjType_COUNT] =
	{
		nullptr,
		nullptr,
		fw::BdatManager::GetSheet("FLD_LookSetDr"),
		fw::BdatManager::GetSheet("FLD_LookSetBl"),
		nullptr,
		fw::BdatManager::GetSheet("FLD_LookSetEn"),
		fw::BdatManager::GetSheet("FLD_LookSetNpc"),
		fw::BdatManager::GetSheet("FLD_LookSetMob"),
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		nullptr,
	};

	for (uint32 i = 1; i < GfObjType_COUNT; ++i)
	{
		if (const bdat::Sheet* Sheet = LookSetSheets[i])
		{
			GfLookAtCharaTable& CharaTable = CharaTables[i];
			uint32 RefIdMin = UINT32_MAX;
			uint32 RefIdMax = 0;

			for (uint32 IterLookSetId : Sheet)
			{
				uint32 RefId = FLD_LookSet_RefID(IterLookSetId, Sheet);

				RefIdMin = mm::Math::Min(RefIdMin, RefId);
				RefIdMax = mm::Math::Max(RefIdMax, RefId);
			}

			CharaTable.Infos.Initialize(GfMem_Program);
			CharaTable.Infos.Resize(RefIdMax - RefIdMin + 1);
			CharaTable.FirstId = RefIdMin;
			CharaTable.bValid = true;

			for (uint32 IterLookSetId : Sheet)
			{
				uint32 RefId = FLD_LookSet_RefID(IterLookSetId, Sheet);
				uint32 Index = RefId - RefIdMin;
				GfLookAtCharaInfo& CharaInfo = CharaTable.Infos[Index];

				CharaInfo.CharaType = FLD_LookSet_Chara(IterLookSetId, Sheet);

				if (mm::OneOf(i, GfObjType_Driver, GfObjType_Blade))
				{
					CharaInfo.LookType = FLD_LookSet_LookType(IterLookSetId, Sheet);
				}
			}
		}
	}

	const bdat::Sheet* LookTypeSheets[GF_LOOK_TYPE_COUNT] =
	{
		fw::BdatManager::GetSheet("FLD_LookType000"),
		fw::BdatManager::GetSheet("FLD_LookType001"),
		fw::BdatManager::GetSheet("FLD_LookType002"),
	};

	for (uint32 i = 0; i < GF_LOOK_TYPE_COUNT; ++i)
	{
		const bdat::Sheet* Sheet = LookTypeSheets[i];

		for (uint32 IterLookTypeId : Sheet)
		{
			GfLookAtLookInfo& LookInfo = LookInfos[i][FLD_LookType_Chara(IterLookTypeId, Sheet)];

			LookInfo.Radius = FLD_LookType_Radius(IterLookTypeId, Sheet);
			LookInfo.UpperHeight = FLD_LookType_UpperHeight(IterLookTypeId, Sheet);
			LookInfo.LowerHeight = FLD_LookType_LowerHeight(IterLookTypeId, Sheet);
			LookInfo.LookDuration = FLD_LookType_LookTime(IterLookTypeId, Sheet);
			LookInfo.Interval = FLD_LookType_Interval(IterLookTypeId, Sheet);
			LookInfo.Priority = FLD_LookType_Priority(IterLookTypeId, Sheet);

			MaxRadius = mm::Math::Max(MaxRadius, LookInfo.Radius);
			MaxUpper = mm::Math::Max(MaxUpper, LookInfo.UpperHeight);
			MaxLower = mm::Math::Max(MaxLower, LookInfo.LowerHeight);
		}
	}
}

GfGameLookAt::~GfGameLookAt()
{
	fw::BdatManager::UnloadArchive(GF_BDAT_LAYER_LOOKAT);
}
