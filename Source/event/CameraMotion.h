#pragma once

#include "event.h"

#include "CameraBase.h"
#include "CameraEffEvaPlayer.h"
#include "CameraEvaPlayer.h"

MM_NAMESPACE(event)

enum CameraMotionFlag : uint8
{
	CameraMotionFlag_Stream,
	CameraMotionFlag_Play,
	CameraMotionFlag_PlayEffect,
	CameraMotionFlag_COUNT,
};

MM_ENUM_BITMAP(CameraMotionFlag, CameraMotionFlags);

class CameraMotion : public event::CameraBase
{
public:
	explicit CameraMotion(bool bInFocal, bool bInStream);
	virtual ~CameraMotion() override;
	virtual void Update(const event::FrameInfo& InFrameInfo) override;
	void Play(const char* InPath, const mm::Vec3& InOffset);
	void Stop();
	bool IsPlay() const;

private:
	event::CameraMotionFlags Flags;
	const void* BinData = nullptr;
	const void* BinEffectData = nullptr;
	event::CameraEvaPlayer Player;
	event::CameraEffEvaPlayer EffectPlayer;
};

MM_NAMESPACE_END()
