#pragma once

#include "cloud.h"

#include "ml/DrMdoZSortObj.h"

MM_NAMESPACE(cloud)

class ZSortObj : public ml::DrMdoZSortObj
{
public:
	explicit ZSortObj(cloud::Manager* InManager);
	virtual void RenderAlpha() override;

private:
	cloud::Manager* Manager = nullptr;
};

MM_NAMESPACE_END()
