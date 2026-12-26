#include "DrOccQueryObj.h"

#include "DrOccQueryObjGroup.h"

ml::DrOccQueryObj::DrOccQueryObj()
{
}

void ml::DrOccQueryObj::Initialize()
{
	Flags.Clear();
	Group = nullptr;
	NextGroupQuery = nullptr;

	OcclusionQuery.Initialize(grlib::OcclusionQueryFlag_CpuRead);
}

void ml::DrOccQueryObj::Finalize()
{
	if (Group)
	{
		Group->SetFirstQuery(nullptr);
	}

	Flags.Clear();
	Group = nullptr;
	NextGroupQuery = nullptr;

	OcclusionQuery.Finalize();
}

void ml::DrOccQueryObj::Begin()
{
	OcclusionQuery.Begin();

	Flags.Set(ml::DrOccQueryObjFlag_QueryIssuedEven + ml::DrDblNow);
}

void ml::DrOccQueryObj::End()
{
	OcclusionQuery.End();
}

bool ml::DrOccQueryObj::Update()
{
	Flags.Clear(ml::DrOccQueryObjFlag_QueryIssuedEven + ml::DrDblNow);

	if (Flags.Test(ml::DrOccQueryObjFlag_Active))
	{
		Flags.Clear(ml::DrOccQueryObjFlag_Active);

		return false;
	}

	return true;
}

void ml::DrOccQueryObj::Reset()
{
	Flags.Clear();
}

void ml::DrOccQueryObj::SetGroup(ml::DrOccQueryObjGroup* InGroup)
{
	Group = InGroup;
}

void ml::DrOccQueryObj::SetNextGroupQuery(ml::DrOccQueryObj* InQuery)
{
	NextGroupQuery = InQuery;
}

void ml::DrOccQueryObj::SetIsActive()
{
	Flags.Set(ml::DrOccQueryObjFlag_Active);
}

uint32 ml::DrOccQueryObj::GetSamplesPassed()
{
	if (Flags.Test(ml::DrOccQueryObjFlag_QueryIssuedEven + ml::DrDblNow))
	{
		return OcclusionQuery.GetSamplesPassed();
	}
	else
	{
		return 0;
	}
}

ml::DrOccQueryObj* ml::DrOccQueryObj::GetNextGroupQuery()
{
	return NextGroupQuery;
}
