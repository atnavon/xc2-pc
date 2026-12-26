#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneRenderer : public mm::NoCopy
{
public:
	explicit SceneRenderer(ml::Scene* InScene);
	~SceneRenderer();
	ml::DrManager* GetDrawManager();
	void SetSpeed(float InSpeed);
	void Update();
	void Render();
	void Tail();
	void RegisterCallback(ml::IDrDrawCallback* InCallback, int8 InPriority);
	void UnregisterCallback(ml::IDrDrawCallback* InCallback);

private:
	ml::DrManager* DrawManager = nullptr;
};

MM_NAMESPACE_END()
