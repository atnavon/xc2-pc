#include "FormUtil.h"

#include "ObjectCharacter.h"
#include "ObjectManager.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_EVT_formation.h"
#include "gf/GfGameManager.h"

#include "gmk/Manager.h"
#include "gmk/Obj.h"

uint32 event::FormUtil::GetReplaceCount(uint32 InFormationId)
{
	uint32 ReplaceFormationId = InFormationId;

	while (EVT_formation->IsValidRowId(ReplaceFormationId))
	{
		if (ReplaceFormationId > InFormationId and not mm::String::IsEmpty(EVT_formation_name(ReplaceFormationId)))
		{
			break;
		}

		ReplaceFormationId++;
	}

	return ReplaceFormationId - InFormationId;
}

bool event::FormUtil::Replace(uint32 InFormationId, uint32 InNpcId)
{
	uint16 GmkSetId = gmk::Manager::Get().FindSetIdByMapId(GfGameManager::GetMapId());

	if (gmk::Obj* GmkObj = gmk::Manager::Get().FindObjById(GmkSetId, gmk::Type_Npc, InNpcId))
	{
		Replace(InFormationId, GmkObj->GetMatrix(true));

		return true;
	}

	return false;
}

bool event::FormUtil::Replace(uint32 InFormationId, const mm::Vec3& InPosition, float InRotation)
{
	Replace(InFormationId, mm::Mat44::RotationMatrixTranslation(mm::Mat44::Yaw(InRotation), InPosition));

	return true;
}

bool event::FormUtil::Replace(uint32 InFormationId, const mm::Mat44& InMatrix)
{
	uint32 CharacterCount = event::ObjectManager::Get().GetCharacterCount();

	if (CharacterCount != 0)
	{
		uint32 CharacterIndex = 0;
		uint32 ReplaceFormationId = InFormationId;

		while (EVT_formation->IsValidRowId(ReplaceFormationId))
		{
			if (ReplaceFormationId > InFormationId and not mm::String::IsEmpty(EVT_formation_name(ReplaceFormationId)))
			{
				break;
			}

			mm::Vec3 Offset = mm::Vec3(EVT_formation_ofsX(ReplaceFormationId), 0.0f, EVT_formation_ofsZ(ReplaceFormationId));
			mm::Vec3 StartPosition = mm::Mat44::TransformPos(InMatrix, Offset);
			mm::Vec3 Position;

			if (not fw::ColiQuery::GetSnapPos(Position, StartPosition + mm::Vec3(0.0f, 1.0f, 0.0f), 6.0f))
			{
				Position = StartPosition;
			}

			float Yaw = mm::Math::DegToRad(EVT_formation_rot(ReplaceFormationId)) + mm::Math::ATan2(InMatrix.F.X, InMatrix.F.Z);

			event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().GetCharacter(CharacterIndex);

			CharacterObject->SetPosition(event::PosAxis(event::PosAxisType_Pos, Position));
			CharacterObject->SetRotation(event::RotAxis(event::RotAxisType_Angle, mm::Vec3(0.0f, Yaw, 0.0f)));

			ReplaceFormationId++;
			CharacterIndex++;

			if (CharacterIndex >= CharacterCount)
			{
				break;
			}
		}
	}

	return true;
}
