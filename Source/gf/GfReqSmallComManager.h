#pragma once

#include "gf.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfReqSmallComManager : public mm::PtrSingleton<GfReqSmallComManager>
{
public:
	static GfSmallComHandle AllocateHandle();
	static GfSmallComHandle AddRequest(GfSmallCom* InCommand);
	static GfSmallComHandle AddRequestParallel(GfSmallCom* InCommand);
	static GfSmallCom* GetCommand(GfSmallComHandle InHandle);
	static bool IsExistCommand();
	static bool IsExistCommandWithoutParallel();
	static bool IsExistCommand(GfSmallComType InType);
	static bool IsExistCommand(GfSmallComHandle InHandle);

	GfReqSmallComManager();
	virtual ~GfReqSmallComManager() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	bool Update(const fw::UpdateInfo& InUpdateInfo, GfSmallComGroup InGroup);
	void UpdateParallel(const fw::UpdateInfo& InUpdateInfo);
	bool CanUpdateParallel(GfSmallCom* InCommand) const;

private:
	bool bUpdating = false;
	mm::FixedCounter<uint64, 1, UINT64_MAX> HandleCounter;
	mm::InlineList<GfSmallCom*, 2048> Commands;
	mm::InlineList<GfSmallCom*, 2048> ParallelCommands;
	mm::InlineList<GfSmallCom*, 2048> PendingParallelCommands;
};

MM_NAMESPACE_END()
