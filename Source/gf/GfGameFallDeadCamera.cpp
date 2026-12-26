#include "GfGameFallDeadCamera.h"

#include "GfInfo.h"
#include "GfPlayerCameraTarget.h"

#include "ui/Control.h"
#include "ui/ControlCurve.h"
#include "ui/Util.h"

GfGameFallDeadCamera::GfGameFallDeadCamera()
	: fw::Camera(GfMem_Program)
{
}

GfGameFallDeadCamera::~GfGameFallDeadCamera()
{
}

void GfGameFallDeadCamera::OnActivate()
{
	if (GfPlayerCameraTarget* PlayerCameraTarget = GfPlayerCameraTarget::GetPtr())
	{
		Offset = GfInfo::GetCameraTarget() - PlayerCameraTarget->GetTransform().Position;
	}

	Position = GfInfo::GetCameraPosition();
	Target = GfInfo::GetCameraTarget();
	Fov = GfInfo::GetCameraFov();

	SetLookAt(Position, Target, 0.0f);
}

void GfGameFallDeadCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfPlayerCameraTarget* PlayerCameraTarget = GfPlayerCameraTarget::GetPtr())
	{
		Target = PlayerCameraTarget->GetTransform().Position + Offset;
	}

	SetLookAt(Position, Target, 0.0f);
}
