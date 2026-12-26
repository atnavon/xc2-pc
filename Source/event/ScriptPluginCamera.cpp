#include "ScriptPluginCamera.h"

#include "Camera.h"
#include "ObjectCamera.h"
#include "ObjectManager.h"
#include "SeamlessManager.h"
#include "TarAxis.h"
#include "TextManager.h"

#include "gf/GfBdat_EVT_nearfar.h"

#include "vm/Script.h"

static void PlayMotion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);
	float OffsetX = vm::ArgIntOptGet(InThread, 2, 0) / 1000.0f;
	float OffsetY = vm::ArgIntOptGet(InThread, 3, 0) / 1000.0f;
	float OffsetZ = vm::ArgIntOptGet(InThread, 4, 0) / 1000.0f;

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->PlayMotion(Path, mm::Vec3(OffsetX, OffsetY, OffsetZ));
	}
}

static void SetPosition(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		event::PosAxis PrevPosAxis = CameraObject->GetPosAxis();
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		CameraObject->SetPosition(PosAxis, event::Curve_Linear);

		if (PosAxis.GetType() != PrevPosAxis.GetType() or not mm::Vec3::IsNearlyEqual(PosAxis.GetValue(), PrevPosAxis.GetValue()))
		{
			event::TextManager::Get().SetCutChangeFrame();
		}
	}
}

static void MovePosition(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Duration = vm::ArgIntGet(InThread, 5);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 6, event::Curve_Linear);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		CameraObject->MovePosition(PosAxis, Duration, Curve);
	}
}

static void SetTarget(vm::Thread* InThread)
{
	event::TarAxisType AxisType = (event::TarAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		event::TarAxis PrevTarAxis = CameraObject->GetTarAxis();
		event::TarAxis TarAxis;

		if (mm::OneOf(AxisType, event::TarAxisType_Angle, event::TarAxisType_AngleG))
		{
			TarAxis = event::TarAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));
		}
		else
		{
			TarAxis = event::TarAxis(AxisType, X, Y, Z);
		}

		CameraObject->SetTarget(TarAxis, event::Curve_Linear);

		if (TarAxis.GetType() != PrevTarAxis.GetType() or not mm::Vec3::IsNearlyEqual(TarAxis.GetValue(), PrevTarAxis.GetValue()))
		{
			event::TextManager::Get().SetCutChangeFrame();
		}
	}
}

static void MoveTarget(vm::Thread* InThread)
{
	event::TarAxisType AxisType = (event::TarAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Duration = vm::ArgIntGet(InThread, 5);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 6, event::Curve_Linear);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		event::TarAxis TarAxis;

		if (mm::OneOf(AxisType, event::TarAxisType_Angle, event::TarAxisType_AngleG))
		{
			TarAxis = event::TarAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));
		}
		else
		{
			TarAxis = event::TarAxis(AxisType, X, Y, Z);
		}

		CameraObject->MoveTarget(TarAxis, Duration, Curve);
	}
}

static void SetFov(vm::Thread* InThread)
{
	float Fov = vm::ArgIntGet(InThread, 1) / 1000.0f;

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->SetFov(Fov, event::Curve_Linear);
	}
}

static void MoveFov(vm::Thread* InThread)
{
	float Fov = vm::ArgIntGet(InThread, 1) / 1000.0f;
	float Duration = vm::ArgIntGet(InThread, 2);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 3, event::Curve_Linear);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->MoveFov(Fov, Duration, Curve);
	}
}

static void SetRoll(vm::Thread* InThread)
{
	float Roll = vm::ArgIntGet(InThread, 1) / 1000.0f;

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->SetRoll(mm::Math::DegToRad(Roll), event::Curve_Linear);
	}
}

static void MoveRoll(vm::Thread* InThread)
{
	float Roll = vm::ArgIntGet(InThread, 1) / 1000.0f;
	float Duration = vm::ArgIntGet(InThread, 2);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 3, event::Curve_Linear);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->MoveRoll(mm::Math::DegToRad(Roll), Duration, Curve);
	}
}

static void SetNearFar(vm::Thread* InThread)
{
	uint32 Id = vm::ArgIntGet(InThread, 1);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->GetCamera()->SetNear(EVT_nearfar_near(Id));
		CameraObject->GetCamera()->SetFar(EVT_nearfar_far(Id));
	}
}

static void SetCut(vm::Thread* InThread)
{
	const char* CutName = vm::ArgStringGet(InThread, 1);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->SetCutName(CutName);
	}
}

static void FollowPos(vm::Thread* InThread)
{
	bool bEnable = vm::ArgBoolGet(InThread, 1);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->SetFollowPosition(bEnable);
	}
}

static void FollowTarget(vm::Thread* InThread)
{
	bool bEnable = vm::ArgBoolGet(InThread, 1);

	if (event::ObjectCamera* CameraObject = event::ObjectManager::Get().GetActiveCamera())
	{
		CameraObject->SetFollowTarget(bEnable);
	}
}

static void SetSeamlessReadPos(vm::Thread* InThread)
{
	int32 Frame = vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	event::PosAxis PosAxis(event::PosAxisType_PosG, X, Y, Z);

	event::SeamlessManager::Get().AddFramePoint(Frame, PosAxis);
}

static void SetSeamlessReadAxis(vm::Thread* InThread)
{
	int32 Frame = vm::ArgIntGet(InThread, 1);
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 2);
	float X = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 5) / 1000.0f;

	event::PosAxis PosAxis(AxisType, X, Y, Z);

	event::SeamlessManager::Get().AddFramePoint(Frame, PosAxis);
}

static vm::PluginFunction Functions[] =
{
	{ "playMotion", PlayMotion },
	{ "setPos", SetPosition },
	{ "movePos", MovePosition },
	{ "setTar", SetTarget },
	{ "moveTar", MoveTarget },
	{ "setFov", SetFov },
	{ "moveFov", MoveFov },
	{ "setRotZ", SetRoll },
	{ "moveRotZ", MoveRoll },
	{ "setNearfar", SetNearFar },
	{ "setCut", SetCut },
	{ "followPos", FollowPos },
	{ "followTar", FollowTarget },
	{ "setSeamlessReadPos", SetSeamlessReadPos },
	{ "setSeamlessReadAxis", SetSeamlessReadAxis },
	{ nullptr, nullptr },
};

void event::RegisterPluginCamera()
{
	vm::PluginRegister("evt_cam", Functions);
}
