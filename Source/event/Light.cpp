#include "Light.h"

#include "FrameManager.h"
#include "LightManager.h"
#include "Manager.h"
#include "MotionStreamManager.h"
#include "ResourceManager.h"
#include "SkipManager.h"

#include "ml/Scene.h"
#include "ml/SceneObjLight.h"

event::Light::Light(uint32 InViewIndex)
{
	ViewIndex = InViewIndex;
}

event::Light::~Light()
{
	Clear();
}

void event::Light::Update(const event::FrameInfo& InFrameInfo)
{
	if (not SceneObj)
	{
		return;
	}

	SceneObj->SetPosition(Position);
	SceneObj->SetRotation(Rotation);

	Life -= InFrameInfo.DeltaFrame;

	if (Life < 0.0f)
	{
		Clear();
	}
}

void event::Light::Clear()
{
	if (SceneObj)
	{
		event::Manager::Get().GetScene()->ReleaseObj(SceneObj);

		SceneObj = nullptr;
	}

	if (BinData)
	{
		if (event::LightManager::Get().IsStreamMode())
		{
			event::MotionStreamManager::Get().Free(BinData);
		}

		BinData = nullptr;
	}
}

void event::Light::Play(const char* InPath, float InLife)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Clear();

	if (event::LightManager::Get().IsStreamMode())
	{
		BinData = event::MotionStreamManager::Get().Address(InPath);
	}
	else
	{
		BinData = event::ResourceManager::Get().Address(InPath);
	}

	if (BinData)
	{
		SceneObj = event::Manager::Get().GetScene()->CreateLightObj(BinData, ViewIndex);
		Life = InLife;
	}
}

void event::Light::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;
}

void event::Light::SetRotation(const mm::Vec3& InRotation)
{
	Rotation = InRotation;
}

const mm::Vec3& event::Light::GetPosition() const
{
	return Position;
}

const mm::Vec3& event::Light::GetRotation() const
{
	return Rotation;
}
