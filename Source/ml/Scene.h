#pragma once

#include "ml.h"

#include "mm/InlineString.h"
#include "mm/PtrSingleton.h"
#include "mm/RefObj.h"

MM_NAMESPACE(ml)

struct SceneParams
{
	mm::Str32 Name;
	mm::MemHandle MemHandle;
	uint32 MemSize;
	bool bAdaptiveTextureQuality;
};

class Scene : public mm::RefObj, public mm::PtrSingleton<ml::Scene>
{
public:
	static ml::Scene* Create(const ml::SceneParams& InParams);
	static uint32 CreateRendererThreadEntry(void* Param1, void* Param2);

	explicit Scene(const ml::SceneParams& InParams);
	virtual ~Scene() override;
	void Initialize();
	void Finalize();
	mm::MemHandle GetMemHandle();
	ml::SceneObjPool& GetObjPool();
	ml::SceneRenderer* GetRenderer();
	void Update();
	void Render();
	void Tail();
	void RenderStop();
	void SetPause(bool bInPause);
	ml::SceneObjModel* CreateModelObj(const void* InData, const char* InPath, uint8 InViewIndex);
	ml::SceneObjLight* CreateLightObj(const void* InData, uint8 InViewIndex);
	ml::SceneObjCamera* GetCameraObj(uint8 InViewIndex);
	void ReleaseObj(ml::SceneObj* InObj);
	void CreateRenderer();
	void ReleaseRenderer();

private:
	mm::MemHandle MemHandle;
	ml::SceneObjPool* ObjPool = nullptr;
	ml::SceneRenderer* Renderer = nullptr;
	ml::SceneParams Params;
	bool bRendererUpdated = false;
	bool bRenderStop = false;
	bool bPause = false;
};

MM_NAMESPACE_END()
