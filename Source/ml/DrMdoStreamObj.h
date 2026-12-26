#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoStreamObjFlag : uint8
{
	DrMdoStreamObjFlag_PendingReleaseEven,
	DrMdoStreamObjFlag_PendingReleaseOdd,
	DrMdoStreamObjFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoStreamObjFlag, DrMdoStreamObjFlags);

enum DrMdoStreamReadType : uint32
{
	DrMdoStreamReadType_Low,
	DrMdoStreamReadType_Mid,
	DrMdoStreamReadType_High,
};

class DrMdoStreamObj : public mm::NoCopy
{
public:
	explicit DrMdoStreamObj(const char* InPath);
	~DrMdoStreamObj();
	void SetReadType(ml::DrMdoStreamReadType InType);
	bool Update();
	void Release();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoStreamObj);
	ml::DrStreamingList* StreamingList = nullptr;
	ml::DrMdoStreamObjFlags Flags;
	ml::DrMdoStreamReadType ReadType = ml::DrMdoStreamReadType_Low;
};

MM_NAMESPACE_END()
