#pragma once

#include "ml.h"

#include "DrMdoCtlSeamLight.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamRead : public ml::DrMdoCtlSeamLight
{
public:
	explicit DrMdoCtlSeamRead(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamRead() override;
	void UpdateActiveReads();
	void UpdatePendingReads();
	void RequestRead_BaseChunk(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_LowChunk(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_InstChunk(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_MpfChunk(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_EnvChunk(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_BaseGeometryList(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_GeometryList(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_MidResTexture(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_HighResTexture(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_TextureList(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_InstInstanceList(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_MpfInstanceList(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_MpfPoliList(const ml::DrMdoSeamReadPending& InRead);
	void RequestRead_LightChunk(const ml::DrMdoSeamReadPending& InRead);
	void WaitRead_BaseChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_LowChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_InstChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_MpfChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_EnvChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_BaseGeometryList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_GeometryList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_MidResTexture(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_HighResTexture(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_TextureList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_InstInstanceList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_MpfInstanceList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_MpfPoliList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void WaitRead_LightChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted);
	void AddActiveRead(ml::DrMdoSeamReadBuffer* InReadBuffer, const ml::DrMdoSeamReadPending& InRead, uint32 InChannelIndex, void* InOwner);
	void SetReadError(ml::DrMdoSeamReadType InType, uint32 InSize);
};

MM_NAMESPACE_END()
