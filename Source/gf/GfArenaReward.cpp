#include "GfArenaReward.h"

#include "GfArenaBattle.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfBdat_BTL_ChBtlRewardSet.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfFieldObjDropItem.h"
#include "GfGimmickCamera.h"
#include "GfSmallComBattleArena.h"

#include "gmk/IObjList.h"
#include "gmk/Manager.h"
#include "gmk/ObjBattleChallengeReward.h"
#include "gmk/Set.h"

#include "mm/Rand.h"

GfArenaReward::GfArenaReward()
{
}

GfArenaReward::~GfArenaReward()
{
}

void GfArenaReward::SetupTreasureBox()
{
	RewardObjs.Clear();

	gmk::Manager::Get().TraverseObj<gmk::ObjBattleChallengeReward>([&](gmk::ObjBattleChallengeReward* IterRewardObj)
	{
		RewardObjs.Add(IterRewardObj);

		if (RewardObjs.IsFull())
		{
			return true;
		}

		return false;
	});
}

void GfArenaReward::CreateTreasureBox(const GfArenaBattle& InBattle)
{
	uint32 Count = mm::Math::Min(GetTreasureBoxCount(InBattle), RewardObjs.GetSize());
	float PopInterval = FLD_wildcardData_valueF4(GfFieldWildcardId_BattleChallengeRewardPopInterval);

	for (uint32 i = 0; i < Count; ++i)
	{
		RewardObjs[i]->SetChallenge(InBattle.GetChallengeId(), i);
		RewardObjs[i]->InitWaitPopTime(PopInterval * i);
	}
}

void GfArenaReward::CreateMoney(const GfArenaBattle& InBattle)
{
	gmk::ObjBattleChallengeReward* RewardObj = RewardObjs[0];

	GfDropItemEmitParams EmitParams;

	EmitParams.Position = RewardObj->GetPosition();
	EmitParams.Rotation = RewardObj->GetRotation().Y;

	uint16 RewardSetId = BTL_ChBtl_TresureSet1(InBattle.GetChallengeId());
	uint32 GoldMin = BTL_ChBtlRewardSet_GoldMin(RewardSetId);
	uint32 GoldMax = mm::Math::Max(BTL_ChBtlRewardSet_GoldMax(RewardSetId), GoldMin);
	uint8 GoldPopMin = BTL_ChBtlRewardSet_GoldPopMin(RewardSetId);
	uint8 GoldPopMax = mm::Math::Max(BTL_ChBtlRewardSet_GoldPopMax(RewardSetId), GoldPopMin);

	GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

	ItemInfo.PopCount = mm::ThreadRand::IntExc(GoldPopMin, GoldPopMax + 1);
	ItemInfo.Gold = mm::Math::Trunc(mm::Math::Lerp(GoldMin, GoldMax, mm::ThreadRand::Float()));

	GfFieldObjDropItem::EmitDropItems(EmitParams);
}

void GfArenaReward::CreateCamera(const mm::Vec3& InPosition, float InRotation)
{
	Camera <<= GfGimmickCamera::Create("salvage_cut01", InPosition, InRotation);

	Camera->SetAutoPlay(false);
}

void GfArenaReward::DestroyCamera()
{
	if (Camera and Camera->IsEnabled())
	{
		Camera->Pop(0, 1.0f);
	}

	mm::SafeRelease(Camera);
}

void GfArenaReward::PlayCamera()
{
	if (Camera and not Camera->IsEnabled())
	{
		Camera->Push(0);
		Camera->Play();
	}
}

void GfArenaReward::PlayVoice(const GfArenaBattle& InBattle)
{
	GfSmallComBattleArena::PlayAfterVoice(GetTreasureBoxCount(InBattle));
}

void GfArenaReward::PlayReturnVoice(bool bInWin)
{
	GfSmallComBattleArena::PlayReturnVoice(bInWin);
}

void GfArenaReward::DropClearReward(const GfArenaBattle& InBattle)
{
	uint16 ClearRewardItemId = BTL_ChBtl_ClearReward(InBattle.GetChallengeId());

	if (ClearRewardItemId == 0)
	{
		return;
	}

	GfDropItemEmitParams EmitParams;

	GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

	ItemInfo.PopCount = 1;
	ItemInfo.ItemId = ClearRewardItemId;
	ItemInfo.ItemChance = 100;

	GfFieldObjDropItem::EmitDropItems(EmitParams);
}

uint32 GfArenaReward::GetTreasureBoxCount(const GfArenaBattle& InBattle) const
{
	uint32 Count = 0;

	for (uint32 i = 0; i < BTL_ChBtl_TresureNeed_COUNT; ++i)
	{
		if (BTL_ChBtl_TresureNeed(InBattle.GetChallengeId(), i) <= InBattle.GetEtherCube())
		{
			Count++;
		}
	}

	return Count;
}

bool GfArenaReward::GetCameraMatrix(mm::Mat44& OutMatrix) const
{
	if (RewardObjs.IsEmpty())
	{
		return false;
	}

	OutMatrix = RewardObjs[0]->GetMatrix(true);

	return true;
}
