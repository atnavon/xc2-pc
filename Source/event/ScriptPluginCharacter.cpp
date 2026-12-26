#include "ScriptPluginCharacter.h"

#include "Chara.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "RotAxis.h"
#include "ScheduleManager.h"
#include "Scheduler.h"

#include "gf/GfDataBlade.h"
#include "gf/GfObjCommon.h"

#include "vm/Script.h"

static void SetPosition(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		CharacterObject->SetPosition(PosAxis);
		CharacterObject->GetCharacter()->ResetDynamics(0);
	}
}

static void WalkPosition(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	event::CharaWalkType Type = (event::CharaWalkType)vm::ArgIntOptGet(InThread, 5, 0);
	bool bAlignToGround = vm::ArgBoolOptGet(InThread, 6, true);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		CharacterObject->WalkPosition(PosAxis, Type, bAlignToGround);
	}
}

static void LinearPosition(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	bool bAlignToGround = vm::ArgBoolOptGet(InThread, 5, false);
	float Duration = vm::ArgIntOptGet(InThread, 6, 0);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 7, event::Curve_Linear);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		CharacterObject->LinearPosition(PosAxis, bAlignToGround, Duration, Curve);
	}
}

static void SetRotation(vm::Thread* InThread)
{
	event::RotAxisType AxisType = (event::RotAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::RotAxis RotAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));

		CharacterObject->SetRotation(RotAxis);
		CharacterObject->GetCharacter()->ResetDynamics(0);
	}
}

static void TurnRotation(vm::Thread* InThread)
{
	event::RotAxisType AxisType = (event::RotAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	event::CharaTurnType Type = (event::CharaTurnType)vm::ArgIntOptGet(InThread, 5, 0);
	float Speed = vm::ArgIntOptGet(InThread, 6, 100) / 100.0f;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::ScheduleManager::Get().SetUse(event::ScheduleUseFlag_Turn, false, CharacterObject->GetCharacter()->GetGameObjHandle());

		event::RotAxis RotAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));

		CharacterObject->TurnRotation(RotAxis, Type, Speed);
	}
}

static void LinearRotation(vm::Thread* InThread)
{
	event::RotAxisType AxisType = (event::RotAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Duration = vm::ArgIntOptGet(InThread, 5, 0);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 6, event::Curve_Linear);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::RotAxis RotAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));

		CharacterObject->LinearRotation(RotAxis, Duration, Curve);
	}
}

static void SetTarget(vm::Thread* InThread)
{
	event::TarAxisType AxisType = (event::TarAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Duration = vm::ArgIntGet(InThread, 5);
	event::CharaTargetType Type = (event::CharaTargetType)vm::ArgIntOptGet(InThread, 6, 0);
	event::CharaAimType AimType = (event::CharaAimType)vm::ArgIntOptGet(InThread, 7, 0);
	bool bBlend = vm::ArgBoolOptGet(InThread, 8, false);
	float BlendInDuration = bBlend ? vm::ArgIntOptGet(InThread, 9, -1) : -1;
	float BlendOutDuration = bBlend ? vm::ArgIntOptGet(InThread, 10, -1) : -1;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::ScheduleManager::Get().SetUse(event::ScheduleUseFlag_Look, false, CharacterObject->GetCharacter()->GetGameObjHandle());

		event::TarAxis TarAxis;

		if (mm::OneOf(AxisType, event::TarAxisType_Angle, event::TarAxisType_AngleG))
		{
			TarAxis = event::TarAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));
		}
		else
		{
			TarAxis = event::TarAxis(AxisType, X, Y, Z);
		}

		CharacterObject->SetTarget(TarAxis, Duration, Type, AimType, BlendInDuration, BlendOutDuration);
	}
}

static void SetIdle(vm::Thread* InThread)
{
	event::CharaIdleType Type = (event::CharaIdleType)vm::ArgIntGet(InThread, 1);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->SetIdle(Type);
	}
}

static void PlayAction(vm::Thread* InThread)
{
	event::CharaActionType Type = (event::CharaActionType)vm::ArgIntGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	bool bBlendIn = vm::ArgBoolOptGet(InThread, 3, true);
	bool bBlendOut = vm::ArgBoolOptGet(InThread, 4, true);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		event::ScheduleManager::Get().SetUse(event::ScheduleUseFlag_Turn, false, CharacterObject->GetCharacter()->GetGameObjHandle());

		CharacterObject->GetCharacter()->PlayAction(Type, Duration, bBlendIn, bBlendOut);
	}
}

static void PlayMotion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	float Speed = vm::ArgIntGet(InThread, 3) / 100.0f;
	float StartFrame = vm::ArgIntOptGet(InThread, 4, 0);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayMotion(Path, Duration, Speed, StartFrame);
	}
}

static void PlayMotionABC(vm::Thread* InThread)
{
	const char* PathIn = vm::ArgStringGet(InThread, 1);
	const char* PathLoop = vm::ArgStringGet(InThread, 2);
	const char* PathOut = vm::ArgStringGet(InThread, 3);
	float DurationIn = vm::ArgIntGet(InThread, 4);
	float DurationOut = vm::ArgIntGet(InThread, 5);
	float Speed = vm::ArgIntGet(InThread, 6) / 100.0f;
	bool bBlend = vm::ArgBoolOptGet(InThread, 7, false);
	float BlendInDuration = bBlend ? vm::ArgIntOptGet(InThread, 8, -1) : -1;
	float BlendOutDuration = bBlend ? vm::ArgIntOptGet(InThread, 9, -1) : -1;
	float StartFrame = vm::ArgIntOptGet(InThread, 10, 0);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayMotionABC(PathIn, PathLoop, PathOut, DurationIn, DurationOut, Speed, BlendInDuration, BlendOutDuration, StartFrame);
	}
}

static void PlayHead(vm::Thread* InThread)
{
	event::CharaHeadType Type = (event::CharaHeadType)vm::ArgIntGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	bool bBlendIn = vm::ArgBoolOptGet(InThread, 3, true);
	bool bBlendOut = vm::ArgBoolOptGet(InThread, 4, true);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayHead(Type, Duration, bBlendIn, bBlendOut);
	}
}

static void PlayFacial(vm::Thread* InThread)
{
	event::CharaFacialType Type = (event::CharaFacialType)vm::ArgIntGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	bool bBrow = vm::ArgBoolOptGet(InThread, 3, false);
	int32 BrowId = bBrow ? vm::ArgIntOptGet(InThread, 4, 0) : -1;
	float BrowWeight = bBrow ? vm::ArgIntOptGet(InThread, 5, -100) / 100.0f : -1.0f;
	bool bEye = vm::ArgBoolOptGet(InThread, 6, false);
	int32 EyeId = bEye ? vm::ArgIntOptGet(InThread, 7, 0) : -1;
	float EyeWeight = bEye ? vm::ArgIntOptGet(InThread, 8, -100) / 100.0f : -1.0f;
	bool bLip = vm::ArgBoolOptGet(InThread, 9, false);
	int32 LipId = bLip ? vm::ArgIntOptGet(InThread, 10, 0) : -1;
	float LipWeight = bLip ? vm::ArgIntOptGet(InThread, 11, -100) / 100.0f : -1.0f;
	bool bBlend = vm::ArgBoolOptGet(InThread, 12, false);
	float BlendInDuration = bBlend ? vm::ArgIntOptGet(InThread, 13, -1) : -1;
	float BlendOutDuration = bBlend ? vm::ArgIntOptGet(InThread, 14, -1) : -1;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayFacial(Type, Duration, BrowId, BrowWeight, EyeId, EyeWeight, LipId, LipWeight, BlendInDuration, BlendOutDuration);
	}
}

static void PlayTalk(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);
	bool bLip = vm::ArgBoolOptGet(InThread, 2, false);
	bool bLipWeightCombine = bLip ? vm::ArgBoolOptGet(InThread, 3, true) : true;
	bool bLipsync = bLip ? vm::ArgBoolOptGet(InThread, 4, true) : true;
	float LipWeight = bLip ? vm::ArgIntOptGet(InThread, 5, -100) / 100.0f : -1.0f;
	float LipSpeed = bLip ? vm::ArgIntOptGet(InThread, 6, -100) / 100.0f : -1.0f;
	bool bHead = vm::ArgBoolOptGet(InThread, 7, false);
	float HeadWeight = bHead ? vm::ArgIntOptGet(InThread, 8, -100) / 100.0f : -1.0f;
	float HeadSpeed = bHead ? vm::ArgIntOptGet(InThread, 9, -100) / 100.0f : -1.0f;

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayTalk(true, Duration, bLipWeightCombine, bLipsync, LipWeight, LipSpeed, HeadWeight, HeadSpeed);
	}
}

static void PlayWink(vm::Thread* InThread)
{
	event::CharaWinkType Type = (event::CharaWinkType)vm::ArgIntGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	bool bManual = vm::ArgBoolOptGet(InThread, 3, false);
	float LensTargetX = bManual ? vm::ArgIntOptGet(InThread, 4, 0) / 100.0f : 0.0f;
	float LensTargetY = bManual ? vm::ArgIntOptGet(InThread, 5, 0) / 100.0f : 0.0f;
	int32 TargetCharacterIndex = vm::ArgIntOptGet(InThread, 6, NO_INDEX);
	bool bBlendIn = vm::ArgBoolOptGet(InThread, 7, false);
	bool bBlendOut = vm::ArgBoolOptGet(InThread, 8, false);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayWink(Type, Duration, bManual, LensTargetX, LensTargetY, TargetCharacterIndex, bBlendIn, bBlendOut);
	}
}

static void Mount(vm::Thread* InThread)
{
	int32 MountToCharacterIndex = vm::ArgIntGet(InThread, 1);
	const char* MountToBoneName = vm::ArgStringGet(InThread, 2);
	float PositionX = vm::ArgIntOptGet(InThread, 3, 0) / 1000.0f;
	float PositionY = vm::ArgIntOptGet(InThread, 4, 0) / 1000.0f;
	float PositionZ = vm::ArgIntOptGet(InThread, 5, 0) / 1000.0f;
	float RotationX = vm::ArgIntOptGet(InThread, 6, 0) / 1000.0f;
	float RotationY = vm::ArgIntOptGet(InThread, 7, 0) / 1000.0f;
	float RotationZ = vm::ArgIntOptGet(InThread, 8, 0) / 1000.0f;

	if (MountToCharacterIndex >= 4)
	{
		if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
		{
			event::ObjectCharacter* MountToCharacterObject = event::ObjectManager::Get().GetCharacter(MountToCharacterIndex - 4);

			if (MountToCharacterObject and MountToCharacterObject != CharacterObject)
			{
				mm::Vec3 Position(PositionX, PositionY, PositionZ);
				mm::Vec3 Rotation(mm::Math::DegToRad(RotationX), mm::Math::DegToRad(RotationY), mm::Math::DegToRad(RotationZ));

				CharacterObject->GetCharacter()->Mount(MountToCharacterObject->GetCharacter(), MountToBoneName, Position, Rotation);
			}
		}
	}
}

static void PlayFade(vm::Thread* InThread)
{
	bool bFadeOut = vm::ArgBoolGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);

	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetActiveCharacter())
	{
		CharacterObject->GetCharacter()->PlayFade(bFadeOut, Duration);
	}
}

static void PlayVolumeFade(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	uint32 Id = vm::ArgIntOptGet(InThread, 2, 1);
	float ScaleX = vm::ArgFixedOptGet(InThread, 3, 1.0f);
	float ScaleY = vm::ArgFixedOptGet(InThread, 4, 1.0f);
	float ScaleZ = vm::ArgFixedOptGet(InThread, 5, 1.0f);
	float CenterX = vm::ArgFixedOptGet(InThread, 6, 0.0f);
	float CenterY = vm::ArgFixedOptGet(InThread, 7, 0.0f);
	float CenterZ = vm::ArgFixedOptGet(InThread, 8, 0.0f);
	float Distance = vm::ArgFixedOptGet(InThread, 9, 0.5f);
	float Directivity = vm::ArgFixedOptGet(InThread, 10, 1.0f);
	int32 MeshIndex = vm::ArgIntOptGet(InThread, 11, NO_INDEX);
	float Ratio = vm::ArgFixedOptGet(InThread, 12, 0.5f);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);
		mm::Vec3 Scale(ScaleX, ScaleY, ScaleZ);
		mm::Vec3 Center(CenterX, CenterY, CenterZ);

		CharacterObject->GetCharacter()->PlayVolumeFade(1, Id, Scale, Center, MeshIndex, Distance, Directivity, Ratio);
	}
}

static void PlayVolumeFadeAnim(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	float Ratio = vm::ArgFixedOptGet(InThread, 2, 0.5f);
	float Duration = vm::ArgFixedOptGet(InThread, 3, 0.0f);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->PlayVolumeFadeAnim(1, Ratio, Duration);
	}
}

static void StopVolumeFade(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->StopVolumeFade(1);
	}
}

static void PlayRimBloom(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	uint32 Id = vm::ArgIntOptGet(InThread, 2, 1);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->PlayRimBloom(Id);
	}
}

static void StopRimBloom(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->StopRimBloom();
	}
}

static void SetPartDisp(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	const char* PartName = vm::ArgStringGet(InThread, 2);
	bool bEnable = vm::ArgBoolGet(InThread, 3);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->SetDispPart(PartName, bEnable);
	}
}

static void SetExtraParam(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	const char* ParamName = vm::ArgStringGet(InThread, 2);
	float Value = vm::ArgFixedGet(InThread, 3);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->SetEtcParam(ParamName, Value);
	}
}

static void SetWeaponDisp(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	bool bDisp = vm::ArgBoolGet(InThread, 2);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			CharacterObject->GetCharacter()->SetHideWeapon(event::CharaWeaponHideType_Script, not bDisp, i);
		}
	}
}

static void SetWeaponDispByBlade(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntGet(InThread, 1);
	bool bDisp = vm::ArgBoolGet(InThread, 2);

	event::Object* Object = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, GfDataBlade::GetCreatorDriverId(BladeId));

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			CharacterObject->GetCharacter()->SetHideWeapon(event::CharaWeaponHideType_Script, not bDisp, i);
		}
	}
}

static void SetCharacterDisp(vm::Thread* InThread)
{
	const char* CharaName = vm::ArgStringGet(InThread, 1);
	bool bEnable = vm::ArgBoolGet(InThread, 2);

	event::Object* Object = event::ObjectManager::Get().SearchObjectByName(CharaName);

	if (Object and Object->GetType() == event::ObjectType_Character)
	{
		event::ObjectCharacter* CharacterObject = mm::BaseCast<event::ObjectCharacter>(Object);

		CharacterObject->GetCharacter()->PlayFade(not bEnable, 0.0f);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "setPos", SetPosition },
	{ "walkPos", WalkPosition },
	{ "linerPos", LinearPosition },
	{ "setRot", SetRotation },
	{ "turnRot", TurnRotation },
	{ "linerRot", LinearRotation },
	{ "setTar", SetTarget },
	{ "setIdle", SetIdle },
	{ "playAction", PlayAction },
	{ "playMotion", PlayMotion },
	{ "playMotionABC", PlayMotionABC },
	{ "playHead", PlayHead },
	{ "playFacial", PlayFacial },
	{ "playTalk", PlayTalk },
	{ "playWink", PlayWink },
	{ "mount", Mount },
	{ "playFade", PlayFade },
	{ "playVolumeFade", PlayVolumeFade },
	{ "playVolumeFadeAnim", PlayVolumeFadeAnim },
	{ "stopVolumeFade", StopVolumeFade },
	{ "playRimBloom", PlayRimBloom },
	{ "stopRimBloom", StopRimBloom },
	{ "setPartsDisp", SetPartDisp },
	{ "setExtParam", SetExtraParam },
	{ "setWeaponDisp", SetWeaponDisp },
	{ "setWeaponDispByBladeID", SetWeaponDispByBlade },
	{ "setCharaDisp", SetCharacterDisp },
	{ nullptr, nullptr },
};

void event::RegisterPluginCharacter()
{
	vm::PluginRegister("evt_chara", Functions);
}
