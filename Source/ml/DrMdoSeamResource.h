#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoSeamResource : public mm::NoCopy
{
public:
	static constexpr float FADE_SPEED = 20.0f / 255.0f;
	static constexpr float RELEASE_FRAME = 20.0f;
	static constexpr uint32 RELEASE_FRAME_COUNT = 3;

	explicit DrMdoSeamResource(uint16 InIndex);
	virtual void InitializeResource(const void* InBinResource, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer);
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager);
	uint16 GetIndex() const;
	uint16 GetResourceIndex() const;
	ml::DrMdoSeamReadBuffer* GetReadBuffer() const;

protected:
	const void* BinResource = nullptr;
	uint16 Index = NO_INDEX;
	uint16 ResourceIndex = NO_INDEX;
	ml::DrMdoSeamReadBuffer* ReadBufferObj = nullptr;
};

MM_NAMESPACE_END()
