#include "GfFieldLocatorPrecious.h"

#include "GfBdat_FLD_PreciousPopList.h"
#include "GfBdat_RSC_GmkSetList.h"
#include "GfGameUtil.h"
#include "GfQuestTarget.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gmk/Manager.h"
#include "gmk/ObjPrecious.h"

GfFieldLocatorPrecious* GfFieldLocatorPrecious::Create(GfQuestHandle InQuestHandle, uint32 InItemId)
{
	return mm::New<GfFieldLocatorPrecious>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InItemId);
}

GfFieldLocatorPrecious::GfFieldLocatorPrecious(GfQuestHandle InQuestHandle, uint32 InItemId)
{
	QuestHandle = InQuestHandle;
	ItemId = InItemId;

	Setup();
}

GfFieldLocatorPrecious::~GfFieldLocatorPrecious()
{
}

void GfFieldLocatorPrecious::Update()
{
	if (not ItemId)
	{
		return;
	}

	Positions.Clear();

	for (uint32 i = 0; i < GmkAccCount; ++i)
	{
		if (not GmkAccs[i].IsValid())
		{
			Setup();

			return;
		}

		gmk::ObjPrecious* PreciousObj = GmkAccs[i].GetObj<gmk::ObjPrecious>();

		if (not PreciousObj->IsObtained() and PreciousObj->IsPopCondMatchedExceptDist())
		{
			Positions.Add(PreciousObj->GetPosition());
		}
	}
}

uint32 GfFieldLocatorPrecious::GetPositionCount() const
{
	return Positions.GetSize();
}

mm::Vec3 GfFieldLocatorPrecious::GetPosition(uint32 InIndex) const
{
	return Positions[InIndex];
}

void GfFieldLocatorPrecious::Setup()
{
	Positions.Clear();

	for (uint32 i = 0; i < GmkAccCount; ++i)
	{
		GmkAccs[i].Dispose();
	}

	GmkAccCount = 0;

	uint32 GmkSetId = 0;

	gmk::Manager::Get().TraverseObj<gmk::ObjPrecious>([this](gmk::ObjPrecious* IterPreciousObj)
	{
		if (IterPreciousObj->IsValid() and IterPreciousObj->GetItemId() == ItemId and not IterPreciousObj->IsObtained())
		{
			GmkAccs[GmkAccCount].Create(IterPreciousObj);
			Positions.Add(IterPreciousObj->GetPosition());

			GmkAccCount++;

			if (Positions.IsFull())
			{
				return true;
			}
		}

		return false;
	});

	if (GmkAccCount)
	{
		GmkSetId = gmk::Manager::Get().FindSetIdByObjId(gmk::Type_Precious, GmkAccs[0].GetObj()->GetId());
	}
	else
	{
		for (uint32 IterGmkSetId : RSC_GmkSetList)
		{
			if (const char* SheetName = gmk::Manager::Get().GetSheetNameByType(IterGmkSetId, gmk::Type_Precious))
			{
				if (const bdat::Sheet* Sheet = fw::BdatManager::GetSheet(SheetName))
				{
					for (uint32 IterPreciousId : Sheet)
					{
						if (ItemId == FLD_PreciousPopList_itmID(IterPreciousId, Sheet))
						{
							GmkSetId = IterGmkSetId;

							break;
						}
					}
				}
			}

			if (GmkSetId)
			{
				break;
			}
		}
	}

	if (not GmkSetId)
	{
		Positions.Clear();

		for (uint32 i = 0; i < GmkAccCount; ++i)
		{
			GmkAccs[i].Dispose();
		}

		GmkAccCount = 0;
		ItemId = 0;

		return;
	}

	MapId = gmk::Manager::Get().GetSetMapId(GmkSetId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeCollect(GfQuestTargetCollectType_Precious, ItemId, QuestHandle, MapId, true));

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}
