#include "GfFieldObjDropItem.h"

#include "GfBdat_BTL_HealPot.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_ITM_CollectionList.h"
#include "GfBdat_RSC_dropitemList.h"
#include "GfBdat_RSC_dropitemParam.h"
#include "GfComTransform.h"
#include "GfDataFlags.h"
#include "GfDataItem.h"
#include "GfFieldObjManager.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfItemCommon.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfMenuObjDropItem.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupFieldObj.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"
#include "GfPlayFactory.h"
#include "GfSmallComAddItem.h"
#include "GfSmallComAddMoney.h"
#include "GfSmallComDestroyGameObj.h"

#include "bdat/Sheet.h"

#include "btl/Utility.h"

#include "fw/ColiQuery.h"
#include "fw/EffectManager.h"
#include "fw/ParamList.h"
#include "fw/ReferenceFrame.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

float GfFieldObjDropItem::EmitDropItems(const GfDropItemEmitParams& InParams)
{
	fw::SoundManager::Get().PlaySe("se007", nullptr, 1.0f, fw::SoundCategory_None);

	uint32 TotalItemPopCount = 0;
	uint32 TotalGoldPopCount = 0;
	uint32 TotalGold = 0;
	uint32 TotalEtherCubePopCount = 0;
	uint32 TotalEtherCube = 0;

	for (const GfDropItemInfo& ItemInfo : InParams.ItemInfos)
	{
		if (ItemInfo.ItemId)
		{
			TotalItemPopCount += ItemInfo.PopCount;
		}
		else if (ItemInfo.Gold)
		{
			TotalGoldPopCount += ItemInfo.PopCount;
			TotalGold += ItemInfo.Gold;
		}
		else if (ItemInfo.EtherCube)
		{
			TotalEtherCubePopCount += ItemInfo.PopCount;
			TotalEtherCube += ItemInfo.EtherCube;
		}
	}

	if (TotalItemPopCount == 0 and InParams.RandomItemPopCount == 0 and TotalGoldPopCount == 0 and TotalEtherCubePopCount == 0)
	{
		return -1.0f;
	}

	mm::Vector<mm::Pair<uint32, float>> ItemList;

	if (TotalItemPopCount or InParams.RandomItemPopCount)
	{
		ItemList.Initialize(fw::Mem_Proc, TotalItemPopCount + InParams.RandomItemPopCount);
	}

	for (const GfDropItemInfo& ItemInfo : InParams.ItemInfos)
	{
		if (ItemInfo.ItemId > 0)
		{
			for (uint32 i = 0; i < ItemInfo.PopCount; ++i)
			{
				mm::Pair<uint32, float>& Pair = ItemList.Add();

				Pair.Key = ItemInfo.ItemId;
				Pair.Value = ItemInfo.ExtraLife;
			}
		}
	}

	if (not InParams.ItemInfos.IsEmpty())
	{
		for (uint32 i = 0; i < InParams.RandomItemPopCount; ++i)
		{
			uint32 BallotIndex = mm::Algo::BallotInt(0, InParams.ItemInfos.GetSize() - 1, [&](uint32 InIndex) -> uint32
			{
				if (InParams.ItemInfos[InIndex].ItemId)
				{
					return InParams.ItemInfos[InIndex].ItemChance;
				}
				else
				{
					return 0;
				}
			});

			if (BallotIndex != NO_INDEX)
			{
				mm::Pair<uint32, float>& Pair = ItemList.Add();

				Pair.Key = InParams.ItemInfos[BallotIndex].ItemId;
				Pair.Value = InParams.ItemInfos[BallotIndex].ExtraLife;
			}
		}
	}

	uint32 ItemPopCount = ItemList.GetSize();
	uint32 GoldPopCount = mm::Math::Min(TotalGold, TotalGoldPopCount);
	uint32 EtherCubePopCount = mm::Math::Min(TotalEtherCube, TotalEtherCubePopCount);
	uint32 PopCount = ItemPopCount + GoldPopCount + EtherCubePopCount;

	if (not PopCount)
	{
		return -1.0f;
	}

	uint32 GoldLeft = TotalGold - GoldPopCount;
	uint32 EtherCubeLeft = TotalEtherCube - EtherCubePopCount;
	uint32 ItemPopCur = 0;
	uint32 GoldPopCur = 0;
	uint32 EtherCubePopCur = 0;
	float InitWaitTime = 0.0f;
	float Rotation = InParams.Rotation - InParams.Angle;
	float RotationAdd = (InParams.Angle * 2.0f) / PopCount;

	for (uint32 i = 0; i < PopCount; ++i)
	{
		uint32 GoldPopLeft = GoldPopCount - GoldPopCur;
		uint32 EtherCubePopLeft = EtherCubePopCount - EtherCubePopCur;
		uint32 ItemPopLeft = ItemPopCount - ItemPopCur;
		GfObjHandle ObjHandle;

		if (mm::ThreadRand::UIntExc(GoldPopLeft + EtherCubePopLeft + ItemPopLeft) < ItemPopLeft)
		{
			uint32 ItemId = ItemList[ItemPopCur].Key;
			bool bEmit = true;

			if (InParams.SalvageResourceId)
			{
				if (ItemId == GfPreciousItemId_NoponDoubloon)
				{
					if (GfDataFlags::Get(GfFlag1_NoponDoubloonSalvage))
					{
						bEmit = false;
					}
					else
					{
						GfDataFlags::Set(GfFlag1_NoponDoubloonSalvage, true);
					}
				}
			}

			if (bEmit)
			{
				ObjHandle = EmitDropItem(InParams.ParamIndex, ItemId, ItemList[ItemPopCur].Value);
			}

			ItemPopCur++;
		}
		else if (EtherCubePopLeft != 0)
		{
			uint32 EtherCube = EtherCubeLeft;

			if (EtherCubePopLeft != 1)
			{
				EtherCube = mm::ThreadRand::IntExc(EtherCubeLeft / mm::ThreadRand::Int(1, EtherCubePopLeft));
			}

			EtherCubeLeft -= EtherCube;

			ObjHandle = EmitDropEtherCube(InParams.ParamIndex, EtherCube + 1);

			EtherCubePopCur++;
		}
		else if (GoldPopLeft != 0)
		{
			uint32 Gold = GoldLeft;

			if (GoldPopLeft != 1)
			{
				Gold = mm::ThreadRand::IntExc(GoldLeft / mm::ThreadRand::Int(1, GoldPopLeft));
			}

			GoldLeft -= Gold;

			ObjHandle = EmitDropGold(InParams.ParamIndex, Gold + 1);

			GoldPopCur++;
		}

		if (ObjHandle)
		{
			GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

			if (not RSC_dropitemParam->IsValidRowId(ObjSetup->DropItemParamId))
			{
				ObjSetup->DropItemParamId = RSC_dropitemParam->GetFirstRowId();
			}

			const GfDropItemParam* Param = GfFieldObjManager::GetDropItemParam(ObjSetup->DropItemParamId);

			ObjSetup->Position = InParams.Position;
			ObjSetup->Rotation = mm::Vec3::Zero;
			ObjSetup->Position.Y += Param->InitHeight + Param->Radius;
			ObjSetup->Rotation.Y = Rotation + mm::ThreadRand::Float(-Param->YawRand, Param->YawRand);
			ObjSetup->Distance = InParams.Distance;
			ObjSetup->InitWaitTime = InParams.InitWaitTime + mm::ThreadRand::Float(InParams.InitWaitTimeRand);

			InitWaitTime = mm::Math::Max(InitWaitTime, ObjSetup->InitWaitTime);
		}

		Rotation += RotationAdd;
	}

	return InitWaitTime;
}

GfObjHandle GfFieldObjDropItem::EmitDropItem(uint8 InParamIndex, uint32 InItemId, float InExtraLife)
{
	GfItemType ItemType = GfDataItem::GetItemType(InItemId);

	if (ItemType == GfItemType_Precious)
	{
		if (GfItemUtil::IsEnableAddItemBox(InItemId, 1) and GfItemUtil::AddItemBox(InItemId, 1))
		{
			GfPlayFactory::CreateMenuPrecious(InItemId);
		}

		return GfObjHandle();
	}

	GfObjParamsFieldObj ObjParams;

	ObjParams.bDropItem = true;

	switch (ItemType)
	{
		case GfItemType_WeaponChip:
			ObjParams.Id = GfDropItemId_WeaponChip;
			break;
		case GfItemType_Accessory:
			ObjParams.Id = GfDropItemId_Accessory;
			break;
		case GfItemType_Orb:
		case GfItemType_EmptyOrb:
			ObjParams.Id = GfDropItemId_Orb;
			break;
		case GfItemType_Salvage:
			ObjParams.Id = GfDropItemId_Salvage;
			break;
		case GfItemType_Precious:
			ObjParams.Id = GfDropItemId_Precious;
			break;
		case GfItemType_Collection:
			ObjParams.Id = ITM_CollectionList_Category(InItemId) - GfDropItemId_CollectStart;
			break;
		case GfItemType_Treasure:
		case GfItemType_Booster:
			ObjParams.Id = GfDropItemId_Treasure;
			break;
		case GfItemType_CoreCrystal:
			ObjParams.Id = GfDropItemId_Crystal;
			break;
		case GfItemType_HealPotion:
			ObjParams.Id = BTL_HealPot_DropRsc(InItemId);
			break;
	}

	ObjParams.ParamIndex = InParamIndex;

	GfObjHandle ObjHandle = GfObjFactory::CreateFieldObj(ObjParams);
	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

	ObjSetup->ItemType = ItemType;
	ObjSetup->ItemId = InItemId;
	ObjSetup->DropItemId = ObjParams.Id;
	ObjSetup->ExtraLifeTime = InExtraLife;

	return ObjHandle;
}

GfObjHandle GfFieldObjDropItem::EmitDropGold(uint8 InParamIndex, uint32 InGold)
{
	GfObjParamsFieldObj ObjParams;

	ObjParams.bDropItem = true;

	if (InGold < FLD_wildcardData_valueF4(GfFieldWildcardId_GoldS))
	{
		ObjParams.Id = GfDropItemId_GoldS;
	}
	else if (InGold < FLD_wildcardData_valueF4(GfFieldWildcardId_GoldM))
	{
		ObjParams.Id = GfDropItemId_GoldM;
	}
	else if (InGold < FLD_wildcardData_valueF4(GfFieldWildcardId_GoldL))
	{
		ObjParams.Id = GfDropItemId_GoldL;
	}
	else if (InGold < FLD_wildcardData_valueF4(GfFieldWildcardId_GoldLL))
	{
		ObjParams.Id = GfDropItemId_GoldLL;
	}
	else
	{
		ObjParams.Id = GfDropItemId_GoldLLL;
	}

	ObjParams.ParamIndex = InParamIndex;

	GfObjHandle ObjHandle = GfObjFactory::CreateFieldObj(ObjParams);
	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

	ObjSetup->Gold = InGold;
	ObjSetup->DropItemId = ObjParams.Id;

	return ObjHandle;
}

GfObjHandle GfFieldObjDropItem::EmitDropEtherCube(uint8 InParamIndex, uint32 InEtherCube)
{
	GfObjParamsFieldObj ObjParams;

	ObjParams.bDropItem = true;
	ObjParams.Id = GfDropItemId_EtherCube;
	ObjParams.ParamIndex = InParamIndex;

	GfObjHandle ObjHandle = GfObjFactory::CreateFieldObj(ObjParams);
	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

	ObjSetup->EtherCube = InEtherCube;
	ObjSetup->DropItemId = ObjParams.Id;

	return ObjHandle;
}

bool GfFieldObjDropItem::ApplyGetItem(GfObjHandle InObjHandle, GfObjHandle InCharaObjHandle)
{
	GfObjAcc ItemObjAcc(InObjHandle);
	GfFieldObjDropItem* DropItem = (GfFieldObjDropItem*)ItemObjAcc.GetUserData(GfObjUserDataType_FieldObj);

	if (not DropItem)
	{
		return false;
	}

	if (not GfObjUtil::GetObj(InCharaObjHandle))
	{
		return false;
	}

	DropItem->ApplyGetItem(InCharaObjHandle);

	return true;
}

GfFieldObjDropItem::GfFieldObjDropItem(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
}

GfFieldObjDropItem::~GfFieldObjDropItem()
{
}

void GfFieldObjDropItem::Initialize()
{
	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

	BindGameObj(ObjHandle);

	Param = GfFieldObjManager::GetDropItemParam(ObjSetup->DropItemParamId);
	Height = Param->Height + mm::ThreadRand::Float(Param->HeightRand);
	Distance = Param->Distance + mm::ThreadRand::Float(Param->DistanceRand);

	Gravity = Height / mm::Math::Sqr(Param->Time * 0.5f) / 1.5f;

	Velocity.X = 0.0f;
	Velocity.Y = ((Height - Param->InitHeight - Param->Radius) / Param->Time) + (Param->Time * Gravity * 0.5f);
	Velocity.Z = (Distance / Param->Time) * 0.5f;

	Velocity = mm::Quat::Rotate(mm::Quat::YawPitchRoll(ObjSetup->Rotation), Velocity);

	float Scale = 0.0f;

	if (ObjSetup->InitWaitTime > 0.0f)
	{
		LifeElapsed = -ObjSetup->InitWaitTime;
	}
	else
	{
		Scale = Param->StartScale;
	}

	GfObjAcc ObjAcc(ObjHandle);

	ObjAcc.SetModelScale(Scale);
	ObjAcc.SetGpuClip(false);

	DropSoundId = RSC_dropitemList_dropSE(ObjSetup->DropItemId);
	CollectSoundId = RSC_dropitemList_getdropSE(ObjSetup->DropItemId);

	if (ObjSetup->ItemId)
	{
		Rarity = GfDataItem::GetRarity(ObjSetup->ItemId);
	}
}

void GfFieldObjDropItem::Finalize()
{
	DisposeEffect();
	UnbindGameObj(ObjHandle);
}

void GfFieldObjDropItem::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);
	GfObjAcc ObjAcc(ObjHandle);

	if (LifeElapsed < 0.0f and (LifeElapsed + InUpdateInfo.ElapsedGameTime) >= 0.0f)
	{
		ObjAcc.SetModelScale(Param->StartScale);
	}

	bool bRest = mm::Vec3::IsNearlyZero(mm::Vec3::VecXZ(Velocity));

	if (LifeElapsed > 0.0f)
	{
		fw::Transform& WorldTransform = ObjAcc.GetObj()->GetTransformComponent()->GetFrame()->MakeWorldTransform();

		if (Param->bSpin and (BounceCount >= Param->SpinBounceStart) and (SpinElapsed >= Param->SpinStartTime))
		{
			WorldTransform.Rotation = mm::Quat::Mul(WorldTransform.Rotation, mm::Quat::Yaw(Param->SpinSpeed * InUpdateInfo.ElapsedGameTime));
		}

		if (bRest)
		{
			ObjAcc.SetGpuClip(true);
		}
		else
		{
			Velocity.Y -= Gravity * InUpdateInfo.ElapsedGameTime;

			mm::Vec3 TargetPos = WorldTransform.Position + (Velocity * InUpdateInfo.ElapsedGameTime * InUpdateInfo.GameUpdateSpeed);
			fw::ColiQueryResult QueryResult;
			fw::ColiQueryParams QueryParams;

			QueryParams.Type = fw::ColiQueryType_ResultOne;
			QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar;
			QueryParams.MaterialFlags = fw::ColiMaterialFlag_Solid;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Damage;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Obstacle;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Climb;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Slide;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Move;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Ladder;
			QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Barrier;

			if (ObjSetup->EtherCube)
			{
				QueryParams.MaterialFlags |= fw::ColiMaterialFlag_Water;
			}

			if (mm::Vec3::DistanceSqr(WorldTransform.Position, TargetPos) < mm::Math::Sqr(Param->Radius))
			{
				fw::ColiQuery::TestSphereChar(QueryResult, WorldTransform.Position, Param->Radius, QueryParams);
			}
			else
			{
				fw::ColiQuery::TestLineChar(QueryResult, WorldTransform.Position, TargetPos, QueryParams);
			}

			if (QueryResult.bHit)
			{
				mm::Vec3 HitNormal = QueryResult.Hits[0].Normal;
				float CosAngle = mm::Vec3::Dot(Velocity, HitNormal);

				if (CosAngle < 0.0f)
				{
					TargetPos = QueryResult.Hits[0].Position + HitNormal * (Param->Radius + MM_SMALL_FLOAT);

					Velocity = (Velocity - (HitNormal * CosAngle * 2.0f)) * Param->SpeedAtten;
					BounceCount++;

					if (ObjSetup->EtherCube)
					{
						if (BounceCount >= (Param->BounceMax + 10) or HitNormal.Y >= 0.5f)
						{
							Velocity = mm::Vec3::Zero;
						}
					}
					else
					{
						if (BounceCount >= Param->BounceMax)
						{
							Velocity = mm::Vec3::Zero;
						}
					}
				}

				if (DropSoundId and BounceCount == 1)
				{
					PlaySe(DropSoundId);
				}
			}

			WorldTransform.Position = TargetPos;
		}

		if (Param->ScaleTime > 0.0f)
		{
			float Scale = mm::Math::Lerp(Param->StartScale, Param->EndScale, mm::Math::Sat(LifeElapsed / Param->ScaleTime));

			ObjAcc.SetModelScale(Scale);
		}
	}

	float LifeTime = Param->LifeTime + ObjSetup->ExtraLifeTime;

	if (LifeElapsed < LifeTime)
	{
		LifeElapsed += InUpdateInfo.ElapsedGameTime;

		if (BounceCount >= Param->SpinBounceStart)
		{
			SpinElapsed += InUpdateInfo.ElapsedGameTime;
		}
	}
	else
	{
		if (not bDead)
		{
			GfSmallComDestroyGameObj::Create(ObjHandle);

			bDead = true;
		}
	}

	if (Param->FlashTime > 0.0f)
	{
		float LifeRemaining = LifeTime - LifeElapsed;

		if (LifeRemaining < Param->FlashTime)
		{
			bool bDisp = ObjAcc.IsDisp(GfObjDispFlag_Gimmick);
			float FlashStart;
			float FlashEnd;

			if (bDisp)
			{
				FlashStart = Param->FlashInterval1;
				FlashEnd = Param->FlashInterval2;
			}
			else
			{
				FlashStart = Param->VanishTime1;
				FlashEnd = Param->VanishTime2;
			}

			float FlashDuration = mm::Math::Lerp(FlashStart, FlashEnd, 1.0f - (LifeRemaining / Param->FlashTime));

			FlashElapsed += InUpdateInfo.ElapsedGameTime;

			if (FlashElapsed >= FlashDuration)
			{
				FlashElapsed = 0.0f;

				ObjAcc.SetDisp(GfObjDispFlag_Gimmick, not bDisp);
			}
		}
	}

	if (bRest)
	{
		if (ObjSetup->ItemType == GfItemType_HealPotion)
		{
			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				GfObjHandle MoverObjHandle = GfGameParty::GetHandleMover(i);

				if (CanGetItem(MoverObjHandle, GfFieldObjManager::GetDropItemForceCollectRadius(true)))
				{
					ApplyGetItem(MoverObjHandle);

					break;
				}
			}
		}
		else
		{
			GfObjHandle MoverObjHandle = GfGameManager::GetControlMover();

			if (CanGetItem(MoverObjHandle, GfFieldObjManager::GetDropItemForceCollectRadius(false)))
			{
				ApplyGetItem(MoverObjHandle);
			}
		}

		if (not EffectHandle)
		{
			CreateEffect();
		}
	}
}

void GfFieldObjDropItem::CreateEffect()
{
	DisposeEffect();

	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

	if (not ObjSetup)
	{
		return;
	}

	const char* EffectName = nullptr;

	if (ObjSetup->ItemType == GfItemType_HealPotion)
	{
		EffectName = "cmn_200_040";
	}
	else if (Rarity == 0)
	{
		EffectName = "cmn_200_005";
	}
	else if (Rarity == 1)
	{
		EffectName = "cmn_200_010";
	}
	else if (Rarity == 2)
	{
		EffectName = "cmn_200_020";
	}

	if (not EffectName)
	{
		return;
	}

	void* EffectBinData = fw::EffectManager::Get().SearchBinData(EffectName, nullptr);

	if (not EffectBinData)
	{
		return;
	}

	fw::EffectParams EffectParams;

	mm::Mat44::SetTranslationInline(EffectParams.Matrix, GfObjUtil::GetObj(ObjHandle)->GetTransformComponent()->GetFrame()->GetWorldPosition());

	EffectParams.Category = fw::EffectCategory_Field;

	EffectHandle = fw::EffectManager::Get().CreateEfb(EffectBinData, EffectParams);
}

void GfFieldObjDropItem::DisposeEffect()
{
	if (EffectHandle)
	{
		fw::EffectManager::Get().Dead(EffectHandle);

		EffectHandle = fw::EffectHandle();
	}
}

void GfFieldObjDropItem::BindGameObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	ObjAcc.SetUserData(GfObjUserDataType_FieldObj, this);
}

void GfFieldObjDropItem::UnbindGameObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	ObjAcc.SetUserData(GfObjUserDataType_FieldObj, nullptr);
}

void GfFieldObjDropItem::SetEventDisp(bool bInDisp)
{
	GfObjAcc ObjAcc(ObjHandle);

	ObjAcc.SetDisp(GfObjDispFlag_Menu, bInDisp);

	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, bInDisp);
	}
}

bool GfFieldObjDropItem::CanGetItem(GfObjHandle InCharaObjHandle, float InCollectRadius)
{
	GfObj* CharaObj = GfObjUtil::GetObj(InCharaObjHandle);

	if (not CharaObj)
	{
		return false;
	}

	GfComTransform* CharaTransformComponent = CharaObj->GetTransformComponent();

	if (not CharaTransformComponent)
	{
		return false;
	}

	GfObj* DropItemObj = GfObjUtil::GetObj(ObjHandle);

	if (not DropItemObj)
	{
		return false;
	}

	GfComTransform* DropItemTransformComponent = DropItemObj->GetTransformComponent();

	if (not DropItemTransformComponent)
	{
		return false;
	}

	const GfPcGetItemParams* GetItemParams = GfManager::GetParamList(GfParamList_Access)->GetParam<GfPcGetItemParams>(GfParamAccess_ItemGet);
	mm::Vec3 Vector = DropItemTransformComponent->GetPosition() - CharaTransformComponent->GetPosition();

	if (not mm::Math::IsWithin(Vector.Y, -GetItemParams->Lower - InCollectRadius, GetItemParams->Upper + InCollectRadius))
	{
		return false;
	}

	float ExtraRadius = 0.0f;
	int16 BonusDistance = GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_ItemGetRange];

	if (BonusDistance >= 0)
	{
		ExtraRadius = mm::Math::Min(BonusDistance, 10000) / 100.0f;
	}

	if (mm::Vec3::LengthSqrXZ(Vector) > mm::Math::Sqr(GetItemParams->Radius + InCollectRadius + ExtraRadius + GfFieldObjManager::GetDropItemExtraCollectDistance()))
	{
		return false;
	}

	return true;
}

void GfFieldObjDropItem::ApplyGetItem(GfObjHandle InCharaObjHandle)
{
	GfObjSetupFieldObj* ObjSetup = GfObjUtil::GetSetupFieldObj(ObjHandle);

	CreateCollectEffect(InCharaObjHandle);
	PlaySe(CollectSoundId);

	GfObjUtil::Destroy(ObjHandle);

	GfMenuObjDropItemOpenParams MenuOpenParams;

	if (ObjSetup->Gold)
	{
		GfSmallComAddMoney::Create(ObjSetup->Gold);

		MenuOpenParams.Type = GfMenuObjDropItemType_Gold;
		MenuOpenParams.Value = ObjSetup->Gold;
	}
	else if (ObjSetup->EtherCube)
	{
		btl::Utility::PickupEtherCube(InCharaObjHandle, ObjSetup->EtherCube);

		MenuOpenParams.Type = GfMenuObjDropItemType_EtherCube;
		MenuOpenParams.Value = ObjSetup->EtherCube;
	}
	else if (ObjSetup->ItemType == GfItemType_HealPotion)
	{
		btl::Utility::PickupHealPotion(InCharaObjHandle, ObjSetup->ItemId);

		return;
	}
	else if (ObjSetup->ItemId > 0)
	{
		GfSmallComAddItem::Create(ObjSetup->ItemId, 1);

		MenuOpenParams.Type = GfMenuObjDropItemType_Get;
		MenuOpenParams.Value = ObjSetup->ItemId;
		MenuOpenParams.Name = GfDataItem::GetName(ObjSetup->ItemId);
	}

	MenuOpenParams.Position = GfObjUtil::GetObj(ObjHandle)->GetTransformComponent()->GetPosition();

	GfMenuObjDropItem::Open(MenuOpenParams);
}

void GfFieldObjDropItem::CreateCollectEffect(GfObjHandle InCharaObjHandle)
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.IsValidTransform())
	{
		GfFieldObjCollectEffectCreateParams CreateParams;

		CreateParams.Position = ObjAcc.GetWorldTransform().Position;
		CreateParams.TargetObjHandle = InCharaObjHandle;
		CreateParams.Rarity = Rarity;

		GfFieldObjManager::GetCollectEffect().CreateEffect(CreateParams);
	}
}

void GfFieldObjDropItem::PlaySe(uint32 InSoundId)
{
	GfFieldObjManager::GetSe().Play(InSoundId);
}

GfObjHandle GfFieldObjDropItem::GetObjHandle() const
{
	return ObjHandle;
}
