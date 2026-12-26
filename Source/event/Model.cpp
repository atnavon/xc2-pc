#include "Model.h"

#include "Extend.h"
#include "ResourceManager.h"

#include "gf/GfAssetCommon.h"
#include "gf/GfAssetSetupEventObj.h"
#include "gf/GfBdat_CHR_EnArrange.h"
#include "gf/GfBdat_CHR_EnParam.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfEventModelBlade.h"
#include "gf/GfEventModelDriver.h"
#include "gf/GfEventModelEnemy.h"
#include "gf/GfEventModelEventObj.h"
#include "gf/GfEventModelNpc.h"
#include "gf/GfEventModelWeapon.h"
#include "gf/GfGameEvent.h"
#include "gf/GfObjSetupBlade.h"
#include "gf/GfObjSetupDriver.h"
#include "gf/GfObjSetupEnemy.h"
#include "gf/GfObjSetupEventObj.h"
#include "gf/GfObjSetupNpc.h"
#include "gf/GfObjSetupWeapon.h"

#include "ml/DrMdoStreamObj.h"
#include "ml/SceneAccSystem.h"

event::Model::Model()
{
	Type = event::ModelType_Ghost;
	Flags.Set(event::ModelFlag_Ghost);
}

event::Model::Model(const char* InPath, bool bInCutscene, uint32 InViewIndex)
{
	Type = event::ModelType_Model;
	ViewIndex = InViewIndex;
	Path = InPath;

	if (bInCutscene)
	{
		Flags.Set(event::ModelFlag_Cutscene);
	}

	FileInfo.ModelPath = event::Extend::Mdo(InPath);
	Flags.Set(event::ModelFlag_LoadingModel);

	event::ResourceManager::Get().Load(FileInfo.ModelPath, this, false);

	FileInfo.ArchivePath = event::Extend::Arc(InPath);
	Flags.Set(event::ModelFlag_LoadingArchive);

	event::ResourceManager::Get().Load(FileInfo.ArchivePath, this, false);

	ml::SceneAccSystem SystemAcc;

	StreamObj = SystemAcc.CreateStreamObj(InPath);
	StreamObj->SetReadType(ml::DrMdoStreamReadType_Mid);
}

event::Model::Model(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex)
{
	Type = event::ModelType_Stream;
	ViewIndex = InViewIndex;
	Path = InPath;
	FileInfo = InFileInfo;

	if (bInCutscene)
	{
		Flags.Set(event::ModelFlag_Cutscene);
	}

	SetupModel(FileInfo);
}

event::Model::Model(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex)
{
	Type = event::ModelType_GameObj;
	ViewIndex = InViewIndex;
	GameObjType = InGameObjType;
	GameObjId = InGameObjId;
	GameObjParams = InGameObjParams;

	if (bInCutscene)
	{
		Flags.Set(event::ModelFlag_Cutscene);
	}

	SetupModel(InGameObjType, InGameObjId, InGameObjParams);
}

event::Model::~Model()
{
	mm::Release(GameModel);
	mm::Release(StreamObj);
}

void event::Model::IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams)
{
	if (mm::String::Equals(InParams.Path, FileInfo.ModelPath))
	{
		if (InParams.bSuccess)
		{
			FileInfo.ModelData = InParams.Data;
			FileInfo.ModelSize = InParams.Size;
		}

		Flags.Clear(event::ModelFlag_LoadingModel);
	}
	else if (mm::String::Equals(InParams.Path, FileInfo.ArchivePath))
	{
		FileInfo.ArchiveData = InParams.Data;
		FileInfo.ArchiveSize = InParams.Size;

		Flags.Clear(event::ModelFlag_LoadingArchive);
	}

	if (not IsLoading())
	{
		if (FileInfo.ModelData)
		{
			SetupModel(FileInfo);
		}
	}
}

void event::Model::Update()
{
	if (GameModel)
	{
		if (GameModelBusyFrameCounter >= 0)
		{
			--GameModelBusyFrameCounter;
		}

		if (GameModel->IsBusy())
		{
			GameModelBusyFrameCounter = 2;
		}
	}
}

void event::Model::SetReuseIndex(int32 InIndex, bool bInEnable)
{
	if (InIndex == NO_INDEX)
	{
		if (bInEnable)
		{
			ReuseBitmap = 0x7FFFFFFF;
		}
		else
		{
			ReuseBitmap = 0;
		}
	}
	else
	{
		mm::Bit::Set(ReuseBitmap, InIndex, bInEnable);
	}
}

void event::Model::SetupModel(const event::ModelFileInfo& InFileInfo)
{
	GfAssetSetupEventObj AssetSetup;

	AssetSetup.AddResourceRef(GfAssetFileIndex_Obj_Model, InFileInfo.ModelPath, InFileInfo.ModelData, InFileInfo.ModelSize);

	if (InFileInfo.ArchiveData)
	{
		AssetSetup.AddResourceRef(GfAssetFileIndex_Obj_Archive, InFileInfo.ArchivePath, InFileInfo.ArchiveData, InFileInfo.ArchiveSize);
	}

	GfObjParamsEventObj ObjParams;

	ObjParams.Use = IsCutscene() ? GfObjUse_EventCutscene : GfObjUse_Event;
	ObjParams.ViewIndex = ViewIndex;
	ObjParams.bFadeIn = false;
	ObjParams.AssetSetup = &AssetSetup;

	GameModel = GfGameEvent::CreateEventObj(ObjParams);
	GameModelBusyFrameCounter = 2;
	GameObjHandle = GameModel->GetObjHandle();
}

void event::Model::SetupModel(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams)
{
	switch (InGameObjType)
	{
		case event::ModelGameObjType_Driver:
		{
			GfObjParamsDriver ObjParams;

			ObjParams.Use = IsCutscene() ? GfObjUse_EventCutscene : GfObjUse_Event;
			ObjParams.Layer = GfObjLayer_Event1;
			ObjParams.ViewIndex = ViewIndex;
			ObjParams.Id = InGameObjId;
			ObjParams.BladeId = InGameObjParams.BladeId;
			ObjParams.bFadeIn = false;
			ObjParams.bModelCameraFade = false;

			GameModel = GfGameEvent::CreateDriver(ObjParams);
			GameModelBusyFrameCounter = 2;
			GameObjHandle = GameModel->GetObjHandle();

			break;
		}
		case event::ModelGameObjType_Blade:
		{
			GfObjParamsBlade ObjParams;

			ObjParams.Use = IsCutscene() ? GfObjUse_EventCutscene : GfObjUse_Event;
			ObjParams.Layer = GfObjLayer_Event1;
			ObjParams.ViewIndex = ViewIndex;
			ObjParams.Id = InGameObjId;
			ObjParams.Scale = GfDataBlade::GetScale(InGameObjId);
			ObjParams.bFadeIn = false;
			ObjParams.bModelCameraFade = false;
			ObjParams.bUseHood = (InGameObjId == GfBladeId_Homura) and InGameObjParams.bUseHood;

			GameModel = GfGameEvent::CreateBlade(ObjParams);
			GameModelBusyFrameCounter = 2;
			GameObjHandle = GameModel->GetObjHandle();

			break;
		}
		case event::ModelGameObjType_Npc:
		{
			GfObjParamsNpc ObjParams;

			ObjParams.Use = IsCutscene() ? GfObjUse_EventCutscene : GfObjUse_Event;
			ObjParams.Layer = GfObjLayer_Event1;
			ObjParams.ViewIndex = ViewIndex;
			ObjParams.Id = InGameObjId;
			ObjParams.bFadeIn = false;
			ObjParams.bModelCameraFade = false;

			GameModel = GfGameEvent::CreateNpc(ObjParams);
			GameModelBusyFrameCounter = 2;
			GameObjHandle = GameModel->GetObjHandle();

			break;
		}
		case event::ModelGameObjType_Enemy:
		{
			GfObjParamsEnemy ObjParams;

			ObjParams.Use = IsCutscene() ? GfObjUse_EventCutscene : GfObjUse_Event;
			ObjParams.Layer = GfObjLayer_Event1;
			ObjParams.ViewIndex = ViewIndex;
			ObjParams.ArrangeId = InGameObjId;
			ObjParams.ParamId = CHR_EnArrange_ParamID(InGameObjId);
			ObjParams.ResourceId = CHR_EnParam_ResourceID(ObjParams.ParamId);
			ObjParams.Id = ObjParams.ResourceId;
			ObjParams.bFadeIn = false;
			ObjParams.bModelCameraFade = false;

			GameModel = GfGameEvent::CreateEnemy(ObjParams);
			GameModelBusyFrameCounter = 2;
			GameObjHandle = GameModel->GetObjHandle();

			break;
		}
		case event::ModelGameObjType_Weapon:
		{
			GfObjParamsWeapon ObjParams;
			uint32 DriverId = 0;
			uint32 BladeId = 0;

			if (GfDataDriver::IsValidId(InGameObjId))
			{
				DriverId = InGameObjId;
				BladeId = GfDataDriver::GetBladeId(DriverId, NO_INDEX);
			}
			else if (GfDataBlade::IsValidId(InGameObjId))
			{
				BladeId = InGameObjId;
				DriverId = GfDataBlade::GetDriverId(BladeId);

				if (not DriverId)
				{
					DriverId = GfDataBlade::GetCreatorDriverId(BladeId);
				}

				if (not DriverId)
				{
					if (BladeId == GfBladeId_Zantetsu_Metsu)
					{
						DriverId = GfDriverId_Metsu;
					}
					else if (mm::OneOf(BladeId, GfBladeId_Yoshitsune, GfBladeId_Benkei, GfBladeId_Satahiko))
					{
						DriverId = GfDriverId_Shin;
					}
				}
			}
			else
			{
				MM_UNREACHABLE();
			}

			uint32 WeaponId;

			if (BladeId)
			{
				WeaponId = GfDataBlade::GetWeaponItemId(BladeId);
			}
			else
			{
				uint32 DefaultBladeId = GfDataDriver::GetDefaultBladeId(DriverId, 0);

				WeaponId = GfDataBlade::GetDefaultWeaponId(DefaultBladeId);
			}

			ObjParams.Use = IsCutscene() ? GfObjUse_EventCutscene : GfObjUse_Event;
			ObjParams.Layer = GfObjLayer_Event3;
			ObjParams.ViewIndex = ViewIndex;
			ObjParams.Id = WeaponId;
			ObjParams.DriverId = DriverId;
			ObjParams.BladeId = BladeId;
			ObjParams.bFadeIn = false;
			ObjParams.Hand = InGameObjParams.WeaponHand;
			ObjParams.bStay = false;

			GameModel = GfGameEvent::CreateWeapon(ObjParams);
			GameModelBusyFrameCounter = 2;
			GameObjHandle = GameModel->GetObjHandle();

			break;
		}
	}
}

event::ModelGameObjType event::Model::GetGameObjType() const
{
	return GameObjType;
}

uint32 event::Model::GetGameObjId() const
{
	return GameObjId;
}

GfEventModel* event::Model::GetGameModel() const
{
	return GameModel;
}

GfObjHandle event::Model::GetGameObjHandle() const
{
	return GameObjHandle;
}

uint8 event::Model::GetWeaponHand() const
{
	return GameObjParams.WeaponHand;
}

bool event::Model::IsCutscene() const
{
	return Flags.Test(event::ModelFlag_Cutscene);
}

bool event::Model::IsLoading() const
{
	return Flags.Test(event::ModelFlag_LoadingArchive) or Flags.Test(event::ModelFlag_LoadingModel);
}

bool event::Model::IsBusy() const
{
	if (IsLoading())
	{
		return true;
	}

	if (GameModelBusyFrameCounter >= 0)
	{
		return true;
	}

	if (GameModel and GameModel->IsBusy())
	{
		return true;
	}

	return false;
}

bool event::Model::IsReserve(int32 InReuseIndex) const
{
	if (InReuseIndex == NO_INDEX)
	{
		return ReuseBitmap & 0x7FFFFFFF;
	}
	else
	{
		return mm::Bit::Test(ReuseBitmap, InReuseIndex);
	}
}

bool event::Model::IsSame()
{
	if (Type != event::ModelType_Ghost)
	{
		return false;
	}

	if (not Flags.Test(event::ModelFlag_Ghost))
	{
		return false;
	}

	return true;
}

bool event::Model::IsSame(const char* InPath, bool bInCutscene, uint32 InViewIndex)
{
	if (Type != event::ModelType_Model)
	{
		return false;
	}

	if (not Path.Equals(InPath))
	{
		return false;
	}

	if (IsCutscene() != bInCutscene)
	{
		return false;
	}

	if (ViewIndex != InViewIndex)
	{
		return false;
	}

	return true;
}

bool event::Model::IsSame(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex)
{
	if (Type != event::ModelType_Stream)
	{
		return false;
	}

	if (not Path.Equals(InPath))
	{
		return false;
	}

	if (not FileInfo.ModelPath.Equals(InFileInfo.ModelPath))
	{
		return false;
	}

	if (FileInfo.ModelData != InFileInfo.ModelData)
	{
		return false;
	}

	if (FileInfo.ModelSize != InFileInfo.ModelSize)
	{
		return false;
	}

	if (not FileInfo.ArchivePath.Equals(InFileInfo.ArchivePath))
	{
		return false;
	}

	if (FileInfo.ArchiveData != InFileInfo.ArchiveData)
	{
		return false;
	}

	if (FileInfo.ArchiveSize != InFileInfo.ArchiveSize)
	{
		return false;
	}

	if (IsCutscene() != bInCutscene)
	{
		return false;
	}

	if (ViewIndex != InViewIndex)
	{
		return false;
	}

	return true;
}

bool event::Model::IsSame(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex)
{
	if (Type != event::ModelType_GameObj)
	{
		return false;
	}

	if (GameObjType != InGameObjType)
	{
		return false;
	}

	if (GameObjId != InGameObjId)
	{
		return false;
	}

	if (GameObjParams.BladeId != InGameObjParams.BladeId)
	{
		return false;
	}

	if (GameObjParams.WeaponHand != InGameObjParams.WeaponHand)
	{
		return false;
	}

	if (GameObjParams.bUseHood != InGameObjParams.bUseHood)
	{
		return false;
	}

	if (IsCutscene() != bInCutscene)
	{
		return false;
	}

	if (ViewIndex != InViewIndex)
	{
		return false;
	}

	return true;
}
