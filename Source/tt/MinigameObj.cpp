#include "MinigameObj.h"

#include "Gpu.h"
#include "Minigame.h"

#include "fw/CommonResource.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"
#include "fw/SoundResource.h"
#include "fw/UpdatableObjManager.h"

#include "gf/GfFieldBgm.h"
#include "gf/GfGameUtil.h"
#include "gf/GfItemUtil.h"
#include "gf/GfMenuCallContext.h"
#include "gf/GfMenuItemList.h"
#include "gf/GfMenuObjCommonText.h"
#include "gf/GfObjCommon.h"
#include "gf/GfSmallComAchievement.h"
#include "gf/GfSmallComAddItem.h"

#include "layer/AccManager.h"
#include "layer/AccMemObj.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

#include "ui/ObjAcc.h"

uint32 tt::MinigameObj::Create(ui::ObjHandle InObjHandle)
{
	tt::MinigameObj* MinigameObj = fw::UpdatableObjManager::Get().CreateObj<tt::MinigameObj>(GfObjType_UI, GfObjLayer_UI1, InObjHandle);

	return MinigameObj->GetHandle();
}

tt::MinigameObj::MinigameObj(uint8 InGroupIndex, uint8 InLayerIndex, uint32 InHandle, ui::ObjHandle InObjHandle)
	: fw::UpdatableObj(InGroupIndex, InLayerIndex, InHandle)
{
	GfFieldBgm::SetForceStop(true);

	fw::SoundManager::Get().StopAll(fw::SoundType_Bgm, 0.0f);

	Minigame = mm::New<tt::Minigame>(MM_TAG_ALLOC(GfMem_Program));
	Resource = fw::CommonResource::Request(GfMem_Debug, "minigame/tora.bin");

	fw::SoundResourceParams SoundResourceParams;

	SoundResourceParams.Category = fw::SoundCategory_Field;

	SoundResource = fw::SoundResource::Request(fw::Mem_SoundPool, "sound/se/minigame.xsp", SoundResourceParams);
	ScrHandle = InObjHandle;

	if (ScrHandle)
	{
		ui::ObjAcc ScrAcc(ScrHandle);

		ScrAcc.SetDisp(true);
		ScrAcc.SetTexFilterNearest();
	}
	else
	{
		layer::AccManager LayerManagerAcc;

		LayerMemObj = LayerManagerAcc.CreateMemObj(tt::SCREEN_WIDTH, tt::SCREEN_HEIGHT);

		layer::AccMemObj LayerMemAcc(LayerMemObj);

		mm::Mem::Zero(LayerMemAcc.GetMemBuffer(), 3 * tt::SCREEN_WIDTH * tt::SCREEN_HEIGHT);

		LayerMemAcc.FlushMemBuffer();
		LayerMemAcc.SetRender(false);

		ml::SceneAccSystem SystemAcc(ml::Scene::Get().GetRenderer(), 0);
		ml::DrMovieTextureParams Texture0Params;

		Texture0Params.Texture = LayerMemAcc.GetTexture();
		Texture0Params.bLinear = true;

		SystemAcc.SetMovieTexture(0, Texture0Params);

		ml::DrMovieTextureParams Texture1Params;

		Texture1Params.Texture = LayerMemAcc.GetTexture();
		Texture1Params.bLinear = false;

		SystemAcc.SetMovieTexture(1, Texture1Params);
	}
}

tt::MinigameObj::~MinigameObj()
{
	if (LayerMemObj)
	{
		ml::SceneAccSystem SystemAcc(ml::Scene::Get().GetRenderer(), 0);

		SystemAcc.ClearMovieTexture(0);
		SystemAcc.ClearMovieTexture(1);

		mm::SafeRelease(LayerMemObj);
	}

	mm::SafeRelease(SoundResource);
	mm::SafeRelease(Resource);
	mm::SafeDelete(GfMem_Program, Minigame);

	GfFieldBgm::SetForceStop(false);
}

void tt::MinigameObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Resource and Resource->IsLoaded() and Minigame and not Minigame->IsExiting())
	{
		if (ScrHandle)
		{
			ui::ObjAcc ScrAcc(ScrHandle);

			if (ScrAcc)
			{
				UpdateMinigame(InUpdateInfo, ScrAcc.GetMemoryBuffer());

				ScrAcc.SwapMemoryBuffer();
			}
		}
		else if (LayerMemObj)
		{
			layer::AccMemObj LayerMemAcc(LayerMemObj);

			UpdateMinigame(InUpdateInfo, LayerMemAcc.GetMemBuffer());

			LayerMemAcc.FlushMemBuffer();
		}

		if (Minigame->IsExiting())
		{
			tt::Result Result;

			Minigame->GetResult(Result);

			GfSmallComAchievement::Create(GfStatsId_Score, Result.Score);

			if (Result.ClearStageIndex == 3)
			{
				GfSmallComAchievement::CreateTiger(GfStatsId_TigerStage4);
			}
			else if (Result.ClearStageIndex == 4)
			{
				GfSmallComAchievement::CreateTiger(GfStatsId_TigerStage5);
			}

			if (Result.Ether > 0)
			{
				GfGameUtil::AddCrystal(Result.Ether);
			}

			for (uint32 i = 0; i < Result.Items.GetSize(); ++i)
			{
				GfSmallComAddItem::Create(Result.Items[i].ItemId, Result.Items[i].Count);
			}

			if (not Result.Items.IsEmpty())
			{
				GetItemCallContext = GfMenuCallContext::Create(MM_TAG_CALL());
				ResultItems.Initialize(GfMem_Program, Result.Items.GetSize());

				for (uint32 i = 0; i < Result.Items.GetSize(); ++i)
				{
					ResultItems.PushBack(Result.Items[i]);
				}

				DispResult();
			}
		}
	}
	else
	{
		if (ScrHandle)
		{
			ui::ObjAcc ScrAcc(ScrHandle);

			if (ScrAcc)
			{
				mm::Vec2i16 Size = ScrAcc.GetSize(false);

				mm::Mem::Zero(ScrAcc.GetMemoryBuffer(), 3 * Size.X * Size.Y);

				ScrAcc.SwapMemoryBuffer();
			}
		}
		else if (LayerMemObj)
		{
			layer::AccMemObj LayerMemAcc(LayerMemObj);

			mm::Mem::Zero(LayerMemAcc.GetMemBuffer(), 3 * tt::SCREEN_WIDTH * tt::SCREEN_HEIGHT);

			LayerMemAcc.FlushMemBuffer();
		}

		if (Minigame and Minigame->IsExiting())
		{
			if (GetItemCallContext)
			{
				if (GetItemCallContext->IsTerm() and not DispResult())
				{
					mm::SafeRelease(GetItemCallContext);
				}
			}
			else
			{
				ResultItems.Finalize();

				SetTerminate();
			}
		}
	}
}

void tt::MinigameObj::UpdateMinigame(const fw::UpdateInfo& InUpdateInfo, void* InDrawBuffer)
{
	PendingFrame += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	while (PendingFrame >= 1.0f)
	{
		Minigame->Update(Resource->GetAssetData(), SoundResource);

		PendingFrame -= 1.0f;
	}

	Minigame->Draw(InDrawBuffer);
}

bool tt::MinigameObj::DispResult()
{
	if (not GetItemCallContext)
	{
		return false;
	}

	if (ResultItems.IsEmpty())
	{
		return false;
	}

	mm::Ref<GfMenuItemList> ItemList;

	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemList->Initialize(GfMem_Program, ui::ListInfoParams());

	for (uint32 i = 0; i < 5; ++i)
	{
		tt::ResultItem ResultItem = ResultItems.PopFront();

		GfMenuItemInfo ItemInfo;

		ItemInfo.Id = ResultItem.ItemId;
		ItemInfo.Type = GfItemUtil::GetType(ItemInfo.Id);
		ItemInfo.Count = ResultItem.Count;

		ItemList->AddContents(ItemInfo);

		if (ResultItems.IsEmpty())
		{
			break;
		}
	}

	GfMenuObjCommonText::OpenGetItem(GetItemCallContext, ItemList);

	return true;
}
