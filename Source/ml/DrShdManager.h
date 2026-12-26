#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrShdManager : public mm::NoCopy
{
public:
	explicit DrShdManager(ml::DrManager* InDrawManager);
	~DrShdManager();
	void SetActiveView(uint8 InViewIndex);
	void UpdateView();
	void AddView(uint8 InViewIndex);
	void RemoveView(uint8 InViewIndex);
	ml::DrShdDataManager& GetDataManager();
	ml::DrShdModelManager& GetModelManager();
	ml::DrShdVertexFetchManager& GetVertexFetchManager();
	ml::DrShdLightManager& GetLightManager();

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrShdDataManager* DataManager = nullptr;
	ml::DrShdModelManager* ModelManager = nullptr;
	ml::DrShdVertexFetchManager* VertexFetchManager = nullptr;
	ml::DrShdLightManager* LightManager = nullptr;
};

MM_NAMESPACE_END()
