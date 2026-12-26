#include "RandCmdReply.h"

#include "Chara.h"
#include "ObjectCharacter.h"
#include "RandUtil.h"
#include "TextManager.h"

#include "gf/GfBdat_MSG_fld_randomtalk.h"
#include "gf/GfObjUtil.h"

event::CmdResult event::RandCmdReply::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	uint32 CharaId = InUpdateParams.Params.Args[0].GetInt();
	event::ObjectCharacter* CharaObject = event::RandUtil::FindCharacter(CharaId);

	if (InUpdateParams.IterIndex == 0)
	{
		uint32 TextId = InUpdateParams.Params.Args[1].GetInt();
		bool bTarget = InUpdateParams.Params.Args[2].GetBool();
		float TargetX = InUpdateParams.Params.Args[3].GetFloat();
		float TargetY = InUpdateParams.Params.Args[4].GetFloat();
		float TargetZ = InUpdateParams.Params.Args[5].GetFloat();

		if (event::Chara* Character = CharaObject->GetCharacter())
		{
			if (bTarget)
			{
				mm::Vec3 Rotation = Character->GetRotationTo();
				mm::Vec3 TargetVector = Character->GetPosition() - mm::Vec3(TargetX, TargetY, TargetZ);
				float TargetYaw = mm::Math::NormalizeRotation(-mm::Math::ATan2(TargetVector.X, -TargetVector.Z), Rotation.Y);

				if (mm::Math::IsWithin(TargetYaw - Rotation.Y, mm::Math::DegToRad(-135.0f), mm::Math::DegToRad(135.0f)))
				{
					Character->SetTarget(event::TarAxis(event::TarAxisType_Pos, TargetX, TargetY, TargetZ), -1.0f, event::CharaTargetType_Linear, event::CharaAimType_Normal, -1.0f, -1.0f);
				}
			}

			GfObjUtil::SetTalking(Character->GetGameObjHandle(), true);

			event::TextManager::Get().Reply(Character, fld_randomtalk, TextId);
		}
	}

	if (event::TextManager::Get().IsReplying())
	{
		return event::CmdResult_Stop;
	}

	if (event::Chara* Character = CharaObject->GetCharacter())
	{
		event::TextManager::Get().ReplyEnd(Character);

		GfObjUtil::SetTalking(Character->GetGameObjHandle(), false);
	}

	return event::CmdResult_Done;
}
