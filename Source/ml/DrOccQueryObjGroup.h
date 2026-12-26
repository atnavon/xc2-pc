#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrOccQueryObjGroup : public mm::NoCopy
{
public:
	~DrOccQueryObjGroup();
	void Finalize();
	void SetFirstQuery(ml::DrOccQueryObj* InQuery);
	ml::DrOccQueryObj* GetFirstQuery();
	uint32 GetSamplesPassed();

private:
	ml::DrOccQueryObj* FirstQuery = nullptr;
};

MM_NAMESPACE_END()
