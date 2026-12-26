#include "GfMobSlotManager.h"

#include "GfFieldGimmick.h"
#include "GfGameManager.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjSetupMob.h"
#include "GfObjUtil.h"

#include "gmk/Manager.h"
#include "gmk/ObjMob.h"
#include "gmk/ObjRoutedMob.h"
#include "gmk/Util.h"

GfMobSlotManager::GfMobSlotManager()
{
	SlotDistanceSqr.Initialize(GfMem_Program);
}

GfMobSlotManager::~GfMobSlotManager()
{
}

void GfMobSlotManager::Update()
{
	if (GfGameManager::IsMapJump() or GfFieldGimmick::IsGmkPopWaitEnable())
	{
		return;
	}

	SlotDistanceSqr.Clear();

	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	CreateMobInfos();

	if (MobInfos.IsEmpty())
	{
		return;
	}

	float EmptyResourceDistanceSqr = mm::Math::Sqr(DEFAULT_POP_DIST);
	bool bEmptyResource = false;

	for (const GfMobSlotInfo& MobInfo : MobInfos)
	{
		if (GfObjUtil::IsSearchEmptyResource(MobInfo.ObjHandle))
		{
			EmptyResourceDistanceSqr = mm::Math::Min(EmptyResourceDistanceSqr, MobInfo.DistanceSqr);
			bEmptyResource = true;
		}
		else if (GfSlotHandle SlotHandle = GfObjUtil::GetAssetSlotHandle(MobInfo.ObjHandle))
		{
			bool bFound = false;
			float& SlotDistanceSqrRef = SlotDistanceSqr.FindOrAdd(SlotHandle, &bFound);

			if (not bFound or MobInfo.DistanceSqr < SlotDistanceSqrRef)
			{
				SlotDistanceSqrRef = MobInfo.DistanceSqr;
			}
		}
	}

	if (not bEmptyResource or SlotDistanceSqr.IsEmpty())
	{
		return;
	}

	GfSlotHandle FarSlotHandle;
	float FarDistanceSqr = 0.0f;

	for (const mm::Pair<GfSlotHandle, float>& Item : SlotDistanceSqr)
	{
		if (FarDistanceSqr < Item.Value)
		{
			FarSlotHandle = Item.Key;
			FarDistanceSqr = Item.Value;
		}
	}

	if (EmptyResourceDistanceSqr < FarDistanceSqr)
	{
		for (const GfMobSlotInfo& MobInfo : MobInfos)
		{
			if (GfSlotHandle SlotHandle = GfObjUtil::GetAssetSlotHandle(MobInfo.ObjHandle))
			{
				if (SlotHandle == FarSlotHandle)
				{
					DisposeMob(MobInfo.ObjHandle);
				}
			}
		}
	}
}

void GfMobSlotManager::CreateMobInfos()
{
	MobInfos.Clear();

	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	mm::Vec3 InterestPos = gmk::Util::GetInterestPos();

	gmk::Manager::Get().TraverseObj<gmk::ObjMob>([&](gmk::ObjMob* InMobObj)
	{
		AddMobInfo(InMobObj, InterestPos);

		return false;
	});

	if (not FailedPopDistanceSqr.IsEmpty())
	{
		PopDistanceSqr = FailedPopDistanceSqr[FailedPopDistanceSqr.GetSize() - 1];
	}
	else if (MobInfos.GetSize() > GfObjManager::GetObjCapacity(GfObjType_Mob))
	{
		PopDistanceSqr = 0.0f;
	}

	uint32 FarIndex = NO_INDEX;
	float FarDistanceSqr = PopDistanceSqr;

	for (uint32 i = 0; i < MobInfos.GetSize(); ++i)
	{
		if (FarDistanceSqr < MobInfos[i].DistanceSqr)
		{
			FarIndex = i;
			FarDistanceSqr = MobInfos[i].DistanceSqr;
		}
	}

	if (FarIndex != NO_INDEX)
	{
		DisposeMob(MobInfos[FarIndex].ObjHandle);

		MobInfos.RemoveAt(FarIndex);

		if (not FailedPopDistanceSqr.IsEmpty())
		{
			FailedPopDistanceSqr.Pop();
		}
	}

	gmk::Manager::Get().TraverseObj<gmk::ObjRoutedMob>([&](gmk::ObjRoutedMob* InRoutedMobObj)
	{
		AddMobInfo(InRoutedMobObj, InterestPos);

		return false;
	});
}

void GfMobSlotManager::AddMobInfo(gmk::Obj* InGmkObj, const mm::Vec3& InInterestPos)
{
	uint32 GameObjCount = InGmkObj->GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		GfObjHandle GameObjHandle = InGmkObj->GetGameObjHandle(i);
		GfObjAcc GameObjAcc(GameObjHandle);
		mm::Vec3 Position;

		if (GameObjAcc.IsValidTransform())
		{
			Position = GameObjAcc.GetWorldTransform().Position;
		}
		else
		{
			Position = GfObjUtil::GetSetupMob(GameObjHandle)->Position;
		}

		GfMobSlotInfo& MobInfo = MobInfos.Add();

		MobInfo.ObjHandle = GameObjHandle;
		MobInfo.DistanceSqr = mm::Vec3::DistanceSqr(InInterestPos, Position);
	}
}

void GfMobSlotManager::DisposeMob(GfObjHandle InObjHandle)
{
	if (const mm::InlineList<GfObjHandle, 32>* MultiBindObjHandles = GfObjManager::GetMultiBindList(InObjHandle))
	{
		for (GfObjHandle MultiBindObjHandle : *MultiBindObjHandles)
		{
			gmk::Util::DisposeGameObj(MultiBindObjHandle, 1.0f);
		}
	}

	gmk::Util::DisposeGameObj(InObjHandle, 1.0f);
}

bool GfMobSlotManager::AddFailedPopDistanceSqr(float InDistanceSqr)
{
	if (FailedPopDistanceSqr.IsFull())
	{
		return false;
	}

	uint32 InsertIndex = FailedPopDistanceSqr.GetSize();

	for (uint32 i = 0; i < FailedPopDistanceSqr.GetSize(); ++i)
	{
		if (FailedPopDistanceSqr[i] >= InDistanceSqr)
		{
			InsertIndex = i;

			break;
		}
	}

	FailedPopDistanceSqr.InsertAt(InsertIndex, InDistanceSqr);

	return true;
}

void GfMobSlotManager::ResetPopDistanceSqr()
{
	FailedPopDistanceSqr.Clear();
	PopDistanceSqr = mm::Math::Sqr(1000000.0f);
}

float GfMobSlotManager::GetPopDistanceSqr() const
{
	return PopDistanceSqr;
}
