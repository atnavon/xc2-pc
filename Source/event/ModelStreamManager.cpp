#include "ModelStreamManager.h"

#include "FrameManager.h"
#include "SkipManager.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_EVT_cutscene_bl.h"
#include "gf/GfBdat_EVT_cutscene_en.h"
#include "gf/GfBdat_EVT_cutscene_pc.h"
#include "gf/GfBdat_EVT_cutscene_wp.h"
#include "gf/GfDataUtil.h"

event::ModelStreamManager::ModelStreamManager()
{
}

event::ModelStreamManager::~ModelStreamManager()
{
}

void event::ModelStreamManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::ModelStreamManager::Clear()
{
	ReplaceInfos.Clear();

	for (event::ModelStreamObj* StreamObj : ActiveStreamObjs)
	{
		StreamObj->Dispose();
	}

	for (event::ModelStreamObj* StreamObj : ActiveStreamObjs)
	{
		StreamObj->FinishFree();
	}

	ActiveStreamObjs.Clear();
	StreamObjCount = 0;
	LoadingStreamObjCount = 0;
	LoadedStreamObjCount = 0;
	ReuseIndex = 0;
	Flags.Clear();
}

void event::ModelStreamManager::Update()
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (not Flags.Test(event::ModelStreamManagerFlag_Setup))
	{
		return;
	}

	bool bPause = Flags.Test(event::ModelStreamManagerFlag_Pause);
	bool bStart = Flags.Test(event::ModelStreamManagerFlag_Start);

	if (bPause == bStart)
	{
		if (bStart)
		{
			Flags.Clear(event::ModelStreamManagerFlag_Pause);
		}
		else
		{
			Flags.Set(event::ModelStreamManagerFlag_Pause);
		}
	}

	if (not Flags.Test(event::ModelStreamManagerFlag_Pause))
	{
		if (Flags.Test(event::ModelStreamManagerFlag_LoadingCut))
		{
			for (uint32 i = LoadedStreamObjCount; i < LoadingStreamObjCount; ++i)
			{
				event::ModelStreamObj* StreamObj = ActiveStreamObjs[i];

				if (not StreamObj->IsLoaded())
				{
					break;
				}

				LoadedStreamObjCount++;
			}

			if (LoadedStreamObjCount == LoadingStreamObjCount)
			{
				Flags.Clear(event::ModelStreamManagerFlag_LoadingCut);
			}
		}

		if (not Flags.Test(event::ModelStreamManagerFlag_LoadingCut))
		{
			if (LoadingStreamObjCount < ActiveStreamObjs.GetSize())
			{
				float CutFrame = ActiveStreamObjs[LoadingStreamObjCount]->GetCutFrame();

				for (uint32 i = LoadingStreamObjCount; i < ActiveStreamObjs.GetSize(); ++i)
				{
					event::ModelStreamObj* StreamObj = ActiveStreamObjs[i];

					if (StreamObj->GetCutFrame() > CutFrame)
					{
						break;
					}

					StreamObj->Load();

					LoadingStreamObjCount++;
				}

				Flags.Set(event::ModelStreamManagerFlag_LoadingCut);
			}
		}
	}

	float Frame = event::FrameManager::Get().GetFrame();
	float NextCutFrame = GetNextCutFrame(Frame);
	float PreloadFrame = Frame + PRELOAD_FRAME_COUNT;
	float LoadFrame = mm::Math::Max(NextCutFrame, PreloadFrame);

	for (uint32 i = 0; i < LoadingStreamObjCount; ++i)
	{
		ActiveStreamObjs[i]->Update(LoadFrame);
	}
}

void event::ModelStreamManager::Setup()
{
	Flags.Clear();
	StreamObjCount = 0;
	LoadingStreamObjCount = 0;
	LoadedStreamObjCount = 0;
	ReuseIndex = 0;
	ReplaceInfos.Clear();
	Flags.Set(event::ModelStreamManagerFlag_Setup);
	Flags.Set(event::ModelStreamManagerFlag_Pause);
}

void event::ModelStreamManager::Start()
{
	if (not Flags.Test(event::ModelStreamManagerFlag_Setup))
	{
		return;
	}

	Flags.Set(event::ModelStreamManagerFlag_Start);
}

void event::ModelStreamManager::Load(float InCutFrame, const char* InPath, uint32 InViewIndex, bool bInUseHood)
{
	if (not Flags.Test(event::ModelStreamManagerFlag_Setup))
	{
		return;
	}

	event::ModelStreamObj* StreamObj = &StreamObjs[StreamObjCount++];

	StreamObj->Init(InCutFrame, InPath, InViewIndex, bInUseHood, ReuseIndex);

	ActiveStreamObjs.InsertWhere([InCutFrame](const event::ModelStreamObj* IterStreamObj)
	{
		return InCutFrame < IterStreamObj->GetCutFrame();
	}, StreamObj);
}

void event::ModelStreamManager::Load(float InCutFrame, event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, bool bInUseHood)
{
	if (not Flags.Test(event::ModelStreamManagerFlag_Setup))
	{
		return;
	}

	event::ModelStreamObj* StreamObj = &StreamObjs[StreamObjCount++];

	StreamObj->Init(InCutFrame, InGameObjType, InGameObjId, InViewIndex, bInUseHood, ReuseIndex);

	ActiveStreamObjs.InsertWhere([InCutFrame](const event::ModelStreamObj* IterStreamObj)
	{
		return InCutFrame < IterStreamObj->GetCutFrame();
	}, StreamObj);
}

event::Model* event::ModelStreamManager::Build(const char* InPath, uint32 InViewIndex)
{
	for (uint32 i = 0; i < LoadingStreamObjCount; ++i)
	{
		event::ModelStreamObj* StreamObj = ActiveStreamObjs[i];

		if (StreamObj->IsBuildable(InPath, InViewIndex))
		{
			return StreamObj->Build();
		}
	}

	return nullptr;
}

event::Model* event::ModelStreamManager::Build(event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex)
{
	for (uint32 i = 0; i < LoadingStreamObjCount; ++i)
	{
		event::ModelStreamObj* StreamObj = ActiveStreamObjs[i];

		if (StreamObj->IsBuildable(InGameObjType, InGameObjId, InViewIndex))
		{
			return StreamObj->Build();
		}
	}

	return nullptr;
}

void event::ModelStreamManager::Dispose(event::Model* InModel)
{
	if (not InModel)
	{
		return;
	}

	for (uint32 i = 0; i < LoadingStreamObjCount; ++i)
	{
		event::ModelStreamObj* StreamObj = ActiveStreamObjs[i];

		if (StreamObj->IsDisposeable(InModel))
		{
			StreamObj->Dispose();

			break;
		}
	}
}

float event::ModelStreamManager::GetNextCutFrame(float InFrame) const
{
	if (not StreamObjCount)
	{
		return InFrame;
	}

	float NextCutFrame = StreamObjs[StreamObjCount - 1].GetCutFrame();

	for (event::ModelStreamObj* StreamObj : ActiveStreamObjs)
	{
		float CutFrame = StreamObj->GetCutFrame();

		if (CutFrame > InFrame and CutFrame < NextCutFrame)
		{
			NextCutFrame = CutFrame;
		}
	}

	return NextCutFrame;
}

bool event::ModelStreamManager::IsLoadingInitial() const
{
	return IsLoadingCut(PRELOAD_FRAME_COUNT);
}

bool event::ModelStreamManager::IsLoadingCut(float InFrame) const
{
	for (event::ModelStreamObj* StreamObj : ActiveStreamObjs)
	{
		if (StreamObj->IsLoadingCut(InFrame))
		{
			return true;
		}
	}

	return false;
}

void event::ModelStreamManager::SetReuseEnable(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::ModelStreamManagerFlag_ReuseEnable);
	}
	else
	{
		Flags.Clear(event::ModelStreamManagerFlag_ReuseEnable);
	}
}

bool event::ModelStreamManager::IsReuseEnable() const
{
	return Flags.Test(event::ModelStreamManagerFlag_ReuseEnable);
}

void event::ModelStreamManager::SetReuseIndex(uint32 InIndex)
{
	ReuseIndex = InIndex;
}

void event::ModelStreamManager::AddReplaceInfo(const event::ModelStreamReplaceInfo& InReplaceInfo)
{
	ReplaceInfos.Add(InReplaceInfo);
}

bool event::ModelStreamManager::GetReplaceInfo(event::ModelStreamReplaceInfo& OutReplaceInfo, const char* InPath)
{
	for (const event::ModelStreamReplaceInfo& ReplaceInfo : ReplaceInfos)
	{
		if (not mm::String::IsEmpty(ReplaceInfo.Resource) and mm::String::Contains(InPath, ReplaceInfo.Resource))
		{
			OutReplaceInfo = ReplaceInfo;

			return true;
		}
	}

	for (uint32 IterCutsceneId : EVT_cutscene_pc)
	{
		uint32 ScenarioMin = EVT_cutscene_pc_scenarioMin(IterCutsceneId);

		if (ScenarioMin >= 1 and GfDataUtil::GetScenario() < ScenarioMin)
		{
			continue;
		}

		uint32 ScenarioMax = EVT_cutscene_pc_scenarioMax(IterCutsceneId);

		if (ScenarioMax >= 1 and GfDataUtil::GetScenario() >= ScenarioMax)
		{
			continue;
		}

		const char* Resource = EVT_cutscene_pc_resource(IterCutsceneId);
		uint32 Id = EVT_cutscene_pc_id(IterCutsceneId);

		if (not mm::String::IsEmpty(Resource) and mm::String::Contains(InPath, Resource))
		{
			OutReplaceInfo.Resource = Resource;
			OutReplaceInfo.GameObjType = event::ModelGameObjType_Driver;
			OutReplaceInfo.GameObjId = Id;

			return true;
		}
	}

	for (uint32 IterCutsceneId : EVT_cutscene_bl)
	{
		const char* Resource = EVT_cutscene_bl_resource(IterCutsceneId);
		uint32 Id = EVT_cutscene_bl_id(IterCutsceneId);

		if (not mm::String::IsEmpty(Resource) and mm::String::Contains(InPath, Resource))
		{
			OutReplaceInfo.Resource = Resource;
			OutReplaceInfo.GameObjType = event::ModelGameObjType_Blade;
			OutReplaceInfo.GameObjId = Id;

			return true;
		}
	}

	for (uint32 IterCutsceneId : EVT_cutscene_en)
	{
		const char* Resource = EVT_cutscene_en_resource(IterCutsceneId);
		uint32 Id = EVT_cutscene_en_id(IterCutsceneId);

		if (not mm::String::IsEmpty(Resource) and mm::String::Contains(InPath, Resource))
		{
			OutReplaceInfo.Resource = Resource;
			OutReplaceInfo.GameObjType = event::ModelGameObjType_Enemy;
			OutReplaceInfo.GameObjId = Id;

			return true;
		}
	}

	for (uint32 IterCutsceneId : EVT_cutscene_wp)
	{
		uint32 Id = EVT_cutscene_wp_id(IterCutsceneId);

		if (not Id)
		{
			continue;
		}

		uint32 BladeId = EVT_cutscene_wp_blade(IterCutsceneId);

		if (not BladeId)
		{
			continue;
		}

		uint32 ScenarioMin = EVT_cutscene_wp_scenarioMin(IterCutsceneId);

		if (ScenarioMin >= 1 and GfDataUtil::GetScenario() < ScenarioMin)
		{
			continue;
		}

		uint32 ScenarioMax = EVT_cutscene_wp_scenarioMax(IterCutsceneId);

		if (ScenarioMax >= 1 and GfDataUtil::GetScenario() >= ScenarioMax)
		{
			continue;
		}

		const char* ResourceRight = EVT_cutscene_wp_resourceR(IterCutsceneId);

		if (not mm::String::IsEmpty(ResourceRight) and mm::String::Contains(InPath, ResourceRight))
		{
			OutReplaceInfo.Resource = ResourceRight;
			OutReplaceInfo.GameObjType = event::ModelGameObjType_Weapon;
			OutReplaceInfo.GameObjId = Id;
			OutReplaceInfo.BladeId = BladeId;
			OutReplaceInfo.WeaponHand = GF_HAND_RIGHT;

			return true;
		}

		const char* ResourceLeft = EVT_cutscene_wp_resourceL(IterCutsceneId);

		if (not mm::String::IsEmpty(ResourceLeft) and mm::String::Contains(InPath, ResourceLeft))
		{
			OutReplaceInfo.Resource = ResourceLeft;
			OutReplaceInfo.GameObjType = event::ModelGameObjType_Weapon;
			OutReplaceInfo.GameObjId = Id;
			OutReplaceInfo.BladeId = BladeId;
			OutReplaceInfo.WeaponHand = GF_HAND_LEFT;

			return true;
		}
	}

	return false;
}
