#include "ObjClimbing.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfMenuObjFieldIcon.h"

gmk::ObjClimbing::ObjClimbing()
{
}

gmk::ObjClimbing::~ObjClimbing()
{
	gmk::ObjClimbing::Dispose();
}

void gmk::ObjClimbing::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	IconPos = GetPosition();
	IconPos.Y += FLD_wildcardData_valueF4(GfFieldWildcardId_JumpWallOffsetId);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);
	uint8 PopGimmickType = Sheet->GetUInt8Check("OP_gimmickType", InParams.Id);
	uint16 PopGimmickId = Sheet->GetUInt16Check("OP_gimmickID", InParams.Id);
	float PopRadius = Sheet->GetUInt16Check("climiconRadius", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitGimmickCond(PopGimmick, PopGimmickType, PopGimmickId);
	gmk::Util::InitDistCond(PopDistance, PopRadius);
}

void gmk::ObjClimbing::Dispose()
{
	DisposeIcon();

	gmk::Obj::Dispose();
}

void gmk::ObjClimbing::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (gmk::Util::IsInterestPosExist())
	{
		if (IsPopCondMatched())
		{
			if (not IconCallContext)
			{
				CreateIcon();
			}
		}
		else
		{
			DisposeIcon();
		}
	}

	UpdateIcon();
}

void gmk::ObjClimbing::CreateIcon()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeIcon();

	IconCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuFieldIconParams IconParams;

	IconParams.IconId = FLD_wildcardData_valueU2(GfFieldWildcardId_ClimbingIconId);
	IconParams.Position = IconPos;

	GfMenuObjFieldIcon::Open(IconCallContext, IconParams);
}

void gmk::ObjClimbing::DisposeIcon()
{
	if (IconCallContext)
	{
		GfMenuObjFieldIcon::Close(IconCallContext);

		mm::SafeRelease(IconCallContext);
	}
}

void gmk::ObjClimbing::UpdateIcon()
{
	if (IconCallContext)
	{
		GfMenuObjFieldIcon::Disp(IconCallContext, not gmk::Util::IsPointObstructed(IconPos));
	}
}

bool gmk::ObjClimbing::IsPopCondMatched() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(PopGimmick) and not gmk::Util::CheckGimmickCond(PopGimmick))
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}
