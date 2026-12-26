#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccOccQuery : public mm::NoCopy
{
public:
	static ml::DrMdoQuery* Create(uint8 InViewIndex);

	explicit SceneAccOccQuery(ml::DrMdoQuery* InQuery);
	void SetParams(const mm::Vec3& InPosition, float InScale);
	bool IsRender() const;

private:
	ml::DrMdoQuery* Query = nullptr;
};

MM_NAMESPACE_END()
