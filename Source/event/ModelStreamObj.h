#pragma once

#include "event.h"

#include "Model.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum ModelStreamObjState : uint32
{
	ModelStreamObjState_None,
	ModelStreamObjState_Init,
	ModelStreamObjState_Load,
	ModelStreamObjState_Loaded,
	ModelStreamObjState_Model,
	ModelStreamObjState_Delay,
	ModelStreamObjState_Busy,
	ModelStreamObjState_Buildable,
	ModelStreamObjState_Built,
	ModelStreamObjState_Dispose,
};

enum ModelStreamObjFlag : uint8
{
	ModelStreamObjFlag_Stream,
	ModelStreamObjFlag_LoadingModel,
	ModelStreamObjFlag_LoadingArchive,
	ModelStreamObjFlag_LoadedModel,
	ModelStreamObjFlag_LoadedArchive,
	ModelStreamObjFlag_COUNT,
};

MM_ENUM_BITMAP(ModelStreamObjFlag, ModelStreamObjFlags);

class ModelStreamObj : public mm::NoCopy, public IResourceListener
{
public:
	ModelStreamObj();
	virtual ~ModelStreamObj() override;
	virtual void IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams) override;
	void Init(float InCutFrame, const char* InPath, uint32 InViewIndex, bool bInUseHood, uint32 InReuseIndex);
	void Init(float InCutFrame, event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, bool bInUseHood, uint32 InReuseIndex);
	void Update(float InLoadFrame);
	void Load();
	event::Model* Build();
	void Dispose();
	void FinishLoad();
	void FinishLoaded();
	void FinishModel();
	void FinishDelay();
	void FinishBusy();
	void FinishFree();
	float GetCutFrame() const;
	bool IsLoaded() const;
	bool IsLoadingCut(float InFrame) const;
	bool IsBuildable(const char* InPath, uint32 InViewIndex) const;
	bool IsBuildable(event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex) const;
	bool IsDisposeable(event::Model* InModel) const;

private:
	event::ModelStreamObjFlags Flags;
	event::ModelStreamObjState State = event::ModelStreamObjState_None;
	float CutFrame = 0.0f;
	uint32 ViewIndex = 0;
	event::ModelGameObjType GameObjType = event::ModelGameObjType_None;
	uint32 GameObjId = 0;
	event::ModelGameObjParams GameObjParams;
	event::Model* GameModel = nullptr;
	event::Model* Model = nullptr;
	ml::DrMdoStreamObj* StreamObj = nullptr;
	int32 DelayFrameCounter = 0;
	uint32 ReuseIndex = 0;
	event::ModelFileInfo FileInfo;
	mm::Str128 Path;
};

MM_NAMESPACE_END()
