#include "ObjLandmark.h"

#include "LandmarkManager.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_MSG_fld_landmark.h"
#include "gf/GfDataFlags.h"
#include "gf/GfFieldManager.h"
#include "gf/GfGameManager.h"
#include "gf/GfMenuObjLocationTelop.h"
#include "gf/GfSmallComAchievement.h"
#include "gf/GfSmallComAddDevelop.h"
#include "gf/GfSmallComAddExp.h"
#include "gf/GfSmallComAddSp.h"
#include "gf/GfSmallComFieldVoice.h"
#include "gf/GfSmallComQuestReach.h"

gmk::ObjLandmark::ObjLandmark()
{
}

gmk::ObjLandmark::~ObjLandmark()
{
	gmk::ObjLandmark::Dispose();
}

void gmk::ObjLandmark::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	NameTextId = Sheet->GetUInt16Check("MSGID", InParams.Id);
	Category = (gmk::LandmarkCategory)Sheet->GetUInt8Check("category", InParams.Id);
	bNoTelop = Sheet->GetFlagValue("flag", InParams.Id, "noTelop") != 0;

	if (NameTextId)
	{
		Name = fld_landmark_name(NameTextId);
	}

	uint16 PopConditionId = Sheet->GetUInt16Check("cndID", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
}

void gmk::ObjLandmark::Dispose()
{
	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjLandmark::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bool bNewActive = IsPopCondMatched();

	if (bActive != bNewActive)
	{
		if (bNewActive)
		{
			CreatePhantom();
		}
		else
		{
			DisposePhantom();
		}

		bActive = bNewActive;
	}

	if (Phantom.IsEnter() and GfGameManager::IsLandmarkUIOk())
	{
		BeginEvent();
	}
}

void gmk::ObjLandmark::IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo)
{
}

void gmk::ObjLandmark::IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo)
{
	EndEvent();
}

void gmk::ObjLandmark::CreatePhantom()
{
	if (CanCreateGameObj())
	{
		Phantom.Create(this, this, false);
	}
}

void gmk::ObjLandmark::DisposePhantom()
{
	Phantom.Dispose();

	EndEvent();
}

void gmk::ObjLandmark::BeginEvent()
{
	if (bEvent)
	{
		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	bEvent = true;

	bool bFound = IsFound();

	if (bFound)
	{
		GfSmallComQuestReach::CreateArriveLandmark(Params.Id);
	}
	else
	{
		GfSmallComAddExp::CreateInnExp(Sheet->GetUInt16Check("getEXP", Params.Id));
		GfSmallComAddSp::Create(Sheet->GetUInt16Check("getSP", Params.Id));

		uint32 ZoneId = 0;

		switch (Sheet->GetUInt8Check("developZone", Params.Id))
		{
			case 0:
				ZoneId = GfZoneId_Avaritia;
				break;
			case 1:
				ZoneId = GfZoneId_Gula;
				break;
			case 2:
				ZoneId = GfZoneId_Invidia;
				break;
			case 3:
				ZoneId = GfZoneId_Superbia;
				break;
			case 4:
				ZoneId = GfZoneId_Luxuria;
				break;
			case 5:
				ZoneId = GfZoneId_Liberalitas;
				break;
			case 6:
				ZoneId = GfZoneId_Acedia;
				break;
		}

		GfSmallComAddDevelop::Create(ZoneId, Sheet->GetUInt16Check("get_DPT", Params.Id));
		GfSmallComQuestReach::CreateDiscoverLandmark(Params.Id);
	}

	if (not bFound)
	{
		if (not bNoTelop)
		{
			GfMenuObjLocationTelop::Open(NameTextId, Category);
		}

		switch (Category)
		{
			case gmk::LandmarkCategory_Landmark:
			{
				if (not bNoTelop)
				{
					GfSmallComFieldVoice::CreateLandmark();
				}

				GfSmallComAchievement::CreateTotal(GfStatsId_DiscoverLandmark, 1);

				break;
			}
			case gmk::LandmarkCategory_Secret:
			{
				if (not bNoTelop)
				{
					GfSmallComFieldVoice::CreateUnexplored();
				}

				GfSmallComAchievement::CreateTotal(GfStatsId_DiscoverUnexplored, 1);

				break;
			}
			case gmk::LandmarkCategory_Area:
			{
				GfSmallComAchievement::CreateTotal(GfStatsId_DiscoverLocation, 1);

				break;
			}
		}
	}

	if (mm::OneOf(Category, gmk::LandmarkCategory_Landmark, gmk::LandmarkCategory_Secret))
	{
		if (uint32 MapJumpId = Sheet->GetUInt16Check("MAPJUMPID", Params.Id))
		{
			mm::Mat44 Matrix = GetMatrix(true);

			GfFieldManager::SetLandmarkPoint(MapJumpId, GetPosition(), mm::Math::ATan2(Matrix.F.X, Matrix.F.Z));
		}
	}

	gmk::LandmarkManager::AddLandmark(this);

	GfDataFlags::Set(GfFlag1_LandmarkFound_Start, Params.Id, true);
}

void gmk::ObjLandmark::EndEvent()
{
	if (not bEvent)
	{
		return;
	}

	bEvent = false;

	gmk::LandmarkManager::RemoveLandmark(this);
}

bool gmk::ObjLandmark::IsPopCondMatched() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjLandmark::IsFound() const
{
	return GfDataFlags::Get(GfFlag1_LandmarkFound_Start, Params.Id);
}

gmk::LandmarkCategory gmk::ObjLandmark::GetCategory() const
{
	return Category;
}

uint32 gmk::ObjLandmark::GetNameTextId() const
{
	return NameTextId;
}
