#include "GfFieldLocatorTalkNpc.h"

#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfQuestTarget.h"

#include "fw/Transform.h"

#include "gmk/Manager.h"
#include "gmk/Npc.h"

GfFieldLocatorTalkNpc* GfFieldLocatorTalkNpc::Create(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId)
{
	return mm::New<GfFieldLocatorTalkNpc>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InMapId, InNpcId);
}

GfFieldLocatorTalkNpc* GfFieldLocatorTalkNpc::Create(uint32 InMapId, uint32 InNpcId)
{
	return mm::New<GfFieldLocatorTalkNpc>(MM_TAG_ALLOC(GfMem_Program), InMapId, InNpcId);
}

GfFieldLocatorTalkNpc::GfFieldLocatorTalkNpc(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId)
{
	QuestHandle = InQuestHandle;
	MapId = InMapId;
	NpcId = InNpcId;
	GmkSetId = gmk::Manager::Get().FindSetIdByMapId(InMapId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeTalk(InNpcId, InMapId, InQuestHandle, true));

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorTalkNpc::GfFieldLocatorTalkNpc(uint32 InMapId, uint32 InNpcId)
{
	MapId = InMapId;
	NpcId = InNpcId;
	GmkSetId = gmk::Manager::Get().FindSetIdByMapId(InMapId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestIconType_Quest);

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorTalkNpc::~GfFieldLocatorTalkNpc()
{
}

void GfFieldLocatorTalkNpc::Update()
{
	if (not GmkSetId or not NpcId)
	{
		return;
	}

	PositionCount = 0;

	if (gmk::Set* GmkSet = gmk::Manager::Get().FindSetById(GmkSetId))
	{
		const gmk::NpcGroup& NpcGroup = GmkSet->GetNpcManager().GetGroupById(NpcId);
		GfObjAcc NpcObjAcc(NpcGroup.GetGameObjHandle());

		if (NpcObjAcc.IsValidTransform())
		{
			Position = NpcObjAcc.GetWorldTransformNoSync().Position;
			PositionCount = 1;
		}
		else if (gmk::Npc* Npc = NpcGroup.GetActiveNpc())
		{
			mm::Vec3 DummyRotation;

			if (Npc->FindPopPosRot(Position, DummyRotation))
			{
				PositionCount = 1;
			}
		}
	}
}

uint32 GfFieldLocatorTalkNpc::GetPositionCount() const
{
	return PositionCount;
}

mm::Vec3 GfFieldLocatorTalkNpc::GetPosition(uint32 InIndex) const
{
	return Position;
}
