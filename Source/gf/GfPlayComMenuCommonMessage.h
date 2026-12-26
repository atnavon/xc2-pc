#pragma once

#include "gf.h"

#include "GfMenuObjCommonText.h"
#include "GfPlayCom.h"

#include "mm/Counter.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

class GfPlayComMenuCommonMessage : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuCommonMessage, GfPlayCom);

	static GfPlayComMenuCommonMessage* Create(uint32 InCommonWindowId);
	static bool IsDisp(uint32 InHandle);
	static uint32 GetResult(uint32 InHandle);

	explicit GfPlayComMenuCommonMessage(uint32 InCommonWindowId);
	virtual ~GfPlayComMenuCommonMessage() override;
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	uint32 GetHandle() const;

private:
	struct CommonMessageInfo
	{
		uint32 Handle : 24;
		uint32 Result : 8;
	};

	static inline mm::FixedCounter<uint32, 0, 0xFFFFFF> HandleCounter;
	static inline mm::InlineQueue<CommonMessageInfo, 32> MessageInfos;

	uint32 Handle = 0;
	uint32 CommonWindowId = 0;
};

MM_NAMESPACE_END()
