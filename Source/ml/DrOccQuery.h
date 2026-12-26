#pragma once

#include "ml.h"

#include "DrOccQueryObjGroup.h"

MM_NAMESPACE(ml)

class DrOccQuery : public mm::NoCopy
{
public:
	void Begin();
	void End();
	void Update();
	uint32 GetSamplesPassed() const;

private:
	ml::DrOccQueryObjGroup QueryGroup;
	uint32 SamplesPassed = 0;
};

MM_NAMESPACE_END()
