#include "DrMdoStreamObj.h"

#include "DrManager.h"
#include "DrStreamingManager.h"

ml::DrMdoStreamObj::DrMdoStreamObj(const char* InPath)
{
	StreamingList = ml::DrManager::Get().GetStreamingManager().CreateStreamingList(InPath);
}

ml::DrMdoStreamObj::~DrMdoStreamObj()
{
	mm::Release(StreamingList);
}

void ml::DrMdoStreamObj::SetReadType(ml::DrMdoStreamReadType InType)
{
	ReadType = InType;
}

bool ml::DrMdoStreamObj::Update()
{
	if (Flags.Test(ml::DrMdoStreamObjFlag_PendingReleaseEven + ml::DrDblNow))
	{
		return true;
	}

	ml::DrStreamingListUseMode UseMode;

	switch (ReadType)
	{
		case ml::DrMdoStreamReadType_High:
			UseMode = ml::DrStreamingListUseMode_HighRes;
			break;
		case ml::DrMdoStreamReadType_Mid:
			UseMode = ml::DrStreamingListUseMode_MidRes;
			break;
		default:
			UseMode = ml::DrStreamingListUseMode_LowRes;
			break;
	}

	StreamingList->SetUseMode(UseMode);

	return false;
}

void ml::DrMdoStreamObj::Release()
{
	Flags.Set(ml::DrMdoStreamObjFlag_PendingReleaseEven + ml::DrDblNext);
}
