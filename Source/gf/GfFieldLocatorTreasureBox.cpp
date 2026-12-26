#include "GfFieldLocatorTreasureBox.h"

#include "GfGameUtil.h"
#include "GfQuestTarget.h"

#include "gmk/Manager.h"
#include "gmk/ObjTreasureBox.h"

GfFieldLocatorTreasureBox* GfFieldLocatorTreasureBox::Create(GfQuestHandle InQuestHandle, uint32 InTreasureBoxId)
{
	return mm::New<GfFieldLocatorTreasureBox>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InTreasureBoxId);
}

GfFieldLocatorTreasureBox::GfFieldLocatorTreasureBox(GfQuestHandle InQuestHandle, uint32 InTreasureBoxId)
{
	QuestHandle = InQuestHandle;
	TreasureBoxId = InTreasureBoxId;
	GmkSetId = gmk::Manager::Get().FindSetIdByObjId(gmk::Type_TreasureBox, InTreasureBoxId);

	if (not GmkSetId)
	{
		TreasureBoxId = 0;

		return;
	}

	MapId = gmk::Manager::Get().GetSetMapId(GmkSetId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeCollect(GfQuestTargetCollectType_Treasure, InTreasureBoxId, InQuestHandle, MapId, true));

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorTreasureBox::~GfFieldLocatorTreasureBox()
{
}

void GfFieldLocatorTreasureBox::Update()
{
	if (not TreasureBoxId)
	{
		return;
	}

	PositionCount = 0;

	if (gmk::Obj* GmkObj = gmk::Manager::Get().FindObjById(GmkSetId, gmk::Type_TreasureBox, TreasureBoxId))
	{
		gmk::ObjTreasureBox* TreasureBoxObj = GmkObj->As<gmk::ObjTreasureBox>();

		if (TreasureBoxObj->IsPopCondMatchedExceptDist() and TreasureBoxObj->GetProgress() != gmk::TreasureBoxProgress_Open)
		{
			Position = TreasureBoxObj->GetPosition();
			PositionCount = 1;
		}
	}
}

uint32 GfFieldLocatorTreasureBox::GetPositionCount() const
{
	return PositionCount;
}

mm::Vec3 GfFieldLocatorTreasureBox::GetPosition(uint32 InIndex) const
{
	return Position;
}
