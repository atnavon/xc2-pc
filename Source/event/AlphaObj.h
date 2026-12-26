#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum AlphaType : uint32
{
	AlphaType_Outsider,
	AlphaType_Model,
	AlphaType_Stream,
	AlphaType_Schedule,
	AlphaType_COUNT,
};

enum AlphaObjFlag : uint8
{
	AlphaObjFlag_Active,
	AlphaObjFlag_COUNT,
};

MM_ENUM_BITMAP(AlphaObjFlag, AlphaObjFlags);

class AlphaObj : public mm::NoCopy
{
public:
	explicit AlphaObj(GfObjHandle InGameObjHandle);
	~AlphaObj();
	void Update();
	void SetAlpha(event::AlphaType InType, float InAlpha, float InBelongingAlpha);
	bool IsActive() const;
	GfObjHandle GetGameObjHandle() const;

private:
	event::AlphaObjFlags Flags;
	GfObjHandle GameObjHandle;
	float AlphaComponents[event::AlphaType_COUNT] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float BelongingAlphaComponents[event::AlphaType_COUNT] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float Alpha = 1.0f;
	float BelongingAlpha = 1.0f;
	uint32 InactiveFrameCounter = 0;
};

MM_NAMESPACE_END()
