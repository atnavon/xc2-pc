#include "GfFieldLocatorTalkDummyGroup.h"

#include "GfBdat_FLD_QuestTalkDummyGroup.h"
#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfQuestTarget.h"

#include "fw/Transform.h"

#include "gmk/Manager.h"
#include "gmk/Npc.h"

GfFieldLocatorTalkDummyGroup* GfFieldLocatorTalkDummyGroup::Create(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId, uint32 InDummyGroupId)
{
	return mm::New<GfFieldLocatorTalkDummyGroup>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InMapId, InNpcId, InDummyGroupId);
}

GfFieldLocatorTalkDummyGroup::GfFieldLocatorTalkDummyGroup(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId, uint32 InDummyGroupId)
{
	QuestHandle = InQuestHandle;
	MapId = InMapId;
	GmkSetId = gmk::Manager::Get().FindSetIdByMapId(InMapId);

	if (InNpcId)
	{
		NpcIds.Add(InNpcId);
	}

	for (uint32 i = 0; i < FLD_QuestTalkDummyGroup_NpcID_COUNT; ++i)
	{
		if (uint32 NpcId = FLD_QuestTalkDummyGroup_NpcID(InDummyGroupId, i))
		{
			NpcIds.Add(NpcId);
		}
	}

	if (NpcIds.IsEmpty())
	{
		GmkSetId = 0;
	}
}

GfFieldLocatorTalkDummyGroup::~GfFieldLocatorTalkDummyGroup()
{
}

void GfFieldLocatorTalkDummyGroup::Update()
{
	if (not GmkSetId or NpcIds.IsEmpty())
	{
		return;
	}

	Positions.Clear();

	if (gmk::Set* GmkSet = gmk::Manager::Get().FindSetById(GmkSetId))
	{
		for (uint32 NpcId : NpcIds)
		{
			GfQuestIconType IconType = GfQuestTarget::GetIconTypeTalk(NpcId, MapId, QuestHandle, true);

			if (IconType == GfQuestIconType_None)
			{
				continue;
			}

			IconId = GfGameUtil::GetQuestIconId(IconType);

			const gmk::NpcGroup& NpcGroup = GmkSet->GetNpcManager().GetGroupById(NpcId);

			if (GfObjHandle NpcObjHandle = NpcGroup.GetGameObjHandle())
			{
				GfObjAcc NpcObjAcc(NpcObjHandle);

				if (NpcObjAcc.IsValidTransform())
				{
					Positions.Add(NpcObjAcc.GetWorldTransformNoSync().Position);
				}
			}
			else if (gmk::Npc* Npc = NpcGroup.GetActiveNpc())
			{
				mm::Vec3 Position;
				mm::Vec3 Rotation;

				if (Npc->FindPopPosRot(Position, Rotation))
				{
					Positions.Add(Position);
				}
			}
		}
	}
}

uint32 GfFieldLocatorTalkDummyGroup::GetPositionCount() const
{
	return Positions.GetSize();
}

mm::Vec3 GfFieldLocatorTalkDummyGroup::GetPosition(uint32 InIndex) const
{
	return Positions[InIndex];
}
