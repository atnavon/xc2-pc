#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

class ModelManager : public event::IManager, public mm::Singleton<event::ModelManager>
{
public:
	ModelManager();
	virtual ~ModelManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Update();
	event::Model* CreateModel(uint32 InReuseIndex);
	event::Model* CreateModel(const char* InPath, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex);
	event::Model* CreateModel(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex);
	event::Model* CreateModel(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex);
	void DestroyModel(event::Model* InModel, uint32 InReuseIndex);
	event::Model* SearchModel(uint32 InReuseIndex);
	event::Model* SearchModel(const char* InPath, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex);
	event::Model* SearchModel(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex);
	event::Model* SearchModel(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex);

private:
	mm::InlineVector<event::Model*, 1024> Models;
};

MM_NAMESPACE_END()
