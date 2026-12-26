#include "DataManager.h"

#include "Chara.h"
#include "Manager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "PosAxis.h"
#include "RotAxis.h"
#include "TarAxis.h"
#include "TextManager.h"

event::DataManager::DataManager()
{
}

event::DataManager::~DataManager()
{
	Clear();
}

void event::DataManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_SetupScene:
		case event::MessageType_StartScene:
		{
			SetupScene();

			break;
		}
	}
}

void event::DataManager::Clear()
{
	for (event::DataSceneInfo* SceneInfo : SceneInfos)
	{
		mm::Delete(event::Mem_System, SceneInfo);
	}

	SceneInfos.Clear();
	PendingSceneName = "default";
	ActiveSceneName.Clear();
	ActiveSceneInfo = nullptr;
}

void event::DataManager::SetupScene()
{
	PendingSceneName = event::Manager::Get().GetSceneName();

	UpdateActiveScene();
}

void event::DataManager::UpdateActiveScene()
{
	if (PendingSceneName.Equals(ActiveSceneName))
	{
		return;
	}

	ActiveSceneInfo = nullptr;

	for (event::DataSceneInfo* SceneInfo : SceneInfos)
	{
		if (SceneInfo->SceneName.Equals(PendingSceneName))
		{
			ActiveSceneInfo = SceneInfo;

			break;
		}
	}

	if (not ActiveSceneInfo)
	{
		ActiveSceneInfo = CreateSceneInfo(PendingSceneName);
	}

	ActiveSceneName = PendingSceneName;
}

event::DataSceneInfo* event::DataManager::CreateSceneInfo(const char* InName)
{
	event::DataSceneInfo* SceneInfo = mm::New<event::DataSceneInfo>(MM_TAG_ALLOC(event::Mem_System));

	SceneInfo->SceneName = InName;

	SceneInfos.Add(SceneInfo);

	return SceneInfo;
}

event::DataSceneInfo* event::DataManager::GetActiveSceneInfo()
{
	UpdateActiveScene();

	return ActiveSceneInfo;
}

void event::DataManager::SetSrcOffset(const mm::Vec3& InPosition, float InRotation, bool bInGlobal)
{
	ActiveSceneInfo->SrcMatrix = mm::Mat44::RotationMatrixTranslation(mm::Mat44::Yaw(InRotation), -InPosition);
	ActiveSceneInfo->PosMatrix = mm::Mat44::Mul(ActiveSceneInfo->SrcMatrix, ActiveSceneInfo->DstMatrix);

	if (bInGlobal)
	{
		ActiveSceneInfo->PosMatrixG = ActiveSceneInfo->PosMatrix;
	}
}

void event::DataManager::SetDstOffset(const mm::Vec3& InPosition, float InRotation, bool bInGlobal)
{
	ActiveSceneInfo->DstMatrix = mm::Mat44::RotationMatrixTranslation(mm::Mat44::Yaw(InRotation), InPosition);
	ActiveSceneInfo->PosMatrix = mm::Mat44::Mul(ActiveSceneInfo->SrcMatrix, ActiveSceneInfo->DstMatrix);
	ActiveSceneInfo->Angle = mm::Vec3(0.0f, InRotation, 0.0f);

	if (bInGlobal)
	{
		ActiveSceneInfo->PosMatrixG = ActiveSceneInfo->PosMatrix;
		ActiveSceneInfo->AngleG = ActiveSceneInfo->Angle;
	}
}

mm::Vec3 event::DataManager::AxisToPosition(event::PosAxisType InType, const mm::Vec3& InPosition) const
{
	if (InType >= event::PosAxisType_CharaStart)
	{
		uint32 CharacterIndex = InType - event::PosAxisType_CharaStart;

		if (CharacterIndex >= event::ObjectManager::Get().GetCharacterCount())
		{
			return InPosition;
		}
	}

	return mm::Mat44::TransformPos(GetPositionMatrix(InType), InPosition);
}

mm::Vec3 event::DataManager::AxisToTarget(event::TarAxisType InType, const mm::Vec3& InTarget, const mm::Vec3& InPosition) const
{
	if (InType == event::TarAxisType_Angle)
	{
		return InPosition + mm::Mat44::TransformDir(mm::Mat44::YawPitchRoll(mm::Vec3(InTarget.X, InTarget.Y + ActiveSceneInfo->Angle.Y, 0.0f)), -mm::Vec3::UnitZ);
	}
	else if (InType == event::TarAxisType_AngleG)
	{
		return InPosition + mm::Mat44::TransformDir(mm::Mat44::YawPitchRoll(mm::Vec3(InTarget.X, InTarget.Y + ActiveSceneInfo->AngleG.Y, 0.0f)), -mm::Vec3::UnitZ);
	}
	else if (InType >= event::TarAxisType_CharaStart)
	{
		uint32 CharacterIndex = InType - event::TarAxisType_CharaStart;

		if (CharacterIndex >= event::ObjectManager::Get().GetCharacterCount())
		{
			return InPosition;
		}
	}

	return mm::Mat44::TransformPos(GetTargetMatrix(InType), InTarget);
}

mm::Vec3 event::DataManager::AxisToRotation(event::RotAxisType InType, const mm::Vec3& InRotation, const mm::Vec3& InPosition) const
{
	if (InType >= event::RotAxisType_CharaStart)
	{
		uint32 CharacterIndex = InType - event::RotAxisType_CharaStart;

		if (CharacterIndex >= event::ObjectManager::Get().GetCharacterCount())
		{
			return InRotation;
		}
	}

	return InRotation + mm::Vec3(0.0f, GetYawOffset(InType, InPosition), 0.0f);
}

mm::Mat44 event::DataManager::GetPositionMatrix(event::PosAxisType InType) const
{
	switch (InType)
	{
		case event::PosAxisType_None:
		case event::PosAxisType_Pos:
		{
			return ActiveSceneInfo->PosMatrix;
		}
		case event::PosAxisType_PosG:
		{
			return ActiveSceneInfo->PosMatrixG;
		}
		case event::PosAxisType_Say:
		{
			if (event::Chara* TalkerCharacter = event::TextManager::Get().GetTalkerCharacter())
			{
				if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().SearchCharacterByHandle(TalkerCharacter->GetGameObjHandle()))
				{
					return mm::Mat44::YawPitchRollTranslation(CharacterObject->GetCharacter()->GetRotationTo(), CharacterObject->GetCharacter()->GetPosition());
				}
			}

			break;
		}
		default:
		{
			if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetCharacter(InType - event::PosAxisType_CharaStart))
			{
				return mm::Mat44::YawPitchRollTranslation(CharacterObject->GetCharacter()->GetRotationTo(), CharacterObject->GetCharacter()->GetPosition());
			}

			break;
		}
	}

	return mm::Mat44::Identity;
}

mm::Mat44 event::DataManager::GetTargetMatrix(event::TarAxisType InType) const
{
	switch (InType)
	{
		case event::TarAxisType_None:
		case event::TarAxisType_Pos:
		{
			return ActiveSceneInfo->PosMatrix;
		}
		case event::TarAxisType_PosG:
		{
			return ActiveSceneInfo->PosMatrixG;
		}
		case event::TarAxisType_Say:
		{
			if (event::Chara* TalkerCharacter = event::TextManager::Get().GetTalkerCharacter())
			{
				if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().SearchCharacterByHandle(TalkerCharacter->GetGameObjHandle()))
				{
					return mm::Mat44::YawPitchRollTranslation(CharacterObject->GetCharacter()->GetRotationTo(), CharacterObject->GetCharacter()->GetPosition());
				}
			}

			break;
		}
		case event::TarAxisType_Angle:
		{
			return mm::Mat44::Yaw(ActiveSceneInfo->Angle.Y);
		}
		case event::TarAxisType_AngleG:
		{
			return mm::Mat44::Yaw(ActiveSceneInfo->AngleG.Y);
		}
		default:
		{
			if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetCharacter(InType - event::TarAxisType_CharaStart))
			{
				return mm::Mat44::YawPitchRollTranslation(CharacterObject->GetCharacter()->GetRotationTo(), CharacterObject->GetCharacter()->GetEyePosition());
			}

			break;
		}
	}

	return mm::Mat44::Identity;
}

float event::DataManager::GetYawOffset(event::RotAxisType InType, const mm::Vec3& InPosition) const
{
	switch (InType)
	{
		case event::RotAxisType_None:
		case event::RotAxisType_Angle:
		{
			return ActiveSceneInfo->Angle.Y;
		}
		case event::RotAxisType_AngleG:
		{
			return ActiveSceneInfo->AngleG.Y;
		}
		case event::RotAxisType_Say:
		{
			if (event::Chara* TalkerCharacter = event::TextManager::Get().GetTalkerCharacter())
			{
				if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().SearchCharacterByHandle(TalkerCharacter->GetGameObjHandle()))
				{
					return CharacterObject->GetCharacter()->GetRotationTo().Y;
				}
			}

			break;
		}
		default:
		{
			if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetCharacter(InType - event::RotAxisType_CharaStart))
			{
				mm::Vec3 CharacterPos = CharacterObject->GetCharacter()->GetPosition();

				if (CharacterPos.X != InPosition.X or CharacterPos.Z != InPosition.Z)
				{
					return mm::Math::ATan2(CharacterPos.X - InPosition.X, CharacterPos.Z - InPosition.Z);
				}
			}

			break;
		}
	}

	return 0.0f;
}
