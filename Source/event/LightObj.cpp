#include "LightObj.h"

#include "Manager.h"

#include "ml/Scene.h"
#include "ml/SceneObjLight.h"

event::LightObj::~LightObj()
{
	Clear();
}

void event::LightObj::Clear()
{
	if (SceneObj)
	{
		event::Manager::Get().GetScene()->ReleaseObj(SceneObj);

		SceneObj = nullptr;
	}

	Path.Clear();
	ViewIndex = 0;
}

void event::LightObj::Play(const void* InData, const char* InPath, uint32 InViewIndex)
{
	Clear();

	Path = InPath;
	SceneObj = event::Manager::Get().GetScene()->CreateLightObj(InData, InViewIndex);
	ViewIndex = InViewIndex;
}

void event::LightObj::SetPosition(const mm::Vec3& InPosition)
{
	if (SceneObj)
	{
		SceneObj->SetPosition(InPosition);
	}
}

bool event::LightObj::IsPlaying() const
{
	return SceneObj != nullptr;
}
