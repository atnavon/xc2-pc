#include "ObjectEffect.h"

#include "Effect.h"
#include "EffectManager.h"

event::ObjectEffect::ObjectEffect(const char* InName)
	: event::Object(event::ObjectType_Effect, InName)
{
	Effect = mm::New<event::Effect>(MM_TAG_ALLOC(event::Mem_System), Name);
}

event::ObjectEffect::~ObjectEffect()
{
	mm::Delete(event::Mem_System, Effect);
}

void event::ObjectEffect::Start()
{
	if (Effect)
	{
		Effect->Start();
	}
}

void event::ObjectEffect::End()
{
	if (Effect)
	{
		Effect->End();
	}
}

void event::ObjectEffect::Update()
{
	Effect->Update(event::FrameManager::Get().GetFrameInfo());
}

void event::ObjectEffect::Tail()
{
	Effect->Tail();
}

void event::ObjectEffect::Play(const char* InName, float InDuration, float InSpeed, uint32 InSkip, uint32 InPriority, uint32 InViewIndex)
{
	Effect->Play(InName, InDuration, InSpeed, InSkip, InPriority, InViewIndex);
}

void event::ObjectEffect::Stop()
{
	Effect->Stop();
}

void event::ObjectEffect::SetCaster(event::AttachActor* InActor)
{
	Effect->SetCaster(InActor);
}

void event::ObjectEffect::SetMount(event::AttachActor* InActor, const char* InName, const mm::Vec3& InOffset, event::AttachType InAttachType)
{
	Effect->SetMount(InActor, InName, InOffset, InAttachType);
}

void event::ObjectEffect::SetPosition(const event::PosAxis& InPosAxis)
{
	PosAxis = InPosAxis;

	Effect->SetPosition(InPosAxis.CalcPos());
}

void event::ObjectEffect::LinearPosition(const event::PosAxis& InPosAxis, float InDuration, event::Curve InCurve)
{
	PosAxis = InPosAxis;

	Effect->LinearPosition(InPosAxis.CalcPos(), InDuration, InCurve);
}

void event::ObjectEffect::SetRotation(const event::RotAxis& InRotAxis)
{
	RotAxis = InRotAxis;

	Effect->SetRotation(InRotAxis.CalcRot(Effect->GetPosition()));
}

void event::ObjectEffect::LinearRotation(const event::RotAxis& InRotAxis, float InDuration, event::Curve InCurve)
{
	RotAxis = InRotAxis;

	Effect->LinearRotation(InRotAxis.CalcRot(Effect->GetPosition()), InDuration, InCurve);
}

void event::ObjectEffect::SetScale(const mm::Vec3& InScale)
{
	Effect->SetScale(InScale);
}

void event::ObjectEffect::SetColor(const mm::Col4& InColor)
{
	Effect->SetColor(InColor);
}

void event::ObjectEffect::LinearColor(const mm::Col4& InColor, float InDuration, event::Curve InCurve)
{
	Effect->LinearColor(InColor, InDuration, InCurve);
}

event::PosAxis event::ObjectEffect::GetPosAxis() const
{
	return PosAxis;
}

event::RotAxis event::ObjectEffect::GetRotAxis() const
{
	return RotAxis;
}

event::Effect* event::ObjectEffect::GetEffect() const
{
	return Effect;
}

bool event::ObjectEffect::IsPlay() const
{
	return Effect->IsPlay();
}
