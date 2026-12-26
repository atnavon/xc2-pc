#pragma once

#include "layer.h"

#include "Obj.h"

#include "ml/IDrDrawCallback.h"

#include "mm/Function.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(layer)

enum ManagerFlag : uint8
{
	ManagerFlag_Loading,
	ManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ManagerFlag, ManagerFlags);

class Manager : public ml::IDrDrawCallback, public mm::PtrSingleton<layer::Manager>
{
public:
	explicit Manager(ml::Scene* InScene, mm::MemHandle InMemHandle, uint32 InMemSize);
	virtual ~Manager() override;
	virtual void IDrDrawCallback_Begin() override;
	virtual void IDrDrawCallback_Update(const ml::DrDrawWorkInfo* InDrawWorkInfo) override;
	virtual void IDrDrawCallback_RenderFinal(const ml::DrDrawWorkInfo* InDrawWorkInfo) override;
	virtual void IDrDrawCallback_RenderUI(const ml::DrDrawWorkInfo* InDrawWorkInfo) override;
	void Render(const ml::DrDrawWorkInfo* InDrawWorkInfo, const layer::RenderGroups& InGroups);
	void Tail();
	void LoadDispatch();
	void LoadWait();
	void Begin();
	void SetFrameRate(float InFrameRate);
	layer::RenderManager& GetRenderManager();
	layer::ObjManager& GetObjManager();
	layer::FontManager& GetFontManager();
	float GetPixelSize() const;
	mm::Vec2 GetInternalScreenSize() const;
	mm::Vec2 GetRenderScreenSize() const;
	float GetScale3D() const;
	float GetRenderScale() const;
	float GetFrameTime() const;

private:
	mm::MemHandle MemHandle;
	layer::ManagerFlags Flags;
	float Scale3D = 0.003125f;
	float FrameRate = 30.0f;
	float FrameTime = 1.0f / 30.0f;
	ml::Scene* Scene = nullptr;
	layer::RenderManager* RenderManager = nullptr;
	layer::ObjManager* ObjManager = nullptr;
	layer::FontManager* FontManager = nullptr;
	mm::MemberFunction<void (layer::Manager::*)()> BeginCallback;
};

MM_NAMESPACE_END()
