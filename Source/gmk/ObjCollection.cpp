#include "ObjCollection.h"

#include "Util.h"

#include "fw/EffectManager.h"

#include "gf/GfBdat_FLD_CollectionPopList.h"
#include "gf/GfBdat_FLD_maplist.h"
#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfComBehaviorGmk.h"
#include "gf/GfDataFlags.h"
#include "gf/GfGameManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"

gmk::ObjCollection::ObjCollection()
{
}

gmk::ObjCollection::~ObjCollection()
{
	gmk::ObjCollection::Dispose();
}

void gmk::ObjCollection::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();
	uint32 MapId = GfGameManager::GetMapId();

	RepopTime = FLD_maplist_m_repoptime(MapId) * 60.0f;
	NameRadius = FLD_CollectionPopList_nameRadius(InParams.Id, Sheet);

	uint16 PopConditionId = FLD_CollectionPopList_Condition(InParams.Id, Sheet);
	uint32 PopTimeMask = FLD_CollectionPopList_POP_TIME(InParams.Id, Sheet);
	uint8 PopWeatherMask = FLD_CollectionPopList_popWeather(InParams.Id, Sheet);
	float PopRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_EffectDistance);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);
	gmk::Util::InitDistCond(PopDistance, PopRadius);

	SetTargetable(not GfGameManager::IsMapJumpWithSaveData() or not IsWaitRepop());
}

void gmk::ObjCollection::Dispose()
{
	DisposeEffect(false);
	DisposeGameObj();

	gmk::Obj::Dispose();
}

void gmk::ObjCollection::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjCollection::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	SetTargetable(false);
}

void gmk::ObjCollection::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjCollection::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, bDisp);
	}
}

uint32 gmk::ObjCollection::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjCollection::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjCollection::SeqUpdatePopDepop(float InDeltaTime)
{
	if (CanPopGameObj())
	{
		CreateGameObj();
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObj();
	}

	if (GameObjHandle)
	{
		if (not EffectHandle)
		{
			CreateEffect();
		}
	}
	else
	{
		if (EffectHandle)
		{
			DisposeEffect(true);
		}
	}
}

void gmk::ObjCollection::SeqUpdateRepop(float InDeltaTime)
{
	RepopRemaining -= InDeltaTime;

	if (RepopRemaining <= 0.0f)
	{
		SetTargetable(true);
	}
}

void gmk::ObjCollection::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkCollection(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);

	ApplyDisp();

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();

	SetTargetable(not IsWaitRepop());
}

void gmk::ObjCollection::DisposeGameObj()
{
	if (GameObjHandle)
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjCollection::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not IsPopCondMatched())
	{
		return false;
	}

	return true;
}

bool gmk::ObjCollection::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not IsPopCondMatched())
	{
		return true;
	}

	return false;
}

bool gmk::ObjCollection::IsPopCondMatched() const
{
	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (gmk::Util::IsValidDistCond(PopDistance) and not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjCollection::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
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

	return true;
}

void gmk::ObjCollection::CreateEffect()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect(false);

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (void* BinEffectData = EffectManager.SearchBinData("cmn_200_000", nullptr))
	{
		float Range = GetScale().Y * 0.5f;
		mm::Vec3 Position;
		mm::Vec3 TestPosition = GetPosition();

		TestPosition.Y += Range * 0.5f;

		if (not gmk::Util::GetPositionYSnap(Position, TestPosition, Range))
		{
			Position = GetPosition();
		}

		Position.Y += FLD_wildcardData_valueF4(GfFieldWildcardId_CollectEffectHeight);

		fw::EffectParams EffectParams;

		EffectParams.Matrix = mm::Mat44::YawPitchRollTranslation(GetRotation(), Position);
		EffectParams.bDisp = bDisp;
		EffectParams.Category = fw::EffectCategory_Field;

		EffectHandle = EffectManager.CreateEfb(BinEffectData, EffectParams);
	}
}

void gmk::ObjCollection::DisposeEffect(bool bInFadeOut)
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

void gmk::ObjCollection::SetTargetable(bool bInEnable)
{
	GfDataFlags::Set(GfFlag1_CollectionRepop_Start, Params.Id, not bInEnable);

	if (GameObjHandle)
	{
		gmk::Util::SetGameObjAccess(GameObjHandle, bInEnable);

		if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
		{
			if (GfComBehaviorGmk* BehaviorComponent = GameObj->GetBehaviorGmkComponent())
			{
				BehaviorComponent->CreateMenuObj();
			}
		}
	}

	if (bInEnable)
	{
		RepopRemaining = 0.0f;
		UpdateFunc = &gmk::ObjCollection::SeqUpdatePopDepop;
	}
	else
	{
		if (RepopRemaining == 0.0f)
		{
			RepopRemaining = RepopTime;
		}

		UpdateFunc = &gmk::ObjCollection::SeqUpdateRepop;
	}
}

float gmk::ObjCollection::GetNameRadius() const
{
	return NameRadius;
}

bool gmk::ObjCollection::IsWaitRepop() const
{
	return GfDataFlags::Get(GfFlag1_CollectionRepop_Start, Params.Id);
}
