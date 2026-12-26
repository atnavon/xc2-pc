#include "EffectCmdLinearPos.h"

#include "Effect.h"

event::CmdResult event::EffectCmdLinearPos::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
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

		PosAnim.Clear();
		PosAnim.Append(0.0f, Effect->GetPosition(), event::Curve_LinearClamp);
		PosAnim.Append(Duration, mm::Vec3(X, Y, Z), Curve);
	}

	PosAnim.Update(RenderDeltaFrame);

	Control->SetPosition(PosAnim.GetValue());

	if (PosAnim.IsEnd())
	{
		PosAnim.Clear();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::EffectCmdLinearPos::Setup(event::EffectControl* InControl)
{
	Control = InControl;
}
