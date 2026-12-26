#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

struct ModelObjParams
{
	const char* Path = nullptr;
	const void* Data = nullptr;
	ml::Scene* Scene = nullptr;
	uint8 LayerIndex = 0;
	uint8 ViewIndex = 0;
	bool bDefaultScale = true;
	float Scale = 1.0f;
};

class ModelObj : public mm::RefObj
{
public:
	static fw::ModelObj* Create(const fw::ModelObjParams& InParams);

	ModelObj();
	virtual ~ModelObj() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void ChangeLayer(uint8 InLayerIndex);
	void SetFrame(fw::ReferenceFrame* InFrame);
	void SetScale(float InScale);
	float GetScale() const;
	ml::SceneObjModel* GetSceneObj();
	bool IsRender() const;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::ModelObj);
	ml::Scene* Scene = nullptr;
	uint8 LayerIndex = 0;
	bool bActive = true;
	float Scale = 1.0f;
	ml::SceneObjModel* SceneObj = nullptr;
	mm::Ref<fw::ReferenceFrame> Frame;
};

MM_NAMESPACE_END()
