#include "EffectCmdLinearRot.h"

#include "Effect.h"

event::CmdResult event::EffectCmdLinearRot::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not Control)
	{
		return event::CmdResult_Done;
	}

	event::Effect* Effect = InUpdateParams.Params.Args[0].GetPtr<event::Effect>();
	float RenderDeltaFrame = Effect->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		float X = InUpdateParams.Params.Args[1].GetFloat();
		float Y = InUpdateParams.Params.Args[2].GetFloat();
		float Z = InUpdateParams.Params.Args[3].GetFloat();
		float Duration = InUpdateParams.Params.Args[4].GetFloat();
		event::Curve Curve = (event::Curve)InUpdateParams.Params.Args[5].GetInt();

		RotAnim.Clear();
		RotAnim.Append(0.0f, Effect->GetRotation(), event::Curve_LinearClamp);
		RotAnim.Append(Duration, mm::Vec3(X, Y, Z), Curve);
	}

	RotAnim.Update(RenderDeltaFrame);

	Control->SetRotation(RotAnim.GetValue());

	if (RotAnim.IsEnd())
	{
		RotAnim.Clear();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::EffectCmdLinearRot::Setup(event::EffectControl* InControl)
{
	Control = InControl;
}
