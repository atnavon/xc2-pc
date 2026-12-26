#pragma once

#include "event.h"

#include "IManager.h"
#include "ModelStreamObj.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

struct ModelStreamReplaceInfo
{
	mm::Str128 Resource;
	event::ModelGameObjType GameObjType = event::ModelGameObjType_None;
	uint32 GameObjId = 0;
	uint32 BladeId = 0;
	uint8 WeaponHand = 0;
};

enum ModelStreamManagerFlag : uint8
{
	ModelStreamManagerFlag_Setup,
	ModelStreamManagerFlag_Start,
	ModelStreamManagerFlag_Pause,
	ModelStreamManagerFlag_LoadingCut,
	ModelStreamManagerFlag_ReuseEnable,
	ModelStreamManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ModelStreamManagerFlag, ModelStreamManagerFlags);

class ModelStreamManager : public event::IManager, public mm::Singleton<event::ModelStreamManager>
{
public:
	ModelStreamManager();
	virtual ~ModelStreamManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Setup();
	void Start();
	void Load(float InCutFrame, const char* InPath, uint32 InViewIndex, bool bInUseHood);
	void Load(float InCutFrame, event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, bool bInUseHood);
	event::Model* Build(const char* InPath, uint32 InViewIndex);
	event::Model* Build(event::ModelGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex);
	void Dispose(event::Model* InModel);
	float GetNextCutFrame(float InFrame) const;
	bool IsLoadingInitial() const;
	bool IsLoadingCut(float InFrame) const;
	void SetReuseEnable(bool bInEnable);
	bool IsReuseEnable() const;
	void SetReuseIndex(uint32 InIndex);
	void AddReplaceInfo(const event::ModelStreamReplaceInfo& InReplaceInfo);
	bool GetReplaceInfo(event::ModelStreamReplaceInfo& OutReplaceInfo, const char* InPath);

private:
	static constexpr float PRELOAD_FRAME_COUNT = 99999.0f;

	event::ModelStreamManagerFlags Flags;
	uint32 StreamObjCount = 0;
	uint32 LoadingStreamObjCount = 0;
	uint32 LoadedStreamObjCount = 0;
	uint32 ReuseIndex = 0;
	mm::InlineVector<event::ModelStreamObj*, 1024> ActiveStreamObjs;
	mm::InlineVector<event::ModelStreamReplaceInfo, 1> ReplaceInfos;
	event::ModelStreamObj StreamObjs[1024];
};

MM_NAMESPACE_END()
