#include "GfFieldLocatorPreciousNotOrder.h"

#include "GfGameUtil.h"

#include "gmk/Manager.h"

GfFieldLocatorPreciousNotOrder* GfFieldLocatorPreciousNotOrder::Create(gmk::ObjPrecious* InPreciousObj)
{
	return mm::New<GfFieldLocatorPreciousNotOrder>(MM_TAG_ALLOC(GfMem_Program), InPreciousObj);
}

GfFieldLocatorPreciousNotOrder::GfFieldLocatorPreciousNotOrder(gmk::ObjPrecious* InPreciousObj)
{
	MapId = gmk::Manager::Get().GetSetMapId(InPreciousObj->GetSet()->GetId());
	IconId = GfGameUtil::GetQuestIconId(GfQuestIconType_Quest);

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}

	GmkAcc.Create(InPreciousObj);
}

GfFieldLocatorPreciousNotOrder::~GfFieldLocatorPreciousNotOrder()
{
}

void GfFieldLocatorPreciousNotOrder::Update()
{
	PositionCount = 0;

	if (GmkAcc.IsValid())
	{
		gmk::ObjPrecious* GmkPreciousObj = GmkAcc.GetObj<gmk::ObjPrecious>();

		if (GmkPreciousObj->IsPopCondMatchedExceptDist())
		{
			PositionCount = 1;
			Position = GmkPreciousObj->GetPosition();
		}
	}
}

uint32 GfFieldLocatorPreciousNotOrder::GetPositionCount() const
{
	if (GmkAcc.IsValid())
	{
		return PositionCount;
	}
	else
	{
		return 0;
	}
}

mm::Vec3 GfFieldLocatorPreciousNotOrder::GetPosition(uint32 InIndex) const
{
	return Position;
}
