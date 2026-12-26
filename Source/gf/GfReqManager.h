#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

using GfReqCallback = void (*)(void*);

struct GfReqCommandInfo
{
	GfReqHandle Handle;
	void* Param = nullptr;
	GfReqCallback Callback = nullptr;
};

class GfReqManager : public GfSingleton<GfReqManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateCommands();
	static void UpdateMicroThreadEntry();
	static GfReqHandle AddCommand(void* InParam, GfReqCallback InCallback);
	static void TerminateCommand();
	static bool IsValid(GfReqHandle InHandle);
	static bool IsExistCommand(GfReqCallback InCallback = nullptr);
	static const fw::UpdateInfo& GetUpdateInfo();

	GfReqManager();
	virtual ~GfReqManager() override;

private:
	bool bTerminate = false;
	mm::FixedCounter<uint32, 1, UINT32_MAX> ReqHandleCounter;
	ml::MICROGROUP MicroGroup;
	ml::MICROTHREAD MicroThread;
	GfReqSmallComManager* SmallComManager = nullptr;
	fw::UpdateInfo UpdateInfo;
	mm::InlineQueue<GfReqCommandInfo, 256> CommandQueue;
};

MM_NAMESPACE_END()
