#pragma once

#include "event.h"

#include "CameraBase.h"
#include "CameraCmdSetEnable.h"
#include "CameraCmdSetFov.h"
#include "CameraCmdSetNearFar.h"
#include "CameraCmdSetPositionTarget.h"
#include "CameraField.h"
#include "CameraHands.h"
#include "CameraMotion.h"
#include "CmdQueue.h"

MM_NAMESPACE(event)

class Camera : public event::CameraBase
{
public:
	explicit Camera(uint32 InViewIndex, bool bInFocal, bool bInStream);
	virtual ~Camera() override;
	virtual void Update(const event::FrameInfo& InFrameInfo) override;
	virtual void Tail() override;
	void Start();
	void End();
	void SetActiveCamera(event::CameraBase* InCamera);
	event::CameraHands* GetHandsCamera();
	event::CameraMotion* GetMotionCamera();
	uint32 GetViewIndex() const;

private:
	uint32 ViewIndex = 0;
	event::CameraBase* ActiveCamera = nullptr;
	event::CameraField FieldCamera;
	event::CameraHands HandsCamera;
	event::CameraMotion MotionCamera;
	event::CmdQueue<8> CmdQueue;
	event::CameraCmdSetEnable CmdSetEnable;
	event::CameraCmdSetPositionTarget CmdSetPositionTarget;
	event::CameraCmdSetFov CmdSetFov;
	event::CameraCmdSetNearFar CmdSetNearFar;
};

MM_NAMESPACE_END()
