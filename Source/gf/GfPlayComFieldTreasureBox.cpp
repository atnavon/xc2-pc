#include "GfPlayComFieldTreasureBox.h"

#include "GfComAsm.h"
#include "GfFieldTreasureBox.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfQuestUtil.h"
#include "GfSmallComFieldVoice.h"

#include "gmk/ObjTreasureBox.h"
#include "gmk/Util.h"

GfPlayComFieldTreasureBox* GfPlayComFieldTreasureBox::Create(GfObjHandle InObjHandle)
{
	return mm::New<GfPlayComFieldTreasureBox>(MM_TAG_ALLOC(GfMem_Program), InObjHandle);
}

GfPlayComFieldTreasureBox::GfPlayComFieldTreasureBox(GfObjHandle InObjHandle)
	: GfPlayCom(GfPlayComType_FieldTreasureBox, false)
{
	ObjHandle = InObjHandle;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();
	QuestHandle = GfQuestUtil::GetCurrentTreasureBoxWithEvent(InObjHandle);

	if (gmk::ObjTreasureBox* TreasureBoxObj = gmk::Util::GetBoundGameObj(InObjHandle)->TryAs<gmk::ObjTreasureBox>())
	{
		if (TreasureBoxObj->IsDig() and TreasureBoxObj->GetProgress() == gmk::TreasureBoxProgress_Closed)
		{
			QuestHandle = GfQuestHandle();
		}
	}
}

void GfPlayComFieldTreasureBox::Start()
{
	GfFieldTreasureBox::Get().Start(ObjHandle);
	GfSmallComFieldVoice::CreateTreasureBox();
}

void GfPlayComFieldTreasureBox::End()
{
	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);
}

bool GfPlayComFieldTreasureBox::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (State == 0)
	{
		if (IsOpenFinish())
		{
			if (not GfFieldTreasureBox::Get().IsSkillPass())
			{
				return true;
			}

			if (QuestHandle)
			{
				State = 1;
			}
			else
			{
				State = 2;
			}
		}
	}
	else if (State == 1)
	{
		Elapsed += InUpdateInfo.ElapsedGameTime;

		if (Elapsed >= 15.0f)
		{
			return true;
		}

		if (GfQuestUtil::IsComplete(QuestHandle))
		{
			return true;
		}
	}
	else if (State == 2)
	{
		Elapsed += InUpdateInfo.ElapsedGameTime;

		if (Elapsed >= 5.0f)
		{
			return true;
		}

		if (GfFieldTreasureBox::Get().IsDropItemsEmitted())
		{
			return true;
		}
	}

	return false;
}

bool GfPlayComFieldTreasureBox::IsOpenFinish() const
{
	if (GfFieldTreasureBox::Get().IsEnd())
	{
		return true;
	}

	if (not GfFieldTreasureBox::Get().IsUIEnd())
	{
		return false;
	}

	if (GfObj* ControlMoverObj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
	{
		if (GfComAsm* AsmComponent = ControlMoverObj->GetAsmComponent())
		{
			return mm::String::Equals(AsmComponent->GetState(), "S_idle");
		}
	}

	return false;
}
