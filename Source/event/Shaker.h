#pragma once

#include "event.h"

#include "CmdQueue.h"
#include "ShakerCmdUpdate.h"
#include "ShakerResource.h"

MM_NAMESPACE(event)

enum ShakerFlag : uint8
{
	ShakerFlag_Play,
	ShakerFlag_Life,
	ShakerFlag_COUNT,
};

MM_ENUM_BITMAP(ShakerFlag, ShakerFlags);

class Shaker : public mm::NoCopy
{
public:
	Shaker();
	~Shaker();
	void Setup();
	void Cleanup();
	void Clear();
	void Tail();
	void Update(float InDeltaFrame, float InRenderDeltaFrame);
	void Play(uint32 InIndex, float InDuration, float InBlendInDuration, float InBlendOutDuration);
	void Stop();
	uint32 Register(const char* InPath);
	float GetAlpha() const;
	bool IsPlay() const;

private:
	event::ShakerFlags Flags;
	float Elapsed = 0.0f;
	float ElapsedFrame = 0.0f;
	float Life = 0.0f;
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;
	uint32 ResourceCount = 0;
	event::ShakerResource* ActiveResource = nullptr;
	event::ShakerResource Resources[8];
	event::CmdQueue<8> CmdQueue;
	event::ShakerCmdUpdate CmdUpdate;
};

MM_NAMESPACE_END()
