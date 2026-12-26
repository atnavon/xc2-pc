#pragma once

#include "event.h"

#include "Object.h"
#include "PosAxis.h"
#include "RotAxis.h"

MM_NAMESPACE(event)

class ObjectLight : public event::Object
{
public:
	explicit ObjectLight(const char* InName, uint32 InViewIndex);
	virtual ~ObjectLight() override;
	virtual void Update() override;
	void SetPosition(const event::PosAxis& InPosAxis);
	void SetRotation(const event::RotAxis& InRotAxis);
	event::Light* GetLight();

private:
	event::Light* Light = nullptr;
	event::PosAxis PosAxis;
	event::RotAxis RotAxis;
};

MM_NAMESPACE_END()
