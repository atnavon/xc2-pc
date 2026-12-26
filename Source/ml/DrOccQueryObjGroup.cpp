#include "DrOccQueryObjGroup.h"

#include "DrOccQueryObj.h"

ml::DrOccQueryObjGroup::~DrOccQueryObjGroup()
{
	Finalize();
}

void ml::DrOccQueryObjGroup::Finalize()
{
	if (FirstQuery)
	{
		FirstQuery->SetGroup(nullptr);
		FirstQuery = nullptr;
	}
}

void ml::DrOccQueryObjGroup::SetFirstQuery(ml::DrOccQueryObj* InQuery)
{
	FirstQuery = InQuery;
}

ml::DrOccQueryObj* ml::DrOccQueryObjGroup::GetFirstQuery()
{
	return FirstQuery;
}

uint32 ml::DrOccQueryObjGroup::GetSamplesPassed()
{
	if (FirstQuery)
	{
		return FirstQuery->GetSamplesPassed();
	}
	else
	{
		return 0;
	}
}
