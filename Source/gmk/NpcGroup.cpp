#include "NpcGroup.h"

#include "Npc.h"
#include "Util.h"

#include "gf/GfBdat_FLD_NpcMobMotionId.h"
#include "gf/GfBdat_FLD_NpcPop.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupNpc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfQuestUtil.h"

#include "mm/IntrusiveList.h"

gmk::NpcGroup::NpcGroup()
{
}

gmk::NpcGroup::~NpcGroup()
{
	Dispose();
}

void gmk::NpcGroup::Create(const gmk::NpcGroupParams& InParams)
{
	Params = InParams;
	Npcs = mm::New<mm::IntrusiveList<gmk::Npc>>(MM_TAG_ALLOC(GfMem_Program));
}

void gmk::NpcGroup::Dispose()
{
	DisposeGameObj(false);
	SetActiveNpc(nullptr);

	mm::SafeDelete(GfMem_Program, Npcs);

	Params = gmk::NpcGroupParams();
}

void gmk::NpcGroup::Update(bool bInSpawn)
{
	if (not IsValid())
	{
		return;
	}

	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	if (not gmk::Util::CanDepopGameObj(GameObjHandle))
	{
		return;
	}

	for (gmk::Npc* Npc : *Npcs)
	{
		if (Npc->IsPopCondMatchedExceptDist())
		{
			SetActiveNpc(Npc);

			break;
		}
	}

	if (not GameObjHandle)
	{
		if (bInSpawn and ActiveNpc and ActiveNpc->IsPopDistCondMatched())
		{
			CreateGameObj();
		}
	}
	else if (not ActiveNpc->IsPopCondMatchedExceptDist() or ActiveNpc->IsDepopDistCondMatched())
	{
		DisposeGameObj(true);
	}
}

void gmk::NpcGroup::AddNpc(gmk::Npc* InNpc)
{
	Npcs->InsertWhere([InNpc](const gmk::Npc* IterNpc)
	{
		return InNpc->GetId() <= IterNpc->GetId();
	}, InNpc);

	InNpc->SetGroup(this);
}

void gmk::NpcGroup::RemoveNpc(gmk::Npc* InNpc)
{
	if (not InNpc)
	{
		return;
	}

	InNpc->SetGroup(nullptr);

	if (ActiveNpc == InNpc)
	{
		DisposeGameObj(false);

		ActiveNpc = nullptr;
	}

	Npcs->Remove(InNpc);
}

void gmk::NpcGroup::SetActiveNpc(gmk::Npc* InNpc)
{
	if (ActiveNpc == InNpc)
	{
		return;
	}

	GfQuestHandle NewQuestHandle;
	uint16 NewShopId = 0;
	uint16 NewMountPoint = 0;
	uint16 NewMountObject = 0;
	uint16 NewMountPoint2 = 0;
	uint16 NewMountObject2 = 0;
	bool bForceRecreate = false;

	if (InNpc)
	{
		const bdat::Sheet* Sheet = InNpc->GetSheet();
		const uint32 BdatId = InNpc->GetId();

		NewQuestHandle = GfQuestUtil::MakeHandle(FLD_NpcPop_QuestID(BdatId, Sheet));
		NewShopId = FLD_NpcPop_ShopID(BdatId, Sheet);
		NewMountPoint = FLD_NpcPop_MountPoint(BdatId, Sheet);
		NewMountObject = FLD_NpcPop_MountObject(BdatId, Sheet);
		NewMountPoint2 = FLD_NpcPop_MountPoint2(BdatId, Sheet);
		NewMountObject2 = FLD_NpcPop_MountObject2(BdatId, Sheet);

		if (MountPoint != NewMountPoint or MountObject != NewMountObject or MountPoint2 != NewMountPoint2 or MountObject2 != NewMountObject2)
		{
			bForceRecreate = true;
		}
	}

	if (ActiveNpc)
	{
		QuestHandle = GfQuestHandle();
		ShopId = 0;
		MountPoint = 0;
		MountObject = 0;
		MountPoint2 = 0;
		MountObject2 = 0;

		mm::Vec3 PrevPos;
		mm::Vec3 PrevRot;
		mm::Vec3 NewPos;
		mm::Vec3 NewRot;

		if (GameObjHandle)
		{
			if (not InNpc
				or bForceRecreate
				or not ActiveNpc->FindPopPosRot(PrevPos, PrevRot)
				or not InNpc->FindPopPosRot(NewPos, NewRot)
				or mm::Vec3::DistanceSqr(PrevPos, NewPos) >= 1.0f)
			{
				gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);

				if (not InNpc)
				{
					ActiveNpc = nullptr;

					return;
				}
			}

			ActiveNpc->UnbindGameObj(GameObjHandle);
		}
	}

	ActiveNpc = InNpc;

	if (ActiveNpc)
	{
		if (GameObjHandle)
		{
			const bdat::Sheet* Sheet = InNpc->GetSheet();
			const uint32 BdatId = InNpc->GetId();

			if (uint32 MotionId = FLD_NpcPop_Mot(BdatId, Sheet))
			{
				GfObjSetupNpc* GameObjSetup = GfObjUtil::GetSetupNpc(GameObjHandle);

				GameObjSetup->AsmState = FLD_NpcMobMotionId_cmdName(MotionId);

				if (not GameObjSetup->AsmState.IsEmpty())
				{
					GameObjSetup->AsmState[0] = 'S';
				}
			}

			ActiveNpc->BindGameObj(GameObjHandle);
			ActiveNpc->ApplyGameObjDisp();
		}

		QuestHandle = NewQuestHandle;
		ShopId = NewShopId;
		MountPoint = NewMountPoint;
		MountObject = NewMountObject;
		MountPoint2 = NewMountPoint2;
		MountObject2 = NewMountObject2;
	}
}

void gmk::NpcGroup::CreateGameObj()
{
	DisposeGameObj(false);

	const bdat::Sheet* Sheet = ActiveNpc->GetSheet();
	uint32 Id = ActiveNpc->GetId();

	GameObjHandle = GfObjFactory::CreateGmkNpc(Sheet, Id);

	if (GameObjHandle)
	{
		ActiveNpc->BindGameObj(GameObjHandle);
		ActiveNpc->ApplyGameObjDisp();

		GfObjSetupNpc* GameObjSetup = GfObjUtil::GetSetupNpc(GameObjHandle);

		ActiveNpc->FindPopPosRot(GameObjSetup->Position, GameObjSetup->Rotation);
	}
}

void gmk::NpcGroup::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
	}
	else
	{
		ActiveNpc->UnbindGameObj(GameObjHandle);

		GfObjUtil::Destroy(GameObjHandle);

		GameObjHandle = GfObjHandle();
		ActiveNpc = nullptr;

		for (gmk::Npc* Npc : *Npcs)
		{
			if (Npc->IsPopCondMatchedExceptDist())
			{
				SetActiveNpc(Npc);

				break;
			}
		}
	}
}

uint32 gmk::NpcGroup::GetNpcId() const
{
	return Params.NpcId;
}

GfObjHandle gmk::NpcGroup::GetGameObjHandle() const
{
	return GameObjHandle;
}

GfQuestHandle gmk::NpcGroup::GetQuestHandle() const
{
	return QuestHandle;
}

gmk::Npc* gmk::NpcGroup::GetActiveNpc() const
{
	return ActiveNpc;
}

bool gmk::NpcGroup::IsValid() const
{
	return Params.NpcId and Params.Sheet and Npcs;
}
