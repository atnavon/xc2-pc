#pragma once

#include "navi.h"

#include "Common.h"

MM_NAMESPACE(navi)

struct ConnectResult
{
	navi::Poli StartPoli;
	navi::Poli EndPoli;
	void* PathBuffer = nullptr;
	uint32 PathBufferSize = 0;
	uint32 PathLength = 0;
	uint32 StartGroupConnectionIndex = 0;
};

void InitConnectResult(navi::ConnectResult& InResult, const navi::Poli& InStartPoli, const navi::Poli& InEndPoli);

struct ConnectEntry
{
	uint16 GroupIndex;
	uint16 GroupConnectionIndex;
};

struct StartCostEntry
{
	uint16 PoliIndex;
	uint8 EdgeIndex;
};

class UtilConnect : public mm::NoCopy
{
public:
	explicit UtilConnect(const navi::World* InWorld, navi::CalcInfo* InCalcInfo);
	void SetWaypointEnable(bool bInEnable);
	bool SearchAStar(navi::ConnectResult* InResult, bool bInWideArea, bool bInStorePath);
	bool SearchAStar();
	void CalcStartCosts(uint8* InStartCostTable, uint16 InGroupIndex);
	void AddResult(uint16 InMeetGroupIndex, const uint8* InCostTable, uint32 InDepth);
	uint32 AddStartResult(uint16* InPath, uint16 InMeetGroupIndex, uint32 InDepth);
	uint32 AddEndResult(uint16* InPath, uint16 InMeetGroupIndex, uint32 InDepth);

private:
	const navi::World* World = nullptr;
	navi::CalcInfo* CalcInfo = nullptr;
	navi::ConnectResult* Result = nullptr;
	bool bWideArea = false;
	bool bResultPath = false;
	bool bWaypointEnable = false;
};

MM_NAMESPACE_END()
