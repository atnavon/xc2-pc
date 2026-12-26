#pragma once

#include "ml.h"

#include "grlib/OcclusionQuery.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrOccQueryObjFlag : uint8
{
	DrOccQueryObjFlag_Active,
	DrOccQueryObjFlag_QueryIssuedEven,
	DrOccQueryObjFlag_QueryIssuedOdd,
	DrOccQueryObjFlag_COUNT,
};

MM_ENUM_BITMAP(DrOccQueryObjFlag, DrOccQueryObjFlags);

class DrOccQueryObj : public mm::NoCopy
{
public:
	DrOccQueryObj();
	void Initialize();
	void Finalize();
	void Begin();
	void End();
	bool Update();
	void Reset();
	void SetGroup(ml::DrOccQueryObjGroup* InGroup);
	void SetNextGroupQuery(ml::DrOccQueryObj* InQuery);
	void SetIsActive();
	uint32 GetSamplesPassed();
	ml::DrOccQueryObj* GetNextGroupQuery();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrOccQueryObj);
	grlib::OcclusionQuery OcclusionQuery;
	ml::DrOccQueryObjGroup* Group = nullptr;
	ml::DrOccQueryObj* NextGroupQuery = nullptr;
	ml::DrOccQueryObjFlags Flags;
};

MM_NAMESPACE_END()
