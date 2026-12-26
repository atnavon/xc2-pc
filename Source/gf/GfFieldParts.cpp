#include "GfFieldParts.h"

#include "GfBdat_FLD_LODList.h"
#include "GfDataFlags.h"
#include "GfGameObjManager.h"
#include "GfMapManager.h"
#include "GfObjCommon.h"
#include "GfObjSetupMapPart.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

#include "fw/ColiObj.h"
#include "fw/ModelObj.h"

#include "gmk/Util.h"

#include "ml/SceneAccSeamPart.h"
#include "ml/SceneAccSeamParts.h"

void GfFieldParts::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateParts();

	This->ColiAnim.Update(InUpdateInfo);
}

void GfFieldParts::UpdateParts()
{
	if (This->bEvent)
	{
		return;
	}

	This->bUpdatingParts = true;

	for (uint32 i = 0; i < mm::Math::Min(This->PartInfos.GetSize(), 4); ++i)
	{
		if (This->UpdateRoundRobinIndex >= This->PartInfos.GetSize())
		{
			This->UpdateRoundRobinIndex = 0;
		}

		UpdatePart(This->PartInfos[This->UpdateRoundRobinIndex]);

		This->UpdateRoundRobinIndex++;
	}

	This->bUpdatingParts = false;
}

void GfFieldParts::UpdatePartsImmediate()
{
	for (uint32 i = 0; i < This->PartInfos.GetSize(); ++i)
	{
		UpdatePart(This->PartInfos[i]);
	}
}

void GfFieldParts::UpdatePart(GfFieldPartInfo& InPartInfo)
{
	if (not InPartInfo.Id)
	{
		return;
	}

	uint8 MatchCondIndex = NO_INDEX;

	for (uint32 i = 0; i < mm::CountOf(InPartInfo.CondInfos); ++i)
	{
		GfFieldPartCondInfo& CondInfo = InPartInfo.CondInfos[i];
		uint32 CondCount = 0;
		uint32 MatchCount = 0;

		if (gmk::Util::IsValidScenarioCond(CondInfo.Scenario))
		{
			CondCount++;

			if (gmk::Util::CheckScenarioCond(CondInfo.Scenario))
			{
				MatchCount++;
			}
		}

		if (gmk::Util::IsValidQuestCond(CondInfo.Quest))
		{
			CondCount++;

			if (gmk::Util::CheckQuestCond(CondInfo.Quest))
			{
				MatchCount++;
			}
		}

		if (gmk::Util::IsValidGameCond(CondInfo.Condition))
		{
			CondCount++;

			if (gmk::Util::CheckGameCond(CondInfo.Condition))
			{
				MatchCount++;
			}
		}

		if (CondCount and CondCount == MatchCount)
		{
			MatchCondIndex = i;

			break;
		}
	}

	if (InPartInfo.MatchCondIndex != MatchCondIndex and MatchCondIndex != NO_INDEX)
	{
		bool bDisp = FLD_LODList_VisibleChange(InPartInfo.Id, MatchCondIndex) != 0;
		bool bAnimReverse = FLD_LODList_AnimReverseChange(InPartInfo.Id, MatchCondIndex) != 0;
		bool bAnimSkip = FLD_LODList_AnimReverseSkip(InPartInfo.Id, MatchCondIndex) != 0;
		bool bAnimPause = FLD_LODList_AnimPause(InPartInfo.Id, MatchCondIndex) != 0;

		SetDisp(InPartInfo.Id, bDisp, true);
		SetAnim(InPartInfo.Id, bAnimReverse, bAnimSkip);
		SetPlaySpeed(InPartInfo.Id, bAnimPause ? 0.0f : 1.0f);
	}

	InPartInfo.MatchCondIndex = MatchCondIndex;
}

void GfFieldParts::ApplyInitialState()
{
	for (uint32 IterLodId : FLD_LODList)
	{
		SetDisp(IterLodId, IsInitDisp(IterLodId), true);
		SetAnim(IterLodId, IsInitAnimReverse(IterLodId), true);
	}
}

void GfFieldParts::ApplySaveData()
{
	for (uint32 IterLodId : FLD_LODList)
	{
		SetDisp(IterLodId, IsDisp(IterLodId), false);
		SetAnim(IterLodId, IsAnimReverse(IterLodId), true);
	}
}

void GfFieldParts::ApplyDisp()
{
	for (const GfFieldPartInfo& PartInfo : This->PartInfos)
	{
		This->ColiAnim.SetDisp(GetLodId(PartInfo.Id), IsDisp(PartInfo.Id), 0.0f);
	}
}

void GfFieldParts::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventPlayStart:
			This->bEvent = true;
			break;
		case GfEventType_EventPlayEnd:
			This->bEvent = false;
			break;
	}
}

void GfFieldParts::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpFadeOut:
		{
			UpdatePartsImmediate();

			break;
		}
		case GfEventType_MapJumpDestroy:
		{
			DisposeColiAnim();

			break;
		}
		case GfEventType_MapJumpAfterCreate:
		{
			ApplySaveData();

			if (fw::ModelObj* ModelObj = GfMapManager::GetModelObj())
			{
				if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
				{
					CreateColiAnim(SceneObj);
				}
			}

			ApplyDisp();

			break;
		}
	}
}

void GfFieldParts::Event_GameMapModel(GfObjHandle InObjHandle, bool bInCreate)
{
	if (not bInCreate)
	{
		DisposeColiAnim();
	}
}

void GfFieldParts::CreatePartInfos()
{
	This->PartInfos.Initialize(fw::Mem_Proc, FLD_LODList->GetRowCount());

	for (uint32 i = 0; i < FLD_LODList->GetRowCount(); ++i)
	{
		uint32 PartId = This->FirstPartId + i;
		uint16 LodId = This->PartLodIds[i];

		if (not This->ColiAnim.IsIdExist(LodId))
		{
			continue;
		}

		GfFieldPartInfo& PartInfo = This->PartInfos.Add();

		PartInfo.Id = PartId;
		PartInfo.LodId = LodId;
		PartInfo.FadeInDuration = FLD_LODList_LOD_fadeIN_TIME(PartId);
		PartInfo.FadeOutDuration = FLD_LODList_LOD_fadeOUT_TIME(PartId);

		for (uint32 j = 0; j < mm::CountOf(PartInfo.CondInfos); ++j)
		{
			GfFieldPartCondInfo& CondInfo = PartInfo.CondInfos[j];

			uint16 ScenarioMin = FLD_LODList_ScenarioFlagMin(PartId, j);
			uint16 ScenarioMax = FLD_LODList_ScenarioFlagMax(PartId, j);
			uint16 QuestId = FLD_LODList_QuestFlag(PartId, j);
			uint8 QuestMin = FLD_LODList_QuestFlagMin(PartId, j);
			uint8 QuestMax = FLD_LODList_QuestFlagMax(PartId, j);
			uint16 ConditionId = FLD_LODList_Condition(PartId, j);

			gmk::Util::InitGameCond(CondInfo.Condition, ConditionId);
			gmk::Util::InitScenarioCond(CondInfo.Scenario, ScenarioMin, ScenarioMax);
			gmk::Util::InitQuestCond(CondInfo.Quest, QuestId, QuestMin, QuestMax);
		}
	}
}

void GfFieldParts::DisposePartInfos()
{
	This->PartInfos.Finalize();
}

void GfFieldParts::CreateColiAnim(ml::SceneObjModel* InMapSceneObj)
{
	if (not InMapSceneObj)
	{
		return;
	}

	DisposeColiAnim();

	idcoli::Obj* IDColiObj = nullptr;

	if (fw::ColiObj* ColiObj = GfMapManager::GetColiObj())
	{
		IDColiObj = ColiObj->GetIDObj();
	}

	This->ColiAnim.Create(InMapSceneObj, IDColiObj);

	CreatePartInfos();

	This->ColiAnim.InitializeEffects();
}

void GfFieldParts::DisposeColiAnim()
{
	DisposePartInfos();

	This->ColiAnim.Dispose();
}

void GfFieldParts::SetDisp(uint32 InPartId, bool bInEnable, bool bInReset)
{
	GfDataFlags::Set(GfFlag1_MapPartDisp_Start, InPartId - This->FirstPartId, bInEnable);

	if (not This->ColiAnim.IsValid())
	{
		return;
	}

	float FadeDuration = 0.0f;

	if (GfFieldPartInfo* PartInfo = FindPartInfo(InPartId))
	{
		if (not This->bUpdatingParts)
		{
			PartInfo->MatchCondIndex = NO_INDEX;
		}

		if (not bInReset)
		{
			FadeDuration = bInEnable ? PartInfo->FadeInDuration : PartInfo->FadeOutDuration;
		}
	}

	This->ColiAnim.SetDisp(GetLodId(InPartId), bInEnable, FadeDuration);
}

bool GfFieldParts::SetAnim(uint32 InPartId, bool bInReverse, bool bInReset)
{
	GfDataFlags::Set(GfFlag1_MapPartAnimReverse_Start, InPartId - This->FirstPartId, bInReverse);

	if (not This->ColiAnim.IsValid())
	{
		return false;
	}

	if (not This->bUpdatingParts)
	{
		if (GfFieldPartInfo* PartInfo = FindPartInfo(InPartId))
		{
			PartInfo->MatchCondIndex = NO_INDEX;
		}
	}

	return This->ColiAnim.Play(GetLodId(InPartId), bInReverse, bInReset);
}

void GfFieldParts::SetPlaySpeed(uint32 InPartId, float InSpeed)
{
	if (not This->bUpdatingParts)
	{
		if (GfFieldPartInfo* PartInfo = FindPartInfo(InPartId))
		{
			PartInfo->MatchCondIndex = NO_INDEX;
		}
	}

	This->ColiAnim.SetPlaySpeed(GetLodId(InPartId), InSpeed);
}

void GfFieldParts::SetSwitch(uint32 InPartId, uint8 InSwitchId)
{
	if (ml::SceneObjModel* SceneObj = This->ColiAnim.GetMapSceneObj())
	{
		ml::SceneAccSeamParts ScenePartsAcc(SceneObj);
		uint32 ScenePartCount = ScenePartsAcc.GetPartCount();
		uint16 LodId = GetLodId(InPartId);

		for (uint32 i = 0; i < ScenePartCount; ++i)
		{
			ml::SceneAccSeamPart PartAcc = ScenePartsAcc.GetPart(i);

			if (PartAcc.GetId() == LodId)
			{
				PartAcc.SetActiveSwitchId(InSwitchId);
			}
		}
	}
}

bool GfFieldParts::IsDisp(uint32 InPartId)
{
	return GfDataFlags::Get(GfFlag1_MapPartDisp_Start, InPartId - This->FirstPartId);
}

bool GfFieldParts::IsInitDisp(uint32 InPartId)
{
	return FLD_LODList_Visible(InPartId);
}

bool GfFieldParts::IsAnimReverse(uint32 InPartId)
{
	return GfDataFlags::Get(GfFlag1_MapPartAnimReverse_Start, InPartId - This->FirstPartId);
}

bool GfFieldParts::IsInitAnimReverse(uint32 InPartId)
{
	return FLD_LODList_AnimReverse(InPartId);
}

bool GfFieldParts::IsPlayEnd(uint32 InPartId)
{
	return This->ColiAnim.IsPlayEnd(GetLodId(InPartId));
}

uint32 GfFieldParts::GetSwitch(uint32 InPartId)
{
	if (ml::SceneObjModel* SceneObj = This->ColiAnim.GetMapSceneObj())
	{
		ml::SceneAccSeamParts ScenePartsAcc(SceneObj);
		uint32 ScenePartCount = ScenePartsAcc.GetPartCount();
		uint16 LodId = GetLodId(InPartId);

		for (uint32 i = 0; i < ScenePartCount; ++i)
		{
			ml::SceneAccSeamPart PartAcc = ScenePartsAcc.GetPart(i);

			if (PartAcc.GetId() == LodId and PartAcc.IsSwitch())
			{
				return PartAcc.GetActiveSwitchId();
			}
		}
	}

	return NO_INDEX;
}

float GfFieldParts::GetPlayDuration(uint32 InPartId)
{
	return This->ColiAnim.GetPlayDuration(GetLodId(InPartId));
}

uint32 GfFieldParts::GetLodId(uint32 InPartId)
{
	return This->PartLodIds[InPartId - This->FirstPartId];
}

GfObjHandle GfFieldParts::FindPartObjHandle(uint32 InPartId)
{
	if (const GfFieldPartInfo* LiftPartInfo = FindPartInfo(InPartId))
	{
		for (GfObjHandle GameObjHandle : *GfGameObjManager::GetObjList(GfObjType_MapPart))
		{
			if (GfObjSetupMapPart* GameObjSetup = GfObjUtil::GetSetupMapPart(GameObjHandle))
			{
				if (GameObjSetup->LodId == LiftPartInfo->LodId)
				{
					return GameObjHandle;
				}
			}
		}
	}

	return GfObjHandle();
}

GfFieldPartInfo* GfFieldParts::FindPartInfo(uint32 InPartId)
{
	for (GfFieldPartInfo& PartInfo : This->PartInfos)
	{
		if (PartInfo.Id == InPartId)
		{
			return &PartInfo;
		}
	}

	return nullptr;
}

uint32 GfFieldParts::FindPartIdByLodId(uint16 InLodId)
{
	for (uint32 i = 0; i < This->PartCount; ++i)
	{
		if (This->PartLodIds[i] == InLodId)
		{
			return This->FirstPartId + i;
		}
	}

	return 0;
}

bool GfFieldParts::FindTransform(mm::Mat44& OutMatrix, uint32 InPartId)
{
	if (ml::SceneObjModel* SceneObj = This->ColiAnim.GetMapSceneObj())
	{
		ml::SceneAccSeamParts ScenePartsAcc(SceneObj);
		uint32 ScenePartCount = ScenePartsAcc.GetPartCount();
		uint16 LodId = GetLodId(InPartId);

		for (uint32 i = 0; i < ScenePartCount; ++i)
		{
			ml::SceneAccSeamPart PartAcc = ScenePartsAcc.GetPart(i);

			if (PartAcc.GetId() == LodId and PartAcc.IsMatrix())
			{
				PartAcc.GetMatrix(OutMatrix);

				return true;
			}
		}
	}

	return false;
}

ml::SceneObjModel* GfFieldParts::GetMapSceneObj()
{
	return This->ColiAnim.GetMapSceneObj();
}

bool GfFieldParts::IsValid()
{
	return This and This->ColiAnim.IsValid();
}

GfFieldParts::GfFieldParts()
{
	mm::Mem::Set<uint16>(PartLodIds, UINT16_MAX);

	FirstPartId = FLD_LODList->GetFirstRowId();
	PartCount = FLD_LODList->GetRowCount();

	for (uint32 i = 0; i < PartCount; ++i)
	{
		PartLodIds[i] = FLD_LODList_LODID(FirstPartId + i);
	}

	ApplyInitialState();
}

GfFieldParts::~GfFieldParts()
{
	DisposeColiAnim();
}
