#include "SceneAccOccQuery.h"

#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrMdoQuery.h"

ml::DrMdoQuery* ml::SceneAccOccQuery::Create(uint8 InViewIndex)
{
	return ml::DrManager::Get().GetModelManager().CreateQuery(InViewIndex);
}

ml::SceneAccOccQuery::SceneAccOccQuery(ml::DrMdoQuery* InQuery)
{
	Query = InQuery;
}

void ml::SceneAccOccQuery::SetParams(const mm::Vec3& InPosition, float InScale)
{
	if (not Query)
	{
		return;
	}

	Query->SetParams(InPosition, InScale);
}

bool ml::SceneAccOccQuery::IsRender() const
{
	if (not Query)
	{
		return false;
	}

	return Query->IsRender();
}
