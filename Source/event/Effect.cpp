#include "Effect.h"

#include "EffectManager.h"
#include "OffscreenManager.h"
#include "SkipManager.h"

event::Effect::Effect(const char* InName)
{
	Name = InName;
}

event::Effect::~Effect()
{
	Kill();

	Control.Destroy();
}

void event::Effect::Update(const event::FrameInfo& InFrameInfo)
{
	FrameInfo = InFrameInfo;

	if (InFrameInfo.RenderDeltaFrame > 0.0f)
	{
		CmdQueue.Update();
	}
}

void event::Effect::Tail()
{
	Control.Update();
}

void event::Effect::Start()
{
}

void event::Effect::End()
{
	CmdQueue.Clear();

	Control.Kill();
}

void event::Effect::Kill()
{
	Control.Kill();
}

void event::Effect::Play(const char* InName, float InDuration, float InSpeed, uint32 InSkip, uint32 InPriority, uint32 InViewIndex)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (InViewIndex != 0)
	{
		event::OffscreenManager::Get().CreateView(InViewIndex);
	}

	if (event::EffectManager::Get().IsOffscreenMode())
	{
		InViewIndex = event::EffectManager::Get().GetOffscreenViewIndex();
	}

	mm::Str128 Name = InName;

	event::EffectManager::Get().ReplaceFileName(Name);

	Stop();

	Control.Create(Name, InViewIndex);

	CmdPlay.Setup(&Control);
	CmdLinearPos.Setup(&Control);
	CmdLinearRot.Setup(&Control);
	CmdLinearColor.Setup(&Control);
	CmdPlayEva.Setup(&Control);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InDuration);
	CmdParams.Args[2].SetFloat(InSpeed);
	CmdParams.Args[3].SetInt(InSkip);
	CmdParams.Args[4].SetInt(InPriority);

	CmdQueue.Add(&CmdPlay, CmdParams);
}

void event::Effect::Stop()
{
	CmdQueue.Remove(&CmdPlay);

	if (event::EffectManager::Get().IsStreamMode())
	{
		Control.Kill();
	}
	else
	{
		Control.Dead();
	}

	Control.Destroy();
}

void event::Effect::PlayAnim(const char* InPath, float InDuration)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::EffectManager::Get().IsStreamMode())
	{
		CmdQueue.Remove(&CmdPlayEva);

		event::CmdParams CmdParams;

		CmdParams.Args[0].SetPtr(this);
		CmdParams.Args[1].SetString(InPath);
		CmdParams.Args[2].SetFloat(InDuration);

		CmdQueue.Add(&CmdPlayEva, CmdParams);
	}
}

void event::Effect::SetCaster(event::AttachActor* InActor)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Control.SetCaster(InActor);
}

void event::Effect::SetMount(event::AttachActor* InActor, const char* InName, const mm::Vec3& InOffset, event::AttachType InAttachType)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Control.SetMount(InActor, InName, InOffset, InAttachType);
}

void event::Effect::SetPosition(const mm::Vec3& InPosition)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Control.SetPosition(InPosition);
}

void event::Effect::LinearPosition(const mm::Vec3& InPosition, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InPosition.X);
	CmdParams.Args[2].SetFloat(InPosition.Y);
	CmdParams.Args[3].SetFloat(InPosition.Z);
	CmdParams.Args[4].SetFloat(InDuration);
	CmdParams.Args[5].SetInt(InCurve);

	CmdQueue.Add(&CmdLinearPos, CmdParams);
}

void event::Effect::SetRotation(const mm::Vec3& InRotation)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Control.SetRotation(InRotation);
}

void event::Effect::LinearRotation(const mm::Vec3& InRotation, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InRotation.X);
	CmdParams.Args[2].SetFloat(InRotation.Y);
	CmdParams.Args[3].SetFloat(InRotation.Z);
	CmdParams.Args[4].SetFloat(InDuration);
	CmdParams.Args[5].SetInt(InCurve);

	CmdQueue.Add(&CmdLinearRot, CmdParams);
}

void event::Effect::SetScale(const mm::Vec3& InScale)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Control.SetScale(InScale);
}

void event::Effect::SetColor(const mm::Col4& InColor)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Control.SetColor(InColor);
}

void event::Effect::LinearColor(const mm::Col4& InColor, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InColor.R);
	CmdParams.Args[2].SetFloat(InColor.G);
	CmdParams.Args[3].SetFloat(InColor.B);
	CmdParams.Args[4].SetFloat(InColor.A);
	CmdParams.Args[5].SetFloat(InDuration);
	CmdParams.Args[6].SetInt(InCurve);

	CmdQueue.Add(&CmdLinearColor, CmdParams);
}

const mm::Vec3& event::Effect::GetPosition() const
{
	return Control.GetPosition();
}

const mm::Vec3& event::Effect::GetRotation() const
{
	return Control.GetRotation();
}

const mm::Vec3& event::Effect::GetScale() const
{
	return Control.GetScale();
}

const mm::Col4& event::Effect::GetColor() const
{
	return Control.GetColor();
}

const event::FrameInfo& event::Effect::GetFrameInfo() const
{
	return FrameInfo;
}

bool event::Effect::IsPlay() const
{
	return Control.IsPlay();
}
