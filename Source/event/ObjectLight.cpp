#include "ObjectLight.h"

#include "FrameManager.h"
#include "Light.h"

event::ObjectLight::ObjectLight(const char* InName, uint32 InViewIndex)
	: event::Object(event::ObjectType_Light, InName)
{
	Light = mm::New<event::Light>(MM_TAG_ALLOC(event::Mem_System), InViewIndex);
}

event::ObjectLight::~ObjectLight()
{
	mm::Delete(event::Mem_System, Light);
}

void event::ObjectLight::Update()
{
	Light->Update(event::FrameManager::Get().GetFrameInfo());
}

void event::ObjectLight::SetPosition(const event::PosAxis& InPosAxis)
{
	PosAxis = InPosAxis;

	Light->SetPosition(InPosAxis.CalcPos());
}

void event::ObjectLight::SetRotation(const event::RotAxis& InRotAxis)
{
	RotAxis = InRotAxis;

	Light->SetRotation(InRotAxis.CalcRot(Light->GetPosition()));
}

event::Light* event::ObjectLight::GetLight()
{
	return Light;
}
