#include "ModelManager.h"

#include "Model.h"
#include "ModelStreamManager.h"

event::ModelManager::ModelManager()
{
}

event::ModelManager::~ModelManager()
{
}

void event::ModelManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::ModelManager::Update()
{
	for (event::Model* Model : Models)
	{
		Model->Update();
	}
}

event::Model* event::ModelManager::CreateModel(uint32 InReuseIndex)
{
	event::Model* Model = nullptr;

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		Model = SearchModel(InReuseIndex);
	}

	if (not Model)
	{
		Model = mm::New<event::Model>(MM_TAG_ALLOC(event::Mem_System));

		Models.Add(Model);
	}

	Model->SetReuseIndex(InReuseIndex, true);

	return Model;
}

event::Model* event::ModelManager::CreateModel(const char* InPath, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex)
{
	event::Model* Model = nullptr;

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		Model = SearchModel(InPath, bInCutscene, InViewIndex, InReuseIndex);
	}

	if (not Model)
	{
		Model = mm::New<event::Model>(MM_TAG_ALLOC(event::Mem_System), InPath, bInCutscene, InViewIndex);

		Models.Add(Model);
	}

	Model->SetReuseIndex(InReuseIndex, true);

	return Model;
}

event::Model* event::ModelManager::CreateModel(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex)
{
	event::Model* Model = nullptr;

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		Model = SearchModel(InPath, InFileInfo, bInCutscene, InViewIndex, InReuseIndex);
	}

	if (not Model)
	{
		Model = mm::New<event::Model>(MM_TAG_ALLOC(event::Mem_System), InPath, InFileInfo, bInCutscene, InViewIndex);

		Models.Add(Model);
	}

	Model->SetReuseIndex(InReuseIndex, true);

	return Model;
}

event::Model* event::ModelManager::CreateModel(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex)
{
	event::Model* Model = nullptr;

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		Model = SearchModel(InGameObjType, InGameObjId, InGameObjParams, bInCutscene, InViewIndex, InReuseIndex);
	}

	if (not Model)
	{
		Model = mm::New<event::Model>(MM_TAG_ALLOC(event::Mem_System), InGameObjType, InGameObjId, InGameObjParams, bInCutscene, InViewIndex);

		Models.Add(Model);
	}

	Model->SetReuseIndex(InReuseIndex, true);

	return Model;
}

void event::ModelManager::DestroyModel(event::Model* InModel, uint32 InReuseIndex)
{
	if (not InModel)
	{
		return;
	}

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		InModel->SetReuseIndex(InReuseIndex, false);

		if (InModel->IsReserve(-1))
		{
			return;
		}
	}

	mm::Delete(event::Mem_System, InModel);

	Models.Remove(InModel);
}

event::Model* event::ModelManager::SearchModel(uint32 InReuseIndex)
{
	for (event::Model* Model : Models)
	{
		if (not Model->IsReserve(InReuseIndex) and Model->IsSame())
		{
			return Model;
		}
	}

	return nullptr;
}

event::Model* event::ModelManager::SearchModel(const char* InPath, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex)
{
	for (event::Model* Model : Models)
	{
		if (not Model->IsReserve(InReuseIndex) and Model->IsSame(InPath, bInCutscene, InViewIndex))
		{
			return Model;
		}
	}

	return nullptr;
}

event::Model* event::ModelManager::SearchModel(const char* InPath, const event::ModelFileInfo& InFileInfo, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex)
{
	for (event::Model* Model : Models)
	{
		if (not Model->IsReserve(InReuseIndex) and Model->IsSame(InPath, InFileInfo, bInCutscene, InViewIndex))
		{
			return Model;
		}
	}

	return nullptr;
}

event::Model* event::ModelManager::SearchModel(event::ModelGameObjType InGameObjType, uint32 InGameObjId, const event::ModelGameObjParams& InGameObjParams, bool bInCutscene, uint32 InViewIndex, uint32 InReuseIndex)
{
	for (event::Model* Model : Models)
	{
		if (not Model->IsReserve(InReuseIndex) and Model->IsSame(InGameObjType, InGameObjId, InGameObjParams, bInCutscene, InViewIndex))
		{
			return Model;
		}
	}

	return nullptr;
}
