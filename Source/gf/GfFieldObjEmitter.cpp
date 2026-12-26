#include "GfFieldObjEmitter.h"

#include "GfBdat_BTL_ChBtlRewardItem.h"
#include "GfBdat_BTL_ChBtlRewardSet.h"
#include "GfBdat_FLD_SalvageItemSet.h"
#include "GfDataFlags.h"
#include "GfDataItem.h"
#include "GfFieldObjDropItem.h"
#include "GfItemUtil.h"

#include "bdat/Sheet.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

GfFieldObjEmitter::GfFieldObjEmitter()
{
}

GfFieldObjEmitter::~GfFieldObjEmitter()
{
}

void GfFieldObjEmitter::Create(const GfFieldObjEmitterParams& InParams)
{
	Dispose();

	Params = InParams;

	UpdateFunc = &GfFieldObjEmitter::SeqWaitBeginDrop;
}

void GfFieldObjEmitter::Dispose()
{
	Params = GfFieldObjEmitterParams();
	Elapsed = 0.0f;
	EndDropTime = 0.0f;
	bEnd = false;
}

void GfFieldObjEmitter::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	Elapsed += InDeltaTime;

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void GfFieldObjEmitter::SeqWaitBeginDrop(float InDeltaTime)
{
	if (Elapsed < Params.BeginDropTime)
	{
		return;
	}

	GfDropItemEmitParams EmitParams;

	if (Params.bBattleChallenge)
	{
		CreateItemInfosBattleChallenge(EmitParams);
	}
	else
	{
		CreateItemInfos(EmitParams);
	}

	EmitParams.Position = Params.Position;
	EmitParams.Rotation = Params.Rotation;
	EmitParams.Angle = Params.Angle;
	EmitParams.Distance = Params.Distance;
	EmitParams.InitWaitTime = Params.InitWaitTime;
	EmitParams.InitWaitTimeRand = Params.InitWaitTimeRand;

	EndDropTime = Elapsed + GfFieldObjDropItem::EmitDropItems(EmitParams);

	UpdateFunc = &GfFieldObjEmitter::SeqWaitEndDrop;
}

void GfFieldObjEmitter::SeqWaitEndDrop(float InDeltaTime)
{
	if (Elapsed < EndDropTime)
	{
		return;
	}

	bEnd = true;
	UpdateFunc = nullptr;
}

static constexpr const char* ItemSetPropertyNames[][3] =
{
	{ "itm0ID", "itm0Num", "itm0Per" },
	{ "itm1ID", "itm1Num", "itm1Per" },
	{ "itm2ID", "itm2Num", "itm2Per" },
	{ "itm3ID", "itm3Num", "itm3Per" },
	{ "itm4ID", "itm4Num", "itm4Per" },
	{ "itm5ID", "itm5Num", "itm5Per" },
	{ "itm6ID", "itm6Num", "itm6Per" },
	{ "itm7ID", "itm7Num", "itm7Per" },
	{ "itm8ID", "itm8Num", "itm8Per" },
};
static constexpr uint32 ItemSetPropertyMax = mm::CountOf(ItemSetPropertyNames);

void GfFieldObjEmitter::CreateItemInfos(GfDropItemEmitParams& InOutEmitParams)
{
	InOutEmitParams.ItemInfos.Initialize(fw::Mem_Proc, ItemSetPropertyMax);

	if (Params.ItemSetSheet == FLD_SalvageItemSet)
	{
		InOutEmitParams.SalvageResourceId = FLD_SalvageItemSet_RSC_ID(Params.ItemSetId);
	}

	const bdat::Sheet* Sheet = Params.ItemSetSheet;
	const uint32 BdatId = Params.ItemSetId;

	for (uint32 i = 0; i < ItemSetPropertyMax; ++i)
	{
		if (uint16 ItemId = Sheet->GetUInt16Check(ItemSetPropertyNames[i][0], BdatId))
		{
			uint8 ItemCount = Sheet->GetUInt8Check(ItemSetPropertyNames[i][1], BdatId);
			uint8 ItemChance = Sheet->GetUInt8Check(ItemSetPropertyNames[i][2], BdatId);

			if (ItemCount or ItemChance)
			{
				if (InOutEmitParams.SalvageResourceId)
				{
					if (ItemId == GfPreciousItemId_NoponDoubloon and GfDataFlags::Get(GfFlag1_NoponDoubloonSalvage))
					{
						continue;
					}

					if (GfDataItem::IsNoMultiple(ItemId))
					{
						continue;
					}
				}

				GfDropItemInfo& ItemInfo = InOutEmitParams.ItemInfos.Add();

				ItemInfo.PopCount = ItemCount;
				ItemInfo.ItemId = ItemId;
				ItemInfo.ItemChance = ItemChance;
			}
		}
	}

	uint8 RandomItemMin = Sheet->GetUInt8Check("randitmPopMin", BdatId);
	uint8 RandomItemMax = mm::Math::Max(Sheet->GetUInt8Check("randitmPopMax", BdatId), RandomItemMin);

	InOutEmitParams.RandomItemPopCount = mm::ThreadRand::Int(RandomItemMin, RandomItemMax);

	uint32 GoldMin = Sheet->GetUInt32Check("goldMin", BdatId);
	uint32 GoldMax = mm::Math::Max(Sheet->GetUInt32Check("goldMax", BdatId), GoldMin);
	uint32 Gold = mm::ThreadRand::Int(GoldMin, GoldMax);
	uint8 GoldPopMin = Sheet->GetUInt8Check("goldPopMin", BdatId);
	uint8 GoldPopMax = mm::Math::Max(Sheet->GetUInt8Check("goldPopMax", BdatId), GoldPopMin);
	uint8 GoldPopCount = mm::ThreadRand::Int(GoldPopMin, GoldPopMax);

	if (Gold != 0 and GoldPopCount != 0)
	{
		GfDropItemInfo& ItemInfo = InOutEmitParams.ItemInfos.Add();

		ItemInfo.PopCount = GoldPopCount;
		ItemInfo.Gold = Gold;
	}

	InOutEmitParams.ParamIndex = Sheet->GetUInt8Check("rsc_paramID", BdatId);
}

void GfFieldObjEmitter::CreateItemInfosBattleChallenge(GfDropItemEmitParams& InOutEmitParams)
{
	struct RewardCandidate
	{
		uint16 ItemId;
		uint16 Chance;
		GfItemType ItemType;
	};

	const uint32 RewardSetId = Params.ItemSetId;

	uint8 ItemCountMin = BTL_ChBtlRewardSet_ItemNumMin(RewardSetId);
	uint8 ItemCountMax = mm::Math::Max(BTL_ChBtlRewardSet_ItemNumMax(RewardSetId), ItemCountMin);
	uint32 ItemCount = mm::ThreadRand::Int(ItemCountMin, ItemCountMax);

	mm::InlineVector<RewardCandidate, 128> Candidates;

	for (uint32 i = 0; i < BTL_ChBtlRewardSet_ItemValueMin_COUNT; ++i)
	{
		uint16 ItemValueMin = BTL_ChBtlRewardSet_ItemValueMin(RewardSetId, i);
		uint16 ItemValueMax = BTL_ChBtlRewardSet_ItemValueMax(RewardSetId, i);

		for (uint32 IterRewardItemId : BTL_ChBtlRewardItem)
		{
			if (mm::Math::IsWithin(BTL_ChBtlRewardItem_ItemValue(IterRewardItemId), ItemValueMin, ItemValueMax))
			{
				if (Candidates.IsFull())
				{
					break;
				}

				RewardCandidate& Candidate = Candidates.Add();

				Candidate.ItemId = BTL_ChBtlRewardItem_ItemID(IterRewardItemId);
				Candidate.Chance = BTL_ChBtlRewardItem_Param1(IterRewardItemId);
				Candidate.ItemType = GfDataItem::GetItemType(Candidate.ItemId);
			}
		}
	}

	for (uint32 i = 0; i < BTL_ChBtlRewardSet_UpCategory_COUNT; ++i)
	{
		GfItemType ItemType = (GfItemType)BTL_ChBtlRewardSet_UpCategory(RewardSetId, i);

		for (RewardCandidate& Candidate : Candidates)
		{
			if (Candidate.ItemType == ItemType)
			{
				Candidate.Chance *= 2;
			}
		}
	}

	for (uint32 i = 0; i < BTL_ChBtlRewardSet_DownCategory_COUNT; ++i)
	{
		GfItemType ItemType = (GfItemType)BTL_ChBtlRewardSet_DownCategory(RewardSetId, i);

		for (RewardCandidate& Candidate : Candidates)
		{
			if (Candidate.ItemType == ItemType)
			{
				Candidate.Chance /= 2;
			}
		}
	}

	for (uint32 i = 0; i < BTL_ChBtlRewardSet_UpItemID_COUNT; ++i)
	{
		uint32 ItemId = BTL_ChBtlRewardSet_UpItemID(RewardSetId, i);

		for (RewardCandidate& Candidate : Candidates)
		{
			if (Candidate.ItemId == ItemId)
			{
				Candidate.Chance *= 2;
			}
		}
	}

	for (uint32 i = 0; i < BTL_ChBtlRewardSet_DownItemID_COUNT; ++i)
	{
		uint32 ItemId = BTL_ChBtlRewardSet_DownItemID(RewardSetId, i);

		for (RewardCandidate& Candidate : Candidates)
		{
			if (Candidate.ItemId == ItemId)
			{
				Candidate.Chance /= 2;
			}
		}
	}

	InOutEmitParams.ItemInfos.Initialize(fw::Mem_Proc, ItemCount + 2);

	if (not Candidates.IsEmpty())
	{
		for (uint32 i = 0; i < ItemCount; ++i)
		{
			uint32 BallotIndex = mm::Algo::BallotInt(0, Candidates.GetSize() - 1, [&](uint32 InIndex)
			{
				return Candidates[InIndex].Chance;
			});

			if (BallotIndex != NO_INDEX)
			{
				GfDropItemInfo& ItemInfo = InOutEmitParams.ItemInfos.Add();

				ItemInfo.PopCount = 1;
				ItemInfo.ItemId = Candidates[BallotIndex].ItemId;
				ItemInfo.ItemChance = 100;
			}
		}
	}

	uint32 AppointCount = GfItemUtil::GetBoxItemCount(GfPreciousExItemId_BattleChallengeTreasureUp2) ? 2 : 1;

	for (uint32 i = 0; i < AppointCount; ++i)
	{
		if (uint32 ItemId = BTL_ChBtlRewardSet_AppointItem(RewardSetId, i))
		{
			GfDropItemInfo& ItemInfo = InOutEmitParams.ItemInfos.Add();

			ItemInfo.PopCount = BTL_ChBtlRewardSet_AppointItemNum(RewardSetId, i);
			ItemInfo.ItemId = ItemId;
			ItemInfo.ItemChance = 100;
		}
	}

	uint32 GoldMin = BTL_ChBtlRewardSet_GoldMin(RewardSetId);
	uint32 GoldMax = BTL_ChBtlRewardSet_GoldMax(RewardSetId);
	uint32 Gold = mm::ThreadRand::Int(GoldMin, GoldMax);
	uint8 GoldPopMin = BTL_ChBtlRewardSet_GoldPopMin(RewardSetId);
	uint8 GoldPopMax = BTL_ChBtlRewardSet_GoldPopMax(RewardSetId);
	uint8 GoldPopCount = mm::ThreadRand::Int(GoldPopMin, GoldPopMax);

	if (Gold != 0 and GoldPopCount != 0)
	{
		GfDropItemInfo& ItemInfo = InOutEmitParams.ItemInfos.Add();

		ItemInfo.PopCount = GoldPopCount;
		ItemInfo.Gold = Gold;
	}

	InOutEmitParams.ParamIndex = BTL_ChBtlRewardSet->GetUInt8Check("rsc_paramID", RewardSetId);
}

bool GfFieldObjEmitter::IsValid() const
{
	return Params.ItemSetSheet and Params.ItemSetId;
}

bool GfFieldObjEmitter::IsEnd() const
{
	return bEnd;
}
