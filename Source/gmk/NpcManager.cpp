#include "NpcManager.h"

#include "Npc.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_CHR_Bl.h"
#include "gf/GfBdat_CHR_Dr.h"
#include "gf/GfBdat_FLD_NpcPop.h"
#include "gf/GfBdat_RSC_NpcList.h"
#include "gf/GfGameManager.h"

gmk::NpcManager::NpcManager(uint32 InFrameUpdateCount)
{
	FrameUpdateCount = InFrameUpdateCount;

	Create();
}

gmk::NpcManager::~NpcManager()
{
	Dispose();
}

void gmk::NpcManager::Create()
{
	uint32 GroupCount = 0;

	GroupCount += CHR_Dr->GetRowCount();
	GroupCount += CHR_Bl->GetRowCount();
	GroupCount += RSC_NpcList->GetRowCount();

	Groups.Initialize(fw::Mem_Proc);
	Groups.Resize(GroupCount);

	FirstNpcId = RSC_NpcList->GetFirstRowId();
}

void gmk::NpcManager::Dispose()
{
	FirstNpcId = 0;

	Groups.Finalize();
}

void gmk::NpcManager::Update()
{
	if (GfGameManager::IsFadeOut())
	{
		UpdateImmediate();
	}
	else
	{
		if (UpdateIndex >= Groups.GetSize())
		{
			UpdateIndex = 0;
		}

		uint32 UpdateCount = mm::Math::Min(FrameUpdateCount, Groups.GetSize());

		for (uint32 i = 0; i < UpdateCount; ++i)
		{
			if (Groups[UpdateIndex].IsValid())
			{
				Groups[UpdateIndex].Update(bSpawn);
			}

			UpdateIndex++;

			if (UpdateIndex >= Groups.GetSize())
			{
				UpdateIndex = 0;

				break;
			}
		}
	}
}

void gmk::NpcManager::UpdateImmediate()
{
	for (uint32 i = 0; i < Groups.GetSize(); ++i)
	{
		if (Groups[i].IsValid())
		{
			Groups[i].Update(bSpawn);
		}
	}
}

void gmk::NpcManager::SetFrameUpdateCount(uint32 InCount)
{
	FrameUpdateCount = InCount;
}

void gmk::NpcManager::SetSpawnNpc(bool bInEnable)
{
	bSpawn = bInEnable;
}

void gmk::NpcManager::AddNpc(gmk::Npc* InNpc)
{
	const bdat::Sheet* Sheet = InNpc->GetSheet();
	uint32 Id = InNpc->GetId();

	if (not Sheet->IsValidRowId(Id))
	{
		return;
	}

	uint32 NpcId = FLD_NpcPop_NpcID(Id, Sheet);
	gmk::NpcGroup& Group = GetGroupById(NpcId);

	if (not Group.IsValid())
	{
		gmk::NpcGroupParams GroupParams;

		GroupParams.NpcId = NpcId;
		GroupParams.Sheet = Sheet;

		Group.Create(GroupParams);
	}

	Group.AddNpc(InNpc);
}

void gmk::NpcManager::RemoveNpc(gmk::Npc* InNpc)
{
	const bdat::Sheet* Sheet = InNpc->GetSheet();
	uint32 Id = InNpc->GetId();

	if (not Sheet->IsValidRowId(Id))
	{
		return;
	}

	uint32 NpcId = FLD_NpcPop_NpcID(Id, Sheet);
	gmk::NpcGroup& Group = GetGroupById(NpcId);

	Group.RemoveNpc(InNpc);
}

gmk::NpcGroup& gmk::NpcManager::GetGroup(uint32 InIndex)
{
	return Groups[InIndex];
}

gmk::NpcGroup& gmk::NpcManager::GetGroupById(uint32 InNpcId)
{
	uint32 Index;

	if (CHR_Dr->IsValidRowId(InNpcId))
	{
		Index = InNpcId - CHR_Dr->GetFirstRowId();
	}
	else if (CHR_Bl->IsValidRowId(InNpcId))
	{
		Index = InNpcId - CHR_Bl->GetFirstRowId() + CHR_Dr->GetRowCount();
	}
	else
	{
		Index = InNpcId - RSC_NpcList->GetFirstRowId() + CHR_Dr->GetRowCount() + CHR_Bl->GetRowCount();
	}

	return Groups[Index];
}

uint32 gmk::NpcManager::GetGroupCount() const
{
	return Groups.GetSize();
}
