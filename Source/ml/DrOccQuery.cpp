#include "DrOccQuery.h"

#include "DrManager.h"
#include "DrOccQueryManager.h"
#include "DrOccQueryObj.h"
#include "DrPixelManager.h"

void ml::DrOccQuery::Begin()
{
	ml::DrOccQueryObj* QueryObj = QueryGroup.GetFirstQuery();

	if (not QueryObj)
	{
		QueryObj = ml::DrManager::Get().GetPixelManager().GetQueryManager().CreateQuery();

		if (not QueryObj)
		{
			return;
		}

		QueryObj->SetGroup(&QueryGroup);

		QueryGroup.SetFirstQuery(QueryObj);
	}

	QueryObj->SetIsActive();
	QueryObj->Begin();
}

void ml::DrOccQuery::End()
{
	if (ml::DrOccQueryObj* QueryObj = QueryGroup.GetFirstQuery())
	{
		QueryObj->End();
	}
}

void ml::DrOccQuery::Update()
{
	SamplesPassed = QueryGroup.GetSamplesPassed();
}

uint32 ml::DrOccQuery::GetSamplesPassed() const
{
	return SamplesPassed;
}
