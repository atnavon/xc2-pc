#pragma once

#include "cloud.h"

#include "ml/ml.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(cloud)

class Manager : public mm::PtrSingleton<cloud::Manager>
{
public:
	explicit Manager(ml::Scene* InScene, mm::MemHandle InMemHandle, uint32 InMemSize);
	virtual ~Manager() override;
	void Update(float InSpeed);
	void UpdateView(const ml::DrDrawWorkInfo* InDrawWorkInfo, ml::DrMdoZSortManager& InZSortManager);
	void Render();
	cloud::DataManager& GetDataManager();
	cloud::VertexManager& GetVertexManager();
	cloud::TextureManager& GetTextureManager();
	cloud::ShaderManager& GetShaderManager();
	cloud::ObjManager& GetObjManager();
	float GetSpeed() const;

private:
	mm::MemHandle MemHandle;
	cloud::DataManager* DataManager = nullptr;
	cloud::VertexManager* VertexManager = nullptr;
	cloud::TextureManager* TextureManager = nullptr;
	cloud::ShaderManager* ShaderManager = nullptr;
	cloud::ObjManager* ObjManager = nullptr;
	cloud::ZSortObj* SortObj = nullptr;
	float Speed = 1.0f;
	bool bReadingData = true;
};

MM_NAMESPACE_END()
