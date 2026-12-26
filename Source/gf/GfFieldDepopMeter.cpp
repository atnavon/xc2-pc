#include "GfFieldDepopMeter.h"

#include "GfGameDepopMeterManager.h"
#include "GfObjAcc.h"
#include "GfSmallComDestroyGameObj.h"

#include "fw/ColiQuery.h"
#include "fw/Transform.h"

GfFieldDepopMeter::GfFieldDepopMeter()
{
}

GfFieldDepopMeter::~GfFieldDepopMeter()
{
	Dispose();
}

void GfFieldDepopMeter::Create(const GfFieldDepopMeterParams& InParams)
{
	Dispose();

	Params = InParams;

	GfObjAcc ObjAcc(InParams.ObjHandle);

	PrevPosition = ObjAcc.GetWorldTransform().Position;

	GfGameDepopMeterManager::AddDepopMeter(this);
}

void GfFieldDepopMeter::Dispose()
{
	if (Params.ObjHandle)
	{
		GfGameDepopMeterManager::RemoveDepopMeter(this);
	}

	Params = GfFieldDepopMeterParams();
	bDepop = false;
}

void GfFieldDepopMeter::Update(float InDeltaTime)
{
	if (not Params.ObjHandle or not bEnable)
	{
		return;
	}

	GfObjAcc ObjAcc(Params.ObjHandle);

	if (not ObjAcc.GetObj())
	{
		return;
	}

	mm::Vec3 Position = ObjAcc.GetWorldTransform().Position;

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Damage | fw::ColiMaterialFlag_Kill;

	fw::ColiQuery::TestLineChar(QueryResult, PrevPosition, Position, QueryParams);

	bDepop = QueryResult.bHit;

	if (bDepop and Params.bDestroy)
	{
		GfSmallComDestroyGameObj::Create(Params.ObjHandle);

		Dispose();
	}

	PrevPosition = Position;
}

void GfFieldDepopMeter::SetEnable(bool bInEnable)
{
	bEnable = bInEnable;
}
