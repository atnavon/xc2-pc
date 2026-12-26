#include "SceneRenderer.h"

#include "DrManager.h"
#include "Scene.h"

ml::SceneRenderer::SceneRenderer(ml::Scene* InScene)
{
	DrawManager = mm::New<ml::DrManager>(MM_TAG_ALLOC(InScene->GetMemHandle()), InScene);
}

ml::SceneRenderer::~SceneRenderer()
{
	mm::Delete(DrawManager->GetScene().GetMemHandle(), DrawManager);
}

ml::DrManager* ml::SceneRenderer::GetDrawManager()
{
	return DrawManager;
}

void ml::SceneRenderer::SetSpeed(float InSpeed)
{
	DrawManager->SetSpeed(InSpeed);
}

void ml::SceneRenderer::Update()
{
}

void ml::SceneRenderer::Render()
{
	DrawManager->Begin();
	DrawManager->Update();
	DrawManager->Render();
	DrawManager->End();
}

void ml::SceneRenderer::Tail()
{
	DrawManager->Tail();
}

void ml::SceneRenderer::RegisterCallback(ml::IDrDrawCallback* InCallback, int8 InPriority)
{
	DrawManager->RegisterCallback(InCallback, InPriority);
}

void ml::SceneRenderer::UnregisterCallback(ml::IDrDrawCallback* InCallback)
{
	DrawManager->UnregisterCallback(InCallback);
}
