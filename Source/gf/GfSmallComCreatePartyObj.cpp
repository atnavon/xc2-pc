#include "GfSmallComCreatePartyObj.h"

#include "GfBdat_SYS_MapJumpEvList.h"
#include "GfBdat_SYS_MapJumpList.h"
#include "GfDataParty.h"
#include "GfEventManager.h"
#include "GfFieldGimmick.h"
#include "GfFieldManager.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

#include "bdat/Sheet.h"

#include "gmk/Form.h"

GfSmallComHandle GfSmallComCreatePartyObj::Create(const GfMapJumpParams& InMapJumpParams)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCreatePartyObj>(MM_TAG_ALLOC(GfMem_Program), InMapJumpParams));
}

GfSmallComHandle GfSmallComCreatePartyObj::Create(float InPartyHealth)
{
	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = GfGameManager::GetMapJumpId();
	MapJumpParams.PartyHealth = InPartyHealth;

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCreatePartyObj>(MM_TAG_ALLOC(GfMem_Program), MapJumpParams));
}

GfSmallComHandle GfSmallComCreatePartyObj::CreatePosition(const GfPartyPositionInfo& InPartyPositionInfo, float InPartyHealth)
{
	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = GfGameManager::GetMapJumpId();
	MapJumpParams.PartyPositionInfo = InPartyPositionInfo;
	MapJumpParams.PartyHealth = InPartyHealth;

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCreatePartyObj>(MM_TAG_ALLOC(GfMem_Program), MapJumpParams));
}

GfSmallComHandle GfSmallComCreatePartyObj::CreateSavePosition(float InPartyHealth)
{
	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = GfGameManager::GetMapJumpId();
	MapJumpParams.PartyHealth = InPartyHealth;
	MapJumpParams.bWithSaveData = true;

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCreatePartyObj>(MM_TAG_ALLOC(GfMem_Program), MapJumpParams));
}

GfSmallComCreatePartyObj::GfSmallComCreatePartyObj(const GfMapJumpParams& InMapJumpParams)
	: GfSmallCom(GfSmallComType_CreatePartyObj)
{
	MapJumpParams = InMapJumpParams;
}

bool GfSmallComCreatePartyObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameParty::RecalcHierarchy();

	GfPartyCreateParams CreateParams;

	CreateParams.LeaderHealth = MapJumpParams.PartyHealth;
	CreateParams.bPosition = false;

	GfGameParty::CreateParty(CreateParams);

	if (MapJumpParams.bWithSaveData)
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
			{
				GfObjSetupDriver* DriverObjSetup = GfObjUtil::GetSetupDriver(DriverObjHandle);

				DriverObjSetup->Position = GfDataParty::GetDriverSavedPosition(i);
				DriverObjSetup->Rotation = GfDataParty::GetDriverSavedRotation(i);
				DriverObjSetup->Rotation.X = mm::Math::DegToRad(DriverObjSetup->Rotation.X);
				DriverObjSetup->Rotation.Y = mm::Math::DegToRad(DriverObjSetup->Rotation.Y);
				DriverObjSetup->Rotation.Z = mm::Math::DegToRad(DriverObjSetup->Rotation.Z);
			}

			if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i))
			{
				GfObjSetupBlade* BladeObjSetup = GfObjUtil::GetSetupBlade(BladeObjHandle);

				BladeObjSetup->Position = GfDataParty::GetBladeSavedPosition(i);
				BladeObjSetup->Rotation = GfDataParty::GetBladeSavedRotation(i);
				BladeObjSetup->Rotation.X = mm::Math::DegToRad(BladeObjSetup->Rotation.X);
				BladeObjSetup->Rotation.Y = mm::Math::DegToRad(BladeObjSetup->Rotation.Y);
				BladeObjSetup->Rotation.Z = mm::Math::DegToRad(BladeObjSetup->Rotation.Z);
			}
		}
	}
	else if (MapJumpParams.PartyPositionInfo.Members[0].bValid)
	{
		GfGameParty::ApplyPartyMemberPosition(MapJumpParams.PartyPositionInfo);
	}
	else
	{
		gmk::Form GmkForm;
		gmk::FormParams GmkFormParams;

		if (MapJumpParams.MapJumpId)
		{
			GmkFormParams.bEvent = not SYS_MapJumpList->IsValidRowId(MapJumpParams.MapJumpId);

			uint32 MapId = GmkFormParams.bEvent ? SYS_MapJumpEvList_MapList(MapJumpParams.MapJumpId) : SYS_MapJumpList_MapList(MapJumpParams.MapJumpId);
			uint32 SetId = GfFieldGimmick::GetGmkSetId(MapId);

			if (SetId > 0)
			{
				GmkFormParams.Set = gmk::Manager::Get().FindSetById(SetId);
			}

			uint32 FormationId = GmkFormParams.bEvent ? SYS_MapJumpEvList_FormationId(MapJumpParams.MapJumpId) : SYS_MapJumpList_FormationId(MapJumpParams.MapJumpId);

			if (GmkFormParams.Set and FormationId)
			{
				GmkFormParams.FormPcIndex = FormationId - 1;

				GmkForm.Create(GmkFormParams);
			}
			else if (MapJumpParams.bLandmarkSpawn)
			{
				GmkForm.Create(GfFieldManager::GetLandmarkPosition(), GfFieldManager::GetLandmarkRotation());
			}
			else
			{
				GmkForm.Create(MapJumpParams.PartyPositionInfo.Members[0].Position, MapJumpParams.PartyPositionInfo.Members[0].Rotation);
			}

			if (GmkForm.GetSize() > 0)
			{
				GmkForm.Apply();
			}

			GmkForm.Dispose();
		}
	}

	GfEventManager::CallPartyChange();

	return true;
}
