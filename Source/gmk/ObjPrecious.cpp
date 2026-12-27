#include "ObjPrecious.h"

#include "ActiveList.h"
#include "Util.h"

#include "fw/EffectManager.h"
#include "fw/ParamList.h"

#include "gf/GfBdat_FLD_PreciousPopList.h"
#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfComTransform.h"
#include "gf/GfDataFlags.h"
#include "gf/GfDataMenu.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameUtil.h"
#include "gf/GfManager.h"
#include "gf/GfMenuObjFieldIcon.h"
#include "gf/GfObj.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupFieldObj.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPcCommon.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfQuestTarget.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfSmallComAddItem.h"
#include "gf/IGfObjListener.h"

gmk::ObjPrecious::ObjPrecious()
{
}

gmk::ObjPrecious::~ObjPrecious()
{
	gmk::ObjPrecious::Dispose();
}

void gmk::ObjPrecious::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	ItemId = FLD_PreciousPopList_itmID(InParams.Id, Sheet);

	uint16 PopConditionId = FLD_PreciousPopList_Condition(InParams.Id, Sheet);
	uint16 PopScenarioMin = FLD_PreciousPopList_ScenarioFlagMin(InParams.Id, Sheet);
	uint16 PopScenarioMax = FLD_PreciousPopList_ScenarioFlagMax(InParams.Id, Sheet);
	uint16 PopQuestId = FLD_PreciousPopList_QuestFlag(InParams.Id, Sheet);
	uint8 PopQuestMin = FLD_PreciousPopList_QuestFlagMin(InParams.Id, Sheet);
	uint8 PopQuestMax = FLD_PreciousPopList_QuestFlagMax(InParams.Id, Sheet);
	uint32 PopTimeMask = FLD_PreciousPopList_POP_TIME(InParams.Id, Sheet);
	uint8 PopWeatherMask = FLD_PreciousPopList_popWeather(InParams.Id, Sheet);
	float PopRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_PreciousEffectDistance);
	uint16 QuestId = FLD_PreciousPopList_QuestID(InParams.Id, Sheet);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);
	gmk::Util::InitDistCond(PopDistance, PopRadius);

	QuestHandle = GfQuestUtil::MakeHandle(QuestId);
}

void gmk::ObjPrecious::Dispose()
{
	DisposeIcon();
	DisposeEffect(false);
	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjPrecious::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (not GfGameManager::IsControlFree())
	{
		return;
	}

	if (EffectHandle)
	{
		if (not IsPopCondMatched())
		{
			DisposeGameObj(true);
			DisposeEffect(true);
			DisposeIcon();
		}
	}
	else
	{
		if (IsPopCondMatched())
		{
			CreateGameObj();
			CreateEffect();
			UpdateTransform();
		}
	}

	if (GameObjHandle and not IconCallContext)
	{
		CreateIcon();
	}

	UpdateIcon();

	if (EffectHandle and IsObtained())
	{
		DisposeGameObj(true);
		DisposeEffect(true);
		DisposeIcon();
	}
}

void gmk::ObjPrecious::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);
	}
}

void gmk::ObjPrecious::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjPrecious::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, bDisp);
	}
}

uint32 gmk::ObjPrecious::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjPrecious::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjPrecious::UpdateInActiveList(float InDeltaTime)
{
	if (gmk::Util::IsPlayerExist() and not IsObtained() and not gmk::Util::IsBattle() and GfGameManager::IsEnableFieldGetPrecious())
	{
		const GfPcGetItemParams* GetItemParams = GfManager::GetParamList(GfParamList_Access)->GetParam<GfPcGetItemParams>(GfParamAccess_ItemGet);
		mm::Vec3 Vector = GetPosition() - gmk::Util::GetPlayerPos();

		if (not mm::Math::IsWithin(Vector.Y, -GetItemParams->Lower, GetItemParams->Upper))
		{
			return;
		}

		if (mm::Vec3::LengthSqrXZ(Vector) > mm::Math::Sqr(GetItemParams->Radius))
		{
			return;
		}

		GfDataFlags::Set(GfFlag1_PreciousObtained_Start, Params.Id, true);
		GfSmallComAddItem::Create(ItemId, 1);
		GfPlayFactory::CreateMenuPrecious(ItemId);
	}
}

void gmk::ObjPrecious::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GfObjParamsFieldObj ObjParams;

	ObjParams.Id = GfDropItemId_Precious;

	GameObjHandle = GfObjFactory::CreateFieldObj(ObjParams);

	gmk::Util::BindGameObj(GameObjHandle, this);

	ApplyDisp();

	GmkActiveList<gmk::ObjPrecious>::Get().AddObj(this);
}

void gmk::ObjPrecious::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	GmkActiveList<gmk::ObjPrecious>::Get().RemoveObj(this);

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
	}
	else
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjPrecious::CreateEffect()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect(false);

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (void* BinEffectData = EffectManager.SearchBinData("cmn_202_000", nullptr))
	{
		fw::EffectParams EffectParams;

		EffectParams.bDisp = bDisp;
		EffectParams.Category = fw::EffectCategory_Field;

		EffectHandle = EffectManager.CreateEfb(BinEffectData, EffectParams);
	}
}

void gmk::ObjPrecious::DisposeEffect(bool bInFadeOut)
{
	if (EffectHandle)
	{
		if (bInFadeOut)
		{
			fw::EffectManager::Get().FadeOut(EffectHandle, 5);
		}
		else
		{
			fw::EffectManager::Get().Remove(EffectHandle);
		}

		EffectHandle = fw::EffectHandle();
	}
}

void gmk::ObjPrecious::UpdateTransform()
{
	if (not EffectHandle)
	{
		return;
	}

	float Range = GetScale().Y * 0.5f;
	mm::Vec3 Position;
	mm::Vec3 TestPosition = GetPosition();

	TestPosition.Y += Range * 0.5f;

	if (not gmk::Util::GetPositionYSnap(Position, TestPosition, Range))
	{
		Position = GetPosition();
	}

	Position.Y += FLD_wildcardData_valueF4(GfFieldWildcardId_PreciousEffectHeight);

	if (GameObjHandle)
	{
		GfObjSetupFieldObj* GameObjSetup = GfObjUtil::GetSetupFieldObj(GameObjHandle);

		GameObjSetup->Position = Position;
		GameObjSetup->Rotation = GetRotation();

		if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
		{
			if (GfComTransform* TransformComponent = GameObj->GetTransformComponent())
			{
				TransformComponent->SetPosition(Position);
				TransformComponent->SetRotation(mm::Quat::YawPitchRoll(GetRotation()));
			}
		}
	}

	fw::EffectManager::Get().SetMatrix(EffectHandle, mm::Mat44::YawPitchRollTranslation(GetRotation(), Position));
}

void gmk::ObjPrecious::CreateIcon()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeIcon();

	if (gmk::Util::IsValidGameObj(GameObjHandle))
	{
		uint32 IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconType(GameObjHandle, QuestHandle));

		if (IconId != NO_INDEX)
		{
			IconCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

			GfMenuFieldIconParams IconParams;

			IconParams.IconId = IconId;
			IconParams.Position = GetPosition();
			IconParams.Offset = GfDataMenu::GetMenuOffset(FLD_wildcardData_valueU2(GfFieldWildcardId_PreciousIconOffsetId));

			GfMenuObjFieldIcon::Open(IconCallContext, IconParams);
		}
	}
}

void gmk::ObjPrecious::DisposeIcon()
{
	if (IconCallContext)
	{
		GfMenuObjFieldIcon::Close(IconCallContext);

		mm::SafeRelease(IconCallContext);
	}
}

void gmk::ObjPrecious::UpdateIcon()
{
	if (GameObjHandle and IconCallContext)
	{
		GfMenuObjFieldIcon::Disp(IconCallContext, gmk::Util::IsGameObjRender(GameObjHandle));
	}
}

bool gmk::ObjPrecious::IsPopCondMatched() const
{
	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjPrecious::IsPopCondMatchedExceptDist() const
{
	if (IsObtained())
	{
		return false;
	}

	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidTimeCond(PopTime) and not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (gmk::Util::IsValidWeatherCond(PopWeather) and not gmk::Util::CheckWeatherCond(PopWeather))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjPrecious::IsObtained() const
{
	return GfDataFlags::Get(GfFlag1_PreciousObtained_Start, Params.Id);
}

uint32 gmk::ObjPrecious::GetItemId() const
{
	return ItemId;
}

GfQuestHandle gmk::ObjPrecious::GetQuestHandle() const
{
	return QuestHandle;
}
