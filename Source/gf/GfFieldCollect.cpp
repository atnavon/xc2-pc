#include "GfFieldCollect.h"

#include "GfBdat_FLD_CollectionPopList.h"
#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_FieldSkillRandom.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfComBehaviorGmk.h"
#include "GfComTransform.h"
#include "GfDataBlade.h"
#include "GfDataObjAcc.h"
#include "GfFieldObjEmitter.h"
#include "GfMenuFieldSkill.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfQuestTaskUtil.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComQuestGimmick.h"
#include "IGfEvent.h"

#include "fw/ReferenceFrame.h"

#include "gmk/Binary.h"
#include "gmk/ObjCollection.h"
#include "gmk/Util.h"

GfFieldCollect::GfFieldCollect()
{
	UpdateFunc = &GfFieldCollect::SeqEnd;
}

GfFieldCollect::~GfFieldCollect()
{
	End();
}

void GfFieldCollect::Start(GfObjHandle InObjHandle)
{
	End();

	ObjHandle = InObjHandle;
	UpdateFunc = &GfFieldCollect::SeqWaitDo;
	bUIEnd = false;
	WaitElapsed = 0.0f;
	WaitDuration = FLD_wildcardData_valueF4(GfFieldWildcardId_CollectWait);
}

void GfFieldCollect::End()
{
	for (uint32 i = 0; i < DropItemEmitters.GetSize(); ++i)
	{
		DropItemEmitters[i].Dispose();
	}

	DropItemEmitters.Clear();

	ObjHandle = GfObjHandle();
	UpdateFunc = &GfFieldCollect::SeqEnd;
}

void GfFieldCollect::Update(float InDeltaTime)
{
	for (uint32 i = 0; i < DropItemEmitters.GetSize(); ++i)
	{
		DropItemEmitters[i].Update(InDeltaTime);
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void GfFieldCollect::SeqWaitDo(float InDeltaTime)
{
	WaitElapsed += InDeltaTime;

	if (WaitElapsed < WaitDuration)
	{
		return;
	}

	UpdateFunc = &GfFieldCollect::SeqWaitUIEnd;

	if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
	{
		if (GfComBehaviorGmk* BehaviorComponent = Obj->GetBehaviorGmkComponent())
		{
			BehaviorComponent->DisposeMenuObj();
		}
	}

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle))
	{
		FieldSkillId = FLD_CollectionPopList_FSID(GmkObj->GetId(), GmkObj->GetSheet());

		uint16 RandomId = FLD_FieldSkillList_RandomID(FieldSkillId);
		uint8 LevelChances[FLD_FieldSkillRandom_LevelChance_COUNT];

		for (uint32 i = 0; i < FLD_FieldSkillRandom_LevelChance_COUNT; ++i)
		{
			LevelChances[i] = FLD_FieldSkillRandom_LevelChance(RandomId, i);
		}

		CollectBladeIds.Clear();

		GfBladeIdList BladeIds;

		GfDataBlade::GetListForFieldSkill(BladeIds);

		for (uint32 BladeId : BladeIds)
		{
			if (CollectBladeIds.IsFull())
			{
				break;
			}

			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

			for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
			{
				if (BladeDataAcc.GetBladeFieldSkillId(i) == FieldSkillId)
				{
					if (uint8 SkillLevel = BladeDataAcc.GetBladeFieldSkillLevel(i))
					{
						uint8 LevelChance = LevelChances[mm::Math::Min(SkillLevel, FLD_FieldSkillRandom_LevelChance_COUNT) - 1];

						if (LevelChance > mm::ThreadRand::IntExc(100))
						{
							CollectBladeIds.Add(BladeId);
						}
					}

					break;
				}
			}
		}
	}

	if (not CollectBladeIds.IsEmpty())
	{
		GfMenuFieldSkillParams FieldSkillParams;

		for (uint16 BladeId : CollectBladeIds)
		{
			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

			for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
			{
				if (BladeDataAcc.GetBladeFieldSkillId(i) == FieldSkillId)
				{
					GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = FieldSkillParams.BladeSkills.Add();

					BladeSkillInfo.BladeId = BladeId;
					BladeSkillInfo.FieldSkillId = FieldSkillId;
					BladeSkillInfo.FieldSkillLevel = BladeDataAcc.GetBladeFieldSkillLevel(i);

					break;
				}
			}
		}

		GfMenuFieldSkill::Start(FieldSkillParams);
	}
}

void GfFieldCollect::SeqWaitUIEnd(float InDeltaTime)
{
	if (GfMenuFieldSkill::IsRunning())
	{
		return;
	}

	bUIEnd = true;

	GfSmallComAchievement::CreateTotal(GfStatsId_CollectGetTotal, 1);
	GfSmallComAchievement::Create(GfStatsId_CollectGet, 1);

	WaitElapsed = 0.0f;
	UpdateFunc = &GfFieldCollect::SeqDo;
}

void GfFieldCollect::SeqDo(float InDeltaTime)
{
	UpdateFunc = &GfFieldCollect::SeqWaitDrop;

	GfFieldObjEmitterParams EmitterParams;

	if (gmk::ObjCollection* GmkCollectionObj = gmk::Util::GetBoundGameObj(ObjHandle)->As<gmk::ObjCollection>())
	{
		GfComTransform* TransformComponent = GfObjUtil::GetObj(ObjHandle)->GetTransformComponent();
		const mm::Mat44& WorldMatrix = TransformComponent->GetFrame()->GetWorldMatrix();

		EmitterParams.Position = mm::Mat44::GetTranslation(WorldMatrix);
		EmitterParams.Rotation = mm::Math::ATan2(WorldMatrix.F.X, WorldMatrix.F.Z);

		EmitterParams.Position.Y += GmkCollectionObj->GetBinData().EmitHeightOffset;

		switch (GmkCollectionObj->GetBinData().DropEmitType)
		{
			case gmk::bin::DropEmitType_360:
				EmitterParams.Angle = MM_PI;
				break;
			case gmk::bin::DropEmitType_180:
				EmitterParams.Angle = MM_HALF_PI;
				break;
		}

		EmitterParams.ItemSetSheet = GmkCollectionObj->GetSheet();
		EmitterParams.ItemSetId = GmkCollectionObj->GetId();
		EmitterParams.InitWaitTime = FLD_CollectionPopList_initWaitTime(GmkCollectionObj->GetId(), GmkCollectionObj->GetSheet());
		EmitterParams.InitWaitTimeRand = FLD_CollectionPopList_initWaitTimeRand(GmkCollectionObj->GetId(), GmkCollectionObj->GetSheet());
	}

	DropItemEmitters.Add().Create(EmitterParams);

	float BladeCollectDelay = FLD_wildcardData_valueF4(GfFieldWildcardId_CollectBladeDelay);
	float BladeCollectDistance = FLD_wildcardData_valueF4(GfFieldWildcardId_CollectBladeDistance);

	for (uint32 i = 0; i < CollectBladeIds.GetSize(); ++i)
	{
		EmitterParams.BeginDropTime += BladeCollectDelay;
		EmitterParams.Distance = BladeCollectDistance * (i + 1);

		DropItemEmitters.Add().Create(EmitterParams);
	}
}

void GfFieldCollect::SeqWaitDrop(float InDeltaTime)
{
	if (not IsDropItemsEmitted())
	{
		return;
	}

	gmk::ObjCollection* GmkCollectionObj = gmk::Util::GetBoundGameObj(ObjHandle)->As<gmk::ObjCollection>();

	if (GmkCollectionObj)
	{
		GmkCollectionObj->DisposeEffect(true);
	}

	if (GfQuestTaskUtil::GetGimmickTaskEndCheck(gmk::Type_Collection, GmkCollectionObj->GetId()) == 1)
	{
		GfSmallComQuestGimmick::Create(gmk::Type_Collection, GmkCollectionObj->GetId());
	}

	UpdateFunc = &GfFieldCollect::SeqEnd;
}

void GfFieldCollect::SeqEnd(float InDeltaTime)
{
}

void GfFieldCollect::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpStart)
	{
		End();
	}
}

bool GfFieldCollect::IsUIEnd() const
{
	return bUIEnd;
}

bool GfFieldCollect::IsDropItemsEmitted() const
{
	for (uint32 i = 0; i < DropItemEmitters.GetSize(); ++i)
	{
		if (not DropItemEmitters[i].IsEnd())
		{
			return false;
		}
	}

	return true;
}
