#include "ModelStreamObj.h"

#include "AlphaManager.h"
#include "AlphaObj.h"
#include "Extend.h"
#include "ModelManager.h"
#include "ModelStreamManager.h"
#include "ResourceManager.h"

#include "ml/DrMdoStreamObj.h"
#include "ml/SceneAccSystem.h"

event::ModelStreamObj::ModelStreamObj()
{
}

event::ModelStreamObj::~ModelStreamObj()
{
}

void event::ModelStreamObj::IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams)
{
	if (mm::String::Equals(InParams.Path, FileInfo.ModelPath))
	{
		FileInfo.ModelData = InParams.Data;
		FileInfo.ModelSize = InParams.Size;

		Flags.Clear(event::ModelStreamObjFlag_LoadingModel);
		Flags.Set(event::ModelStreamObjFlag_LoadedModel);
	}
	else if (mm::String::Equals(InParams.Path, FileInfo.ArchivePath))
	{
		FileInfo.ArchiveData = InParams.Data;
		FileInfo.ArchiveSize = InParams.Size;

		Flags.Clear(event::ModelStreamObjFlag_LoadingArchive);
		Flags.Set(event::ModelStreamObjFlag_LoadedArchive);
	}
}

void event::ModelStreamObj::Init(float InCutFrame, const char* InPath, uint32 InViewIndex, bool bInUseHood, uint32 InReuseIndex)
{
	CutFrame = InCutFrame;
	Path = InPath;
	GameObjType = event::ModelGameObjType_None;
	GameObjId = 0;
	GameObjParams = event::ModelGameObjParams();
	GameObjParams.bUseHood = bInUseHood;
	ViewIndex = InViewIndex;
	ReuseIndex = InReuseIndex;
	FileInfo = event::ModelFileInfo();
	Model = nullptr;
	DelayFrameCounter = 0;

	State = event::ModelStreamObjState_Init;
	Flags.Set(event::ModelStreamObjFlag_Stream);

	event::ModelStreamReplaceInfo ReplaceInfo;

	if (event::ModelStreamManager::Get().GetReplaceInfo(ReplaceInfo, InPath))
	{
		GameObjType = ReplaceInfo.GameObjType;
		GameObjId = ReplaceInfo.GameObjId;
		GameObjParams.BladeId = ReplaceInfo.BladeId;
		GameObjParams.WeaponHand = ReplaceInfo.WeaponHand;
	}
}

void event::ModelStreamObj::Init(float InCutFrame, event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, bool bInUseHood, uint32 InReuseIndex)
{
	CutFrame = InCutFrame;
	Path.Clear();
	GameObjType = InGameObjType;
	GameObjId = InGameObjId;
	GameObjParams = event::ModelGameObjParams();
	GameObjParams.bUseHood = bInUseHood;
	ViewIndex = InViewIndex;
	ReuseIndex = InReuseIndex;
	FileInfo = event::ModelFileInfo();
	Model = nullptr;
	DelayFrameCounter = 0;

	State = event::ModelStreamObjState_Init;
	Flags.Clear(event::ModelStreamObjFlag_Stream);
}

void event::ModelStreamObj::Update(float InLoadFrame)
{
	if (State == event::ModelStreamObjState_Load)
	{
		if (GameObjType != event::ModelGameObjType_None and CutFrame <= InLoadFrame)
		{
			FinishLoad();
		}
		else if (not Path.IsEmpty())
		{
			FinishLoad();
		}
	}

	if (State == event::ModelStreamObjState_Loaded)
	{
		if (GameModel and not GameModel->IsBusy())
		{
			FinishLoaded();
		}
		else if (Flags.TestAll(event::ModelStreamObjFlag_LoadedModel, event::ModelStreamObjFlag_LoadedArchive))
		{
			FinishLoaded();
		}
	}

	if (State == event::ModelStreamObjState_Model)
	{
		if (CutFrame <= InLoadFrame)
		{
			FinishModel();
		}
	}

	if (State == event::ModelStreamObjState_Delay)
	{
		if (DelayFrameCounter-- <= 0)
		{
			FinishDelay();
		}
	}

	if (State == event::ModelStreamObjState_Busy)
	{
		if (Model and not Model->IsBusy())
		{
			FinishBusy();
		}
	}

	if (State == event::ModelStreamObjState_Dispose)
	{
		if (DelayFrameCounter-- <= 0)
		{
			FinishFree();
		}
	}

	if (State <= event::ModelStreamObjState_Busy)
	{
		if (Model and not Model->IsBusy())
		{
			event::AlphaManager::Get().SetAlpha(Model->GetGameObjHandle(), event::AlphaType_Stream, 0.0f, 1.0f);
		}
	}
}

void event::ModelStreamObj::Load()
{
	State = event::ModelStreamObjState_Load;
}

event::Model* event::ModelStreamObj::Build()
{
	if (State == event::ModelStreamObjState_Load)
	{
		FinishLoad();
	}

	if (State == event::ModelStreamObjState_Loaded)
	{
		FinishLoaded();
	}

	if (State == event::ModelStreamObjState_Model)
	{
		FinishModel();
	}

	if (State == event::ModelStreamObjState_Delay)
	{
		FinishDelay();
	}

	if (State == event::ModelStreamObjState_Busy)
	{
		FinishBusy();
	}

	event::AlphaManager::Get().SetAlpha(Model->GetGameObjHandle(), event::AlphaType_Stream, 1.0f, 1.0f);

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		event::AlphaManager::Get().SetAlpha(Model->GetGameObjHandle(), event::AlphaType_Model, 1.0f, 1.0f);
	}

	State = event::ModelStreamObjState_Built;

	return Model;
}

void event::ModelStreamObj::Dispose()
{
	State = event::ModelStreamObjState_Dispose;
	DelayFrameCounter = 1;
}

void event::ModelStreamObj::FinishLoad()
{
	if (GameObjType != event::ModelGameObjType_None)
	{
		GameModel = event::ModelManager::Get().CreateModel(GameObjType, GameObjId, GameObjParams, true, ViewIndex, ReuseIndex);
	}
	else
	{
		FileInfo.ModelPath = event::Extend::Mdo(Path);
		Flags.Set(event::ModelStreamObjFlag_LoadingModel);

		event::ResourceManager::Get().Load(FileInfo.ModelPath, this, false);

		FileInfo.ArchivePath = event::Extend::Arc(Path);
		Flags.Set(event::ModelStreamObjFlag_LoadingArchive);

		event::ResourceManager::Get().Load(FileInfo.ArchivePath, this, false);

		ml::SceneAccSystem SystemAcc;

		StreamObj = SystemAcc.CreateStreamObj(Path);
		StreamObj->SetReadType(ml::DrMdoStreamReadType_Mid);
	}

	State = event::ModelStreamObjState_Loaded;
}

void event::ModelStreamObj::FinishLoaded()
{
	State = event::ModelStreamObjState_Model;
}

void event::ModelStreamObj::FinishModel()
{
	if (GameModel)
	{
		Model = GameModel;
		GameModel = nullptr;
	}
	else
	{
		Model = event::ModelManager::Get().CreateModel(Path, FileInfo, true, ViewIndex, ReuseIndex);
	}

	State = event::ModelStreamObjState_Delay;
	DelayFrameCounter = 4;
}

void event::ModelStreamObj::FinishDelay()
{
	State = event::ModelStreamObjState_Busy;
}

void event::ModelStreamObj::FinishBusy()
{
	State = event::ModelStreamObjState_Buildable;
}

void event::ModelStreamObj::FinishFree()
{
	if (Model)
	{
		event::AlphaManager::Get().SetAlpha(Model->GetGameObjHandle(), event::AlphaType_Stream, 0.0f, 1.0f);
		event::ModelManager::Get().DestroyModel(Model, ReuseIndex);

		Model = nullptr;
	}

	if (GameModel)
	{
		event::ModelManager::Get().DestroyModel(GameModel, ReuseIndex);

		GameModel = nullptr;
	}

	mm::SafeRelease(StreamObj);

	DelayFrameCounter = 0;
	ViewIndex = 0;
	State = event::ModelStreamObjState_None;
	CutFrame = 0.0f;
	Flags.Clear();
	Path.Clear();
	FileInfo = event::ModelFileInfo();
	GameObjType = event::ModelGameObjType_None;
	GameObjId = 0;
	GameObjParams = event::ModelGameObjParams();
}

float event::ModelStreamObj::GetCutFrame() const
{
	return CutFrame;
}

bool event::ModelStreamObj::IsLoaded() const
{
	return State >= event::ModelStreamObjState_Model;
}

bool event::ModelStreamObj::IsLoadingCut(float InFrame) const
{
	return InFrame >= CutFrame and State >= event::ModelStreamObjState_Init and State <= event::ModelStreamObjState_Busy;
}

bool event::ModelStreamObj::IsBuildable(const char* InPath, uint32 InViewIndex) const
{
	if (State != event::ModelStreamObjState_Buildable)
	{
		return false;
	}

	if (not Flags.Test(event::ModelStreamObjFlag_Stream))
	{
		return false;
	}

	if (ViewIndex != InViewIndex)
	{
		return false;
	}

	if (not Path.Equals(InPath))
	{
		return false;
	}

	return true;
}

bool event::ModelStreamObj::IsBuildable(event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex) const
{
	if (State != event::ModelStreamObjState_Buildable)
	{
		return false;
	}

	if (Flags.Test(event::ModelStreamObjFlag_Stream))
	{
		return false;
	}

	if (ViewIndex != InViewIndex)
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

	return true;
}

bool event::ModelStreamObj::IsDisposeable(event::Model* InModel) const
{
	if (State != event::ModelStreamObjState_Built)
	{
		return false;
	}

	if (Model != InModel)
	{
		return false;
	}

	return true;
}
