#include "GfFieldTreasureBox.h"

#include "GfBdat_BTL_ChBtlRewardSet.h"
#include "GfBdat_FLD_SalvageItemSet.h"
#include "GfBdat_FLD_TboxPop.h"
#include "GfBdat_RSC_TboxList.h"
#include "GfComAsm.h"
#include "GfComBehaviorGmk.h"
#include "GfComTransform.h"
#include "GfGameUtil.h"
#include "GfMenuFieldSkill.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfQuestTaskUtil.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComQuestGimmick.h"
#include "IGfEvent.h"

#include "bdat/Sheet.h"

#include "fw/ReferenceFrame.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gmk/Binary.h"
#include "gmk/Obj.h"
#include "gmk/ObjBattleChallengeReward.h"
#include "gmk/ObjSalvageLocator.h"
#include "gmk/ObjTreasureBox.h"
#include "gmk/Util.h"

GfFieldTreasureBox::GfFieldTreasureBox()
{
}

GfFieldTreasureBox::~GfFieldTreasureBox()
{
}

void GfFieldTreasureBox::Start(GfObjHandle InObjHandle)
{
	End();

	ObjHandle = InObjHandle;

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
	{
		switch (GmkObj->GetType())
		{
			case gmk::Type_TreasureBox:
			{
				ResourceId = FLD_TboxPop_RSC_ID(GmkObj->GetId(), GmkObj->GetSheet());
				bDig = GmkObj->As<gmk::ObjTreasureBox>()->IsNeedDig();

				break;
			}
			case gmk::Type_SalvageLocator:
			{
				ResourceId = FLD_SalvageItemSet_RSC_ID(GmkObj->As<gmk::ObjSalvageLocator>()->GetItemSetId());

				break;
			}
			case gmk::Type_BattleChallengeReward:
			{
				ResourceId = GmkObj->As<gmk::ObjBattleChallengeReward>()->GetTreasureBoxResourceId();

				break;
			}
		}

		FieldSkillWaitDuration = RSC_TboxList_FS_starttime(ResourceId);
		OpenWaitDuration = RSC_TboxList_TBOX_open_starttime(ResourceId);
		UpdateFunc = &GfFieldTreasureBox::SeqWaitCheckFieldSkill;
	}
}

void GfFieldTreasureBox::End()
{
	DropItemEmitter.Dispose();

	UpdateFunc = nullptr;
	WaitElapsed = 0.0f;
	ResourceId = 0;
	bFieldSkillPass = false;
	bUIEnd = false;
	bDig = false;
	ObjHandle = GfObjHandle();
}

void GfFieldTreasureBox::Update(float InDeltaTime)
{
	UpdateFunc.TryInvoke(this, InDeltaTime);

	DropItemEmitter.Update(InDeltaTime);
}

void GfFieldTreasureBox::SeqWaitCheckFieldSkill(float InDeltaTime)
{
	WaitElapsed += InDeltaTime;

	if (WaitElapsed < FieldSkillWaitDuration)
	{
		return;
	}

	WaitElapsed = 0.0f;
	UpdateFunc = &GfFieldTreasureBox::SeqCheckFieldSkill;
}

void GfFieldTreasureBox::SeqCheckFieldSkill(float InDeltaTime)
{
	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle);

	if (not GmkObj)
	{
		End();

		return;
	}

	if (GmkObj->GetType() == gmk::Type_TreasureBox)
	{
		if (uint32 FieldSkillSettingId = bDig ? FLD_TboxPop_FSID2(GmkObj->GetId(), GmkObj->GetSheet()) : FLD_TboxPop_FSID(GmkObj->GetId(), GmkObj->GetSheet()))
		{
			bFieldSkillPass = GfGameUtil::EvalFieldSkillSum(FieldSkillSettingId);
		}
		else
		{
			bFieldSkillPass = true;
		}
	}
	else
	{
		bFieldSkillPass = true;
	}

	if (bFieldSkillPass)
	{
		switch (GmkObj->GetType())
		{
			case gmk::Type_TreasureBox:
			{
				GmkObj->As<gmk::ObjTreasureBox>()->SuccessToAccess();
				GmkObj->As<gmk::ObjTreasureBox>()->SetTargetable(false);

				if (not bDig)
				{
					GfSmallComAchievement::CreateTotal(GfStatsId_Box, 1);
				}

				break;
			}
			case gmk::Type_SalvageLocator:
			{
				GmkObj->As<gmk::ObjSalvageLocator>()->SetTargetable(false);

				GfSmallComAchievement::CreateTotal(GfStatsId_Box, 1);

				break;
			}
			case gmk::Type_BattleChallengeReward:
			{
				GmkObj->As<gmk::ObjBattleChallengeReward>()->SetTargetable(false);

				GfSmallComAchievement::CreateTotal(GfStatsId_Box, 1);

				break;
			}
		}
	}

	WaitElapsed = 0.0f;
	UpdateFunc = &GfFieldTreasureBox::SeqWaitUIEnd;
}

void GfFieldTreasureBox::SeqWaitUIEnd(float InDeltaTime)
{
	if (GfMenuFieldSkill::IsRunning())
	{
		return;
	}

	bUIEnd = true;

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle))
	{
		if (GfQuestTaskUtil::GetGimmickTaskEndCheck(gmk::Type_TreasureBox, GmkObj->GetId()) == 2)
		{
			GfSmallComQuestGimmick::Create(gmk::Type_TreasureBox, GmkObj->GetId());
		}
	}

	WaitElapsed = 0.0f;

	if (bFieldSkillPass)
	{
		UpdateFunc = &GfFieldTreasureBox::SeqWaitOpen;
	}
	else
	{
		UpdateFunc = nullptr;
	}
}

void GfFieldTreasureBox::SeqWaitOpen(float InDeltaTime)
{
	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle);

	if (not GmkObj)
	{
		End();

		return;
	}

	WaitElapsed += InDeltaTime;

	if (WaitElapsed < OpenWaitDuration)
	{
		return;
	}

	if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
		{
			AsmComponent->ExecCommand(bDig ? "C_excavation" : "C_open");

			fw::SoundManager::Get().PlaySe("se006", nullptr, 1.0f, fw::SoundCategory_None);

			if (bDig)
			{
				GfObjAcc ObjAcc(ObjHandle);

				ObjAcc.SetAlphaNormal(1.0f);

				if (GfComBehaviorGmk* BehaviorComponent = Obj->GetBehaviorGmkComponent())
				{
					BehaviorComponent->SetActivateCollision(true);
				}
			}
		}

		if (GfComBehaviorGmk* BehaviorComponent = Obj->GetBehaviorGmkComponent())
		{
			BehaviorComponent->DisposeMenuObj();
		}
	}

	if (bDig)
	{
		UpdateFunc = &GfFieldTreasureBox::SeqWaitDigEnd;
	}
	else
	{
		GfComTransform* TransformComponent = GfObjUtil::GetObj(ObjHandle)->GetTransformComponent();
		const mm::Mat44& WorldMatrix = TransformComponent->GetFrame()->GetWorldMatrix();
		GfFieldObjEmitterParams EmitterParams;

		EmitterParams.Position = mm::Mat44::GetTranslation(WorldMatrix);
		EmitterParams.Rotation = mm::Math::ATan2(WorldMatrix.F.X, WorldMatrix.F.Z);

		switch (GmkObj->GetType())
		{
			case gmk::Type_TreasureBox:
			{
				gmk::ObjTreasureBox* GmkTreasureBoxObj = GmkObj->As<gmk::ObjTreasureBox>();

				switch (GmkTreasureBoxObj->GetBinData().DropEmitType)
				{
					case gmk::bin::DropEmitType_360:
						EmitterParams.Angle = MM_PI;
						break;
					case gmk::bin::DropEmitType_180:
						EmitterParams.Angle = MM_HALF_PI;
						break;
				}

				EmitterParams.ItemSetSheet = GmkObj->GetSheet();
				EmitterParams.ItemSetId = GmkObj->GetId();

				if (GmkTreasureBoxObj->IsRemoveAfterOpen())
				{
					GmkTreasureBoxObj->SetRemove(5.0f);
				}

				break;
			}
			case gmk::Type_SalvageLocator:
			{
				gmk::ObjSalvageLocator* GmkSalvageLocatorObj = GmkObj->As<gmk::ObjSalvageLocator>();

				EmitterParams.Angle = MM_HALF_PI;
				EmitterParams.ItemSetSheet = FLD_SalvageItemSet;
				EmitterParams.ItemSetId = GmkSalvageLocatorObj->GetItemSetId();

				GmkSalvageLocatorObj->DepopTreasure(5.0f);

				break;
			}
			case gmk::Type_BattleChallengeReward:
			{
				EmitterParams.Angle = MM_HALF_PI;
				EmitterParams.ItemSetSheet = BTL_ChBtlRewardSet;
				EmitterParams.ItemSetId = GmkObj->As<gmk::ObjBattleChallengeReward>()->GetRewardSetId();
				EmitterParams.bBattleChallenge = true;

				break;
			}
		}

		EmitterParams.Position.Y += RSC_TboxList_baseHeight(ResourceId);
		EmitterParams.Distance = RSC_TboxList_box_distance(ResourceId);
		EmitterParams.InitWaitTime = RSC_TboxList_initWaitTime(ResourceId);
		EmitterParams.InitWaitTimeRand = RSC_TboxList_initWaitTimeRand(ResourceId);

		DropItemEmitter.Create(EmitterParams);

		if (GfQuestTaskUtil::GetGimmickTaskEndCheck(gmk::Type_TreasureBox, GmkObj->GetId()) == 0)
		{
			GfSmallComQuestGimmick::Create(gmk::Type_TreasureBox, GmkObj->GetId());
		}

		UpdateFunc = &GfFieldTreasureBox::SeqWaitDropBegin;
	}
}

void GfFieldTreasureBox::SeqWaitDropBegin(float InDeltaTime)
{
	if (not DropItemEmitter.IsEnd())
	{
		return;
	}

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle))
	{
		if (GfQuestTaskUtil::GetGimmickTaskEndCheck(gmk::Type_TreasureBox, GmkObj->GetId()) == 1)
		{
			GfSmallComQuestGimmick::Create(gmk::Type_TreasureBox, GmkObj->GetId());
		}
	}

	UpdateFunc = nullptr;
}

void GfFieldTreasureBox::SeqWaitDigEnd(float InDeltaTime)
{
	GfObj* Obj = GfObjUtil::GetObj(ObjHandle);

	if (not Obj)
	{
		End();

		return;
	}

	if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
	{
		if (const char* AsmState = AsmComponent->GetState())
		{
			if (not mm::String::Equals(AsmState, "S_open_00"))
			{
				return;
			}
		}
	}

	gmk::ObjTreasureBox* GmkTreasureBoxObj = gmk::Util::GetBoundGameObj(ObjHandle)->As<gmk::ObjTreasureBox>();

	if (not GmkTreasureBoxObj)
	{
		End();

		return;
	}

	GmkTreasureBoxObj->SetTargetable(true);

	if (GfComBehaviorGmk* BehaviorComponent = Obj->GetBehaviorGmkComponent())
	{
		BehaviorComponent->CreateMenuObj();
	}

	UpdateFunc = nullptr;
}

void GfFieldTreasureBox::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpStart)
	{
		End();
	}
}

bool GfFieldTreasureBox::IsEnd() const
{
	return not UpdateFunc;
}

bool GfFieldTreasureBox::IsSkillPass() const
{
	return bFieldSkillPass;
}

bool GfFieldTreasureBox::IsUIEnd() const
{
	return bUIEnd;
}

bool GfFieldTreasureBox::IsDropItemsEmitted() const
{
	return DropItemEmitter.IsEnd();
}
